#!/usr/bin/env python3
"""Rajzolási segédek a VT ikonokhoz.

* ISO 11783-6 VT 16 színű paletta (4 bites képformátum).
* 4× felbontásban rajzolunk palettaszínekkel, majd blokkonkénti többségi szavazással
  kicsinyítünk: így simább a forma, de nem keletkeznek palettán kívüli köztes színek
  (ezek okozták korábban a "pixeles", furcsa szegélyű ikonokat).
* Beépített vonalas betűkészlet, hogy ne kelljen rendszerfont (CI-ben is determinisztikus).
"""
from __future__ import annotations

import math

import numpy as np
from PIL import Image, ImageDraw

# ISO 11783-6 standard 16 színe (index → RGB)
PALETTE = [
    (0, 0, 0), (255, 255, 255), (0, 153, 0), (0, 153, 153),
    (153, 0, 0), (153, 0, 153), (153, 153, 0), (204, 204, 204),
    (153, 153, 153), (0, 0, 255), (0, 255, 0), (0, 255, 255),
    (255, 0, 0), (255, 0, 255), (255, 255, 0), (0, 0, 153),
]
BLACK, WHITE, GREEN, TEAL, MAROON, PURPLE, OLIVE, SILVER = range(8)
GREY, BLUE, LIME, CYAN, RED, MAGENTA, YELLOW, NAVY = range(8, 16)
TRANSPARENT = MAGENTA  # átlátszó kulcsszín a képekben (Picture Graphic transparency colour)

SS = 4  # túlmintavételezés

# ------------------------------------------------------------------ vonalas betűk (4×6 rács)
_O = [(0, 1), (1, 0), (3, 0), (4, 1), (4, 5), (3, 6), (1, 6), (0, 5), (0, 1)]
GLYPHS: dict[str, list[list[tuple[float, float]]]] = {
    "0": [_O],
    "1": [[(1, 1.2), (2.2, 0), (2.2, 6)], [(1, 6), (3.4, 6)]],
    "2": [[(0, 1), (1, 0), (3, 0), (4, 1), (4, 2.2), (0, 6), (4, 6)]],
    "3": [[(0, 0), (4, 0), (2, 2.5), (3, 2.5), (4, 3.5), (4, 5), (3, 6), (1, 6), (0, 5)]],
    "4": [[(3, 6), (3, 0), (0, 4.2), (4, 4.2)]],
    "5": [[(4, 0), (0, 0), (0, 2.5), (3, 2.5), (4, 3.5), (4, 5), (3, 6), (0, 6)]],
    "6": [[(3.5, 0), (1, 0), (0, 1.5), (0, 5), (1, 6), (3, 6), (4, 5), (4, 3.5), (3, 2.5), (0, 2.5)]],
    "7": [[(0, 0), (4, 0), (1.5, 6)]],
    "8": [[(1, 3), (0, 2), (0, 1), (1, 0), (3, 0), (4, 1), (4, 2), (3, 3), (1, 3), (0, 4), (0, 5), (1, 6),
           (3, 6), (4, 5), (4, 4), (3, 3)]],
    "9": [[(4, 3.5), (1, 3.5), (0, 2.5), (0, 1), (1, 0), (3, 0), (4, 1), (4, 4.5), (2.5, 6), (0.5, 6)]],
    "A": [[(0, 6), (2, 0), (4, 6)], [(0.7, 4), (3.3, 4)]],
    "B": [[(0, 0), (0, 6), (3, 6), (4, 5), (4, 4), (3, 3), (0, 3)], [(0, 0), (3, 0), (4, 1), (4, 2), (3, 3)]],
    "C": [[(4, 1), (3, 0), (1, 0), (0, 1), (0, 5), (1, 6), (3, 6), (4, 5)]],
    "D": [[(0, 0), (0, 6), (2.5, 6), (4, 4.5), (4, 1.5), (2.5, 0), (0, 0)]],
    "E": [[(4, 0), (0, 0), (0, 6), (4, 6)], [(0, 3), (3, 3)]],
    "F": [[(4, 0), (0, 0), (0, 6)], [(0, 3), (3, 3)]],
    "G": [[(4, 1), (3, 0), (1, 0), (0, 1), (0, 5), (1, 6), (3, 6), (4, 5), (4, 3.5), (2.5, 3.5)]],
    "H": [[(0, 0), (0, 6)], [(4, 0), (4, 6)], [(0, 3), (4, 3)]],
    "I": [[(1, 0), (3, 0)], [(2, 0), (2, 6)], [(1, 6), (3, 6)]],
    "J": [[(4, 0), (4, 5), (3, 6), (1, 6), (0, 5)]],
    "K": [[(0, 0), (0, 6)], [(4, 0), (0, 3.6)], [(1.4, 2.4), (4, 6)]],
    "L": [[(0, 0), (0, 6), (4, 6)]],
    "M": [[(0, 6), (0, 0), (2, 3.2), (4, 0), (4, 6)]],
    "N": [[(0, 6), (0, 0), (4, 6), (4, 0)]],
    "O": [_O],
    "P": [[(0, 6), (0, 0), (3, 0), (4, 1), (4, 2), (3, 3), (0, 3)]],
    "R": [[(0, 6), (0, 0), (3, 0), (4, 1), (4, 2), (3, 3), (0, 3)], [(2, 3), (4, 6)]],
    "S": [[(4, 1), (3, 0), (1, 0), (0, 1), (0, 2), (1, 3), (3, 3), (4, 4), (4, 5), (3, 6), (1, 6), (0, 5)]],
    "T": [[(0, 0), (4, 0)], [(2, 0), (2, 6)]],
    "U": [[(0, 0), (0, 5), (1, 6), (3, 6), (4, 5), (4, 0)]],
    "V": [[(0, 0), (2, 6), (4, 0)]],
    "W": [[(0, 0), (1, 6), (2, 3), (3, 6), (4, 0)]],
    "X": [[(0, 0), (4, 6)], [(4, 0), (0, 6)]],
    "Y": [[(0, 0), (2, 3), (4, 0)], [(2, 3), (2, 6)]],
    "Z": [[(0, 0), (4, 0), (0, 6), (4, 6)]],
    "+": [[(2, 1), (2, 5)], [(0, 3), (4, 3)]],
    "-": [[(0.5, 3), (3.5, 3)]],
    "%": [[(4, 0), (0, 6)], [(0.3, 0.3), (1.5, 0.3), (1.5, 1.6), (0.3, 1.6), (0.3, 0.3)],
          [(2.5, 4.4), (3.7, 4.4), (3.7, 5.7), (2.5, 5.7), (2.5, 4.4)]],
    ".": [[(1.8, 5.6), (2.2, 6)]],
    "/": [[(4, 0), (0, 6)]],
    " ": [],
}
_ACUTE = [(1.6, -0.6), (2.8, -1.8)]
_UML = [[(1.0, -1.0), (1.3, -1.3)], [(2.7, -1.0), (3.0, -1.3)]]
for base, acc in (("A", "Á"), ("E", "É"), ("I", "Í"), ("O", "Ó"), ("U", "Ú")):
    GLYPHS[acc] = GLYPHS[base] + [_ACUTE]
