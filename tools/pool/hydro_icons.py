#!/usr/bin/env python3
"""A hidraulika softkey- és AUX-ikonjai (ESC stílusú SVG, 128×128) → assets/svg/hydro/*.svg

A Müller SPRAYER-Controller jelöléseit követi: a szórókeret hátulnézetben, a mozgó rész(ek) fehérrel,
a többi szürkével, a mozgás iránya zöld nyíllal (kifelé = szétnyitás, befelé = összecsukás).

Futtatás:  python tools/pool/hydro_icons.py
"""
from __future__ import annotations

import math
from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "assets" / "svg" / "hydro"

INK, GREEN, GREY, DARK, WHITE, BLUE, RED = "#171717", "#258b28", "#bdbdbd", "#7a7a7a", "white", "#2f7fe0", "#d32020"

# szórókeret-részek (x0, x1) hátulnézetben
PARTS = {"outer_l": (4, 28), "inner_l": (31, 55), "centre": (58, 70), "inner_r": (73, 97), "outer_r": (100, 124)}
BOOM_Y, BOOM_H = 86, 14
SETS = {
    "all": ("outer_l", "inner_l", "inner_r", "outer_r"),
    "whole": ("outer_l", "inner_l", "inner_r", "outer_r"),
    "inner": ("inner_l", "inner_r"),
    "outer": ("outer_l", "outer_r"),
    "inner_l": ("inner_l",), "inner_r": ("inner_r",), "outer_l": ("outer_l",), "outer_r": ("outer_r",),
}

# egyszerű vonalas jelek (5 × 8 rács, a vetőgép / szóró ikonjaihoz hasonló vonalvastagsággal)
GLYPH = {
    "1": [[(1, 1.5), (2.8, 0), (2.8, 8)]],
    "2": [[(0, 1.5), (1.3, 0), (3.7, 0), (5, 1.5), (5, 3), (0, 8), (5, 8)]],
    "3": [[(0, 0.8), (1.3, 0), (3.7, 0), (5, 1.3), (5, 2.7), (3.6, 3.8), (1.8, 3.8)],
          [(3.6, 3.8), (5, 5), (5, 6.7), (3.7, 8), (1.3, 8), (0, 7.2)]],
    "4": [[(3.8, 8), (3.8, 0), (0, 5.6), (5, 5.6)]],
    "A": [[(0, 8), (2.5, 0), (5, 8)], [(0.9, 5.3), (4.1, 5.3)]],
    "B": [[(0, 0), (0, 8), (3.8, 8), (5, 6.8), (5, 5.2), (3.8, 4), (0, 4)],
          [(0, 0), (3.6, 0), (4.7, 1.1), (4.7, 2.9), (3.6, 4)]],
    "/": [[(0, 8), (5, 0)]],
}


