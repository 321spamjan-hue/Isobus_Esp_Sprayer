#!/usr/bin/env python3
"""PlatformIO fordítás + kiadási BIN fájlok (USB-s FULL és webes OTA).

A kimenet CSAK akkor jön létre, ha a tényleges fordítás sikerült. A bootloader, a partíciós
tábla és az alkalmazás egy 0x0 címre írható FULL képbe olvad (tisztán Pythonban, esptool nélkül).

  python build_release.py            # fordít és csomagol
  python build_release.py --no-build # egy kész .pio build csomagolása (CI)
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import shutil
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent
ENV = "waveshare_8di8ro"
BUILD = ROOT / ".pio" / "build" / ENV
OUT = ROOT / "firmware"
APP_ADDRESS = 0x20000
SLOT_SIZE = 0x700000
FLASH_SIZE = 0x1000000


def fw_version() -> str:
    m = re.search(r'SPRAYER_FW_VERSION=\\"([^"\\]+)\\"', (ROOT / "platformio.ini").read_text(encoding="utf-8"))
    return m.group(1) if m else "0.0.0"


def sha256(p: Path) -> str:
    return hashlib.sha256(p.read_bytes()).hexdigest()


def validate_partition_table():
    t = (ROOT / "partitions_16mb.csv").read_text(encoding="utf-8")
    assert "ota_0,      app,  ota_0,    0x20000,   0x700000" in t
    assert "ota_1,      app,  ota_1,    0x720000,  0x700000" in t
    assert "otadata,    data, ota,      0x19000,   0x2000" in t


def merge_bin(parts, destination: Path, max_flash=FLASH_SIZE):
    """Nyers ESP képek összefűzése 0x0 címtől, a hézagok 0xFF-fel kitöltve."""
    end = max(a + p.stat().st_size for a, p in parts)
    if end >= max_flash:
        raise ValueError("Az összefűzött kép nagyobb a flash méreténél")
    spans = sorted((a, a + p.stat().st_size) for a, p in parts)
    for (_, e0), (s1, _) in zip(spans, spans[1:]):
        if s1 < e0:
            raise ValueError("Átfedő flash képek")
    with destination.open("wb") as out:
        pos = 0
        for start, path in sorted(parts):
            if path.stat().st_size == 0:
                raise ValueError("Üres kép: " + str(path))
            out.write(b"\xff" * (start - pos))
            with path.open("rb") as src:
                shutil.copyfileobj(src, out)
            pos = start + path.stat().st_size


def build(skip_compile=False):
    validate_partition_table()
    if not skip_compile:
        exe = shutil.which("pio") or shutil.which("platformio")
        if not exe:
            raise RuntimeError("PlatformIO nem található (telepítsd: pip install platformio)")
        subprocess.run([exe, "run", "-e", ENV], cwd=ROOT, check=True)
    boot, parts, app = BUILD / "bootloader.bin", BUILD / "partitions.bin", BUILD / "firmware.bin"
    for p in (boot, parts, app):
        if not p.exists():
            raise RuntimeError("Hiányzó fordítási kimenet: " + str(p))
    if app.stat().st_size > SLOT_SIZE:
        raise RuntimeError("Az alkalmazás nagyobb az OTA partíciónál")
    head = app.read_bytes()[:36]
    if len(head) < 36 or head[0] != 0xE9 or head[32:36] != bytes.fromhex("3254cdab"):
        raise RuntimeError("Nem érvényes ESP alkalmazás-kép")
    if boot.read_bytes()[:1] != b"\xe9":
        raise RuntimeError("A bootloader nem ESP kép")
    OUT.mkdir(exist_ok=True)
    ver = fw_version().replace(".", "")
    stem = f"PERMETEZO_WS8DI8RO_v{ver}"
    ota, full = OUT / f"{stem}_OTA.bin", OUT / f"{stem}_FULL_0x0.bin"
    shutil.copyfile(app, ota)
    merge_bin([(0x0, boot), (0x8000, parts), (APP_ADDRESS, app)], full)
    manifest = {
        "firmware": fw_version(),
        "board": "Waveshare ESP32-S3-ETH-8DI-8RO-C (ESP32-S3-WROOM-1U-N16R8)",
        "flash_size_bytes": FLASH_SIZE,
        "usb_full_flash_address": "0x0",
        "ota": "csak a webes felületen (Rendszer → Firmware frissítés)",
        "files": {p.name: {"bytes": p.stat().st_size, "sha256": sha256(p)} for p in (full, ota)},
    }
    (OUT / "MANIFEST.json").write_text(json.dumps(manifest, indent=2, ensure_ascii=False), encoding="utf-8")
    print("USB (0x0):", full)
    print("OTA      :", ota)


if __name__ == "__main__":
    ap = argparse.ArgumentParser()
    ap.add_argument("--no-build", action="store_true")
    a = ap.parse_args()
    try:
        build(skip_compile=a.no_build)
    except (RuntimeError, ValueError, AssertionError, subprocess.CalledProcessError) as exc:
        print("[HIBA] Nem készült BIN: " + str(exc), file=sys.stderr)
        sys.exit(1)