GLYPHS["Ö"] = GLYPHS["O"] + _UML
GLYPHS["Ü"] = GLYPHS["U"] + _UML
GLYPHS["Õ"] = GLYPHS["O"] + [[(1.0, -0.6), (2.0, -1.8)], [(2.4, -0.6), (3.4, -1.8)]]  # ő
GLYPHS["Û"] = GLYPHS["U"] + [[(1.0, -0.6), (2.0, -1.8)], [(2.4, -0.6), (3.4, -1.8)]]  # ű


class Canvas:
    """Palettaindexes rajzlap SS-szeres felbontásban. Koordináták a végső pixelrácsban."""

    def __init__(self, w: int, h: int, bg: int = TRANSPARENT):
        self.w, self.h = w, h
        self.img = Image.new("P", (w * SS, h * SS), bg)
        flat = []
        for c in PALETTE:
            flat.extend(c)
        self.img.putpalette(flat + [0] * (768 - len(flat)))
        self.d = ImageDraw.Draw(self.img)

    # koordináta-skálázás
    @staticmethod
    def _p(pts):
        return [(x * SS, y * SS) for x, y in pts]

    def rect(self, x0, y0, x1, y1, fill=None, outline=None, width=1.0, radius=0.0):
        box = [x0 * SS, y0 * SS, x1 * SS - 1, y1 * SS - 1]
        if radius > 0:
            self.d.rounded_rectangle(box, radius=radius * SS, fill=fill, outline=outline,
                                     width=max(1, round(width * SS)))
        else:
            self.d.rectangle(box, fill=fill, outline=outline, width=max(1, round(width * SS)))

    def ellipse(self, cx, cy, rx, ry, fill=None, outline=None, width=1.0):
        box = [(cx - rx) * SS, (cy - ry) * SS, (cx + rx) * SS - 1, (cy + ry) * SS - 1]
        self.d.ellipse(box, fill=fill, outline=outline, width=max(1, round(width * SS)))

    def circle(self, cx, cy, r, fill=None, outline=None, width=1.0):
        self.ellipse(cx, cy, r, r, fill, outline, width)

    def poly(self, pts, fill=None, outline=None, width=1.0):
        self.d.polygon(self._p(pts), fill=fill, outline=outline, width=max(1, round(width * SS)))

    def line(self, pts, color, width=1.0, round_caps=True):
        p = self._p(pts)
        w = max(1, round(width * SS))
        self.d.line(p, fill=color, width=w, joint="curve")
        if round_caps:
            r = w / 2
            for x, y in (p[0], p[-1]):
                self.d.ellipse([x - r, y - r, x + r, y + r], fill=color)

    def arc(self, cx, cy, r, start, end, color, width=1.0):
        box = [(cx - r) * SS, (cy - r) * SS, (cx + r) * SS, (cy + r) * SS]
        self.d.arc(box, start, end, fill=color, width=max(1, round(width * SS)))

    def drop(self, cx, top, h, fill=BLUE, outline=NAVY, width=1.5):
        """Csepp alak: csúcs felül, kör alul."""
        r = h * 0.36
        cy = top + h - r
        pts = []
        for i in range(0, 181, 10):
            a = math.radians(i)
            pts.append((cx + r * math.cos(a), cy + r * math.sin(a)))
        pts = [(cx + r, cy)] + pts[1:] + [(cx - r, cy)]
        tip = (cx, top)
        shape = [tip, (cx + r * 0.95, cy - r * 0.35)] + pts + [(cx - r * 0.95, cy - r * 0.35)]
        self.poly(shape, fill=fill, outline=outline, width=width)

    def text(self, s: str, x, y, size, color, width=None, align="left"):
        """Vonalas szöveg; size = betűmagasság pixelben."""
        u = size / 6.0
        adv = 5.6 * u
        total = adv * len(s) - 1.6 * u
        if align == "center":
            x -= total / 2
        elif align == "right":
            x -= total
        sw = width if width is not None else max(1.2, size / 7.0)
        for i, ch in enumerate(s):
            for stroke in GLYPHS.get(ch, GLYPHS[" "]):
                pts = [(x + i * adv + px * u, y + py * u) for px, py in stroke]
                if len(pts) == 1:
                    pts = pts * 2
                self.line(pts, color, sw)

    def text_width(self, s: str, size) -> float:
        u = size / 6.0
        return 5.6 * u * len(s) - 1.6 * u

    # ------------------------------------------------------------------ kimenet
    def indices(self) -> np.ndarray:
        """Többségi szavazás SS×SS blokkonként → (h, w) palettaindex tömb."""
        a = np.asarray(self.img, dtype=np.uint8).reshape(self.h, SS, self.w, SS)
        a = a.transpose(0, 2, 1, 3).reshape(self.h, self.w, SS * SS)
        counts = np.zeros((self.h, self.w, 16), dtype=np.int16)
        for k in range(16):
            counts[..., k] = (a == k).sum(axis=2)
        # kis előny a nem-átlátszó színeknek, hogy a vékony vonalak ne tűnjenek el
        counts[..., TRANSPARENT] = counts[..., TRANSPARENT] - 2
        return counts.argmax(axis=2).astype(np.uint8)

    def to_png(self, path):
        save_indices_png(self.indices(), path)