class Svg:
    def __init__(self, title):
        self.title = title
        self.items: list[str] = []

    def add(self, s):
        self.items.append(s)

    def rect(self, x0, y0, x1, y1, fill, sw=4, rx=2, extra=""):
        self.add(f'<rect x="{x0:.1f}" y="{y0:.1f}" width="{x1 - x0:.1f}" height="{y1 - y0:.1f}" rx="{rx}" '
                 f'fill="{fill}" stroke-width="{sw}"{extra}/>')

    def line(self, pts, color=INK, sw=6):
        p = " ".join(f"{x:.1f},{y:.1f}" for x, y in pts)
        self.add(f'<polyline points="{p}" stroke="{color}" stroke-width="{sw}"/>')

    def poly(self, pts, fill, sw=3, stroke=INK):
        p = " ".join(f"{x:.1f},{y:.1f}" for x, y in pts)
        self.add(f'<polygon points="{p}" fill="{fill}" stroke="{stroke}" stroke-width="{sw}"/>')

    def circle(self, cx, cy, r, fill, sw=4):
        self.add(f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="{fill}" stroke-width="{sw}"/>')

    def text(self, s, x, y, h, color=INK, sw=6):
        """vonalas szöveg: bal felső sarok (x, y), magasság h"""
        k = h / 8.0
        for i, ch in enumerate(s):
            ox = x + i * 7 * k
            for stroke in GLYPH[ch]:
                self.line([(ox + px * k, y + py * k) for px, py in stroke], color, sw)

    def svg(self):
        return ('<svg xmlns="http://www.w3.org/2000/svg" width="128" height="128" viewBox="0 0 128 128">'
                f'<title>{self.title}</title><g fill="none" stroke="{INK}" stroke-width="6" stroke-linecap="round" '
                f'stroke-linejoin="round">' + "".join(self.items) + "</g></svg>")


def arrow(s: Svg, x0, y0, x1, y1, color=GREEN, sw=8, head=12):
    """egyenes nyíl (x0, y0) → (x1, y1)"""
    a = math.atan2(y1 - y0, x1 - x0)
    s.line([(x0, y0), (x1, y1)], color, sw)
    for d in (2.5, -2.5):
        s.line([(x1, y1), (x1 - head * math.cos(a + d / 3), y1 - head * math.sin(a + d / 3))], color, sw)


def arc_arrow(s: Svg, cx, cy, r, a0, a1, color=GREEN, sw=7, head=11):
    """ívelt nyíl a0 → a1 fokig (képernyő-koordináták: 0° jobbra, 90° lefelé)"""
    n = 18
    pts = [(cx + r * math.cos(math.radians(a0 + (a1 - a0) * i / n)), cy + r * math.sin(math.radians(a0 + (a1 - a0) * i / n)))
           for i in range(n + 1)]
    s.line(pts, color, sw)
    (xa, ya), (xb, yb) = pts[-2], pts[-1]
    a = math.atan2(yb - ya, xb - xa)
    for d in (0.75, -0.75):
        s.line([(xb, yb), (xb - head * math.cos(a + d), yb - head * math.sin(a + d))], color, sw)


def tank(s: Svg, y0=46, y1=80):
    s.rect(44, y0, 84, y1, GREEN, sw=4, rx=8)


def boom(s: Svg, hl=(), y=BOOM_Y, skip=(), base=GREY):
    for name, (x0, x1) in PARTS.items():
        if name in skip:
            continue
        fill = DARK if name == "centre" else (WHITE if name in hl else base)
        s.rect(x0, y, x1, y + BOOM_H, fill, sw=4)


def rotated_part(s: Svg, name, pivot, deg, fill=WHITE):
    x0, x1 = PARTS[name]
    s.add(f'<g transform="rotate({deg} {pivot[0]} {pivot[1]})">')
    s.rect(x0, BOOM_Y, x1, BOOM_Y + BOOM_H, fill, sw=4)
    s.add("</g>")


ICONS: dict[str, Svg] = {}


def icon(name, title):
    s = Svg(title)
    ICONS[name] = s
    return s


# ------------------------------------------------------------------ keret ki- / behajtás
for set_name, parts in SETS.items():
    for d, (dname, title) in enumerate((("open", "szetnyitas"), ("close", "osszecsukas"))):
        s = icon(f"fold_{set_name}_{dname}", f"Keret {set_name} {title}")
        tank(s)
        boom(s, parts)
        left = any(p.endswith("_l") for p in parts)
        right = any(p.endswith("_r") for p in parts)
        rows = (16, 32) if set_name == "all" else (24,)
        for y in rows:
            if left:
                arrow(s, 40, y, 8, y) if d == 0 else arrow(s, 8, y, 40, y)
            if right:
                arrow(s, 88, y, 120, y) if d == 0 else arrow(s, 120, y, 88, y)

# AUX: általános nyitószelep (1–4) – a jelentése a gépen beállított nyitási változattól függ
for n in range(1, 5):
    for d, dname in enumerate(("open", "close")):
        s = icon(f"foldn_{n}_{dname}", f"Nyitoszelep {n} {dname}")
        boom(s, ())
        s.circle(64, 46, 22, WHITE, sw=5)
        s.text(str(n), 57, 35, 22, INK, sw=6)
        if d == 0:
            arrow(s, 34, 24, 6, 24), arrow(s, 94, 24, 122, 24)
        else:
            arrow(s, 6, 24, 34, 24), arrow(s, 122, 24, 94, 24)

# ------------------------------------------------------------------ emelés, billentés, szárnyak
for d, dname in enumerate(("up", "down")):
    s = icon(f"lift_{dname}", "Keret emeles" if d == 0 else "Keret leengedes")
    s.rect(46, 62, 82, 84, GREEN, sw=4, rx=6)
    boom(s, tuple(PARTS), y=BOOM_Y + 4)
    if d == 0:
        arrow(s, 64, 52, 64, 8, sw=9, head=14)
    else:
        arrow(s, 64, 8, 64, 52, sw=9, head=14)

for d, (dname, deg) in enumerate((("left", -10), ("right", 10))):
    s = icon(f"tilt_{dname}", "Keret billentes " + dname)
    s.add(f'<g transform="rotate({deg} 64 92)">')
    tank(s, 50, 84)
    boom(s, tuple(PARTS), y=BOOM_Y + 4)
    s.add("</g>")
    # bal oldal le (az óramutatóval ellentétes), jobb oldal le
    if d == 0:
        arc_arrow(s, 64, 92, 56, -150, -200)
    else:
        arc_arrow(s, 64, 92, 56, -30, 20)

for side in ("l", "r"):
    part = "outer_" + side
    pivot = (PARTS[part][1], BOOM_Y + BOOM_H / 2) if side == "l" else (PARTS[part][0], BOOM_Y + BOOM_H / 2)
    for d, dname in enumerate(("up", "down")):
        s = icon(f"wing{side}_{dname}", f"Szarny {side} {dname}")
        tank(s)
        boom(s, (), skip=(part,))
        sign = 1 if side == "l" else -1
        deg = (28 if d == 0 else -22) * sign
        rotated_part(s, part, pivot, deg)
        x = 18 if side == "l" else 110
        if d == 0:
            arrow(s, x, 66, x, 28)
        else:
            arrow(s, x, 28, x, 66)

# ------------------------------------------------------------------ ingazár, vonórúd, szabad funkciók
for d, dname in enumerate(("lock", "unlock")):
    s = icon(f"lock_{dname}", "Ingazar " + dname)
    boom(s, tuple(PARTS), y=BOOM_Y + 6)
    s.rect(42, 46, 86, 82, GREEN if d == 0 else GREY, sw=5, rx=6)
    if d == 0:
        s.add('<path d="M50 46V32a14 14 0 0 1 28 0V46" stroke-width="7"/>')
    else:
        s.add('<path d="M50 46V32a14 14 0 0 1 28 0V24" stroke-width="7" transform="translate(22 -6)"/>')
    s.circle(64, 62, 5, INK, sw=2)

for d, (dname, deg) in enumerate((("left", 18), ("right", -18))):
    s = icon(f"drawbar_{dname}", "Vonorud " + dname)
    s.rect(30, 6, 98, 52, GREY, sw=5, rx=6)          # pótkocsi (felülnézet)
    s.add(f'<g transform="rotate({deg} 64 52)">')
    s.poly([(50, 52), (78, 52), (66, 104), (62, 104)], WHITE, sw=4)
    s.circle(64, 108, 6, WHITE, sw=4)
    s.add("</g>")
    if d == 0:
        arc_arrow(s, 64, 52, 70, 70, 128)
    else:
        arc_arrow(s, 64, 52, 70, 110, 52)

for n in (1, 2):
    for d, letter in enumerate(("A", "B")):
        s = icon(f"aux{n}_{letter.lower()}", f"Szabad funkcio {n} {letter}")
        s.rect(8, 20, 120, 108, WHITE, sw=5, rx=12)
        s.text(str(n), 22, 40, 48, INK, sw=8)
        s.text(letter, 72, 40, 48, GREEN, sw=8)

# ------------------------------------------------------------------ a Hidraulika maszk mozgásjelző nyilai
s = icon("m_up", "Fel")
arrow(s, 64, 116, 64, 14, sw=14, head=34)
s = icon("m_down", "Le")
arrow(s, 64, 14, 64, 116, sw=14, head=34)
s = icon("m_tilt_l", "Balra billen")
arc_arrow(s, 64, 120, 90, -60, -140, sw=13, head=30)
s = icon("m_tilt_r", "Jobbra billen")
arc_arrow(s, 64, 120, 90, -120, -40, sw=13, head=30)

# ------------------------------------------------------------------ belépés, lapozás
s = icon("hyd", "Hidraulika")
s.rect(10, 44, 78, 76, GREY, sw=5, rx=4)            # henger
s.rect(78, 54, 116, 66, WHITE, sw=4, rx=2)          # dugattyúrúd
s.rect(110, 46, 120, 74, DARK, sw=4, rx=2)
s.line([(26, 44), (26, 30), (50, 30)], BLUE, 6)     # olajvezeték
s.line([(62, 76), (62, 92), (38, 92)], BLUE, 6)
arrow(s, 82, 30, 118, 30)
arrow(s, 118, 98, 82, 98)

for m in range(2, 5):
    for n in range(1, m + 1):
        s = icon(f"page_{n}_{m}", f"Lap {n}/{m}")
        s.text(f"{n}/{m}", 26, 8, 40, INK, sw=7)
        s.add('<path d="M34 70H94" stroke="#1e5bd8" stroke-width="7"/>')
        s.add('<path d="M80 58L94 70L80 82" stroke="#1e5bd8" stroke-width="7"/>')
        for i in range(m):
            cx = 64 + (i - (m - 1) / 2) * 24
            s.circle(round(cx), 100, 8, GREEN if i == n - 1 else WHITE, sw=5)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for name, s in ICONS.items():
        (OUT / f"{name}.svg").write_text(s.svg(), encoding="utf-8")
    print(f"{len(ICONS)} hidraulika ikon → {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