def save_indices_png(idx: np.ndarray, path):
    h, w = idx.shape
    rgba = np.zeros((h, w, 4), dtype=np.uint8)
    pal = np.array(PALETTE, dtype=np.uint8)
    rgba[..., :3] = pal[idx]
    rgba[..., 3] = np.where(idx == TRANSPARENT, 0, 255)
    Image.fromarray(rgba, "RGBA").save(path)


def load_png_indices(path) -> np.ndarray:
    """PNG → VT palettaindexek (a legközelebbi palettaszín; alfa < 128 → átlátszó)."""
    im = Image.open(path).convert("RGBA")
    a = np.asarray(im, dtype=np.int32)
    rgb = a[..., :3]
    pal = np.array(PALETTE, dtype=np.int32)
    d = ((rgb[..., None, :] - pal[None, None, :, :]) ** 2).sum(axis=3)
    d[..., TRANSPARENT] += 10 ** 9  # magenta csak alfából lehet
    idx = d.argmin(axis=2).astype(np.uint8)
    idx[a[..., 3] < 128] = TRANSPARENT
    return idx


def pack_4bit(idx: np.ndarray) -> bytes:
    """ISO 11783-6 4 bites kép: soronként, pixelpáronként egy bájt, felső félbájt az első."""
    h, w = idx.shape
    assert w % 2 == 0, "páros szélesség kell a 4 bites képhez"
    hi = idx[:, 0::2].astype(np.uint8) << 4
    lo = idx[:, 1::2].astype(np.uint8)
    return (hi | lo).tobytes()
