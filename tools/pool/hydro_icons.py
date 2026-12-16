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


def boom_bar(s: Svg, y=BOOM_Y, x0=4, x1=124, fill=GREY):
    """hátulnézeti keret egy darabban (ne hasonlítson a szakaszkijelzésre)"""
    s.rect(x0, y, x1, y + BOOM_H, fill, sw=4, rx=4)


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


# ------------------------------------------------------------------ keret ki- / behajtás (felülnézet, félig nyitott „W”)
# A W pontjai: bal csúcs, bal csukló, közép bal, közép jobb, jobb csukló, jobb csúcs. A tartály (zöld) elöl.
# Nyitáskor a karok a vízszintes (kinyitott) helyzet felé fordulnak, csukáskor attól el – a zöld ívelt nyíl
# a mozgó kar végénél ezt mutatja; a mozgó karok fehérek, a többi szürke.
def w_points(tip_l, joint_l, centre_l):
    """a bal oldal pontjai; a jobb oldal tükrözve (x → 128 − x)"""
    return {"tip_l": tip_l, "joint_l": joint_l, "centre_l": centre_l,
            "centre_r": (128 - centre_l[0], centre_l[1]), "joint_r": (128 - joint_l[0], joint_l[1]),
            "tip_r": (128 - tip_l[0], tip_l[1])}


ARMS = {"inner_l": ("centre_l", "joint_l"), "outer_l": ("joint_l", "tip_l"),
        "inner_r": ("centre_r", "joint_r"), "outer_r": ("joint_r", "tip_r")}


def arm(s: Svg, a, b, fill, w_out=15, w_in=8):
    s.line([a, b], INK, w_out)
    s.line([a, b], fill, w_in)


def arm_arrow(s: Svg, pivot, end, opening, side, r=None, sw=6, head=9, span=32):
    """ívelt nyíl a kar vége körül: nyitás = a vízszintes felé, csukás = attól el"""
    ang = math.degrees(math.atan2(end[1] - pivot[1], end[0] - pivot[0]))
    target = 180.0 if side == "l" else 0.0
    diff = (target - ang + 540.0) % 360.0 - 180.0   # a legrövidebb út a vízszintes (kinyitott) helyzet felé
    toward = 1 if diff > 0 else -1
    d = toward if opening else -toward
    r = r or math.hypot(end[0] - pivot[0], end[1] - pivot[1]) * 0.8
    a0 = ang - d * span * 0.3
    arc_arrow(s, pivot[0], pivot[1], r, a0, a0 + d * span, GREEN, sw, head)


def boom_w(s: Svg, pts, hl=(), arrows=None, tank_box=(50, 8, 78, 60), frame_w=15):
    x0, y0, x1, y1 = tank_box
    s.rect(x0, y0, x1, y1, GREEN, sw=4, rx=6)
    s.line([pts["centre_l"], pts["centre_r"]], INK, frame_w)
    s.line([pts["centre_l"], pts["centre_r"]], DARK, frame_w - 7)
    for name, (a, b) in ARMS.items():
        arm(s, pts[a], pts[b], WHITE if name in hl else GREY)
    if arrows is not None:
        for name in hl:
            pa, pb = ARMS[name]
            arm_arrow(s, pts[pa], pts[pb], arrows, name[-1], r=math.hypot(
                pts[pb][0] - pts[pa][0], pts[pb][1] - pts[pa][1]) * 0.62, span=40)


ICON_W = w_points((14, 34), (32, 106), (50, 66))
for set_name, parts in SETS.items():
    for d, dname in enumerate(("open", "close")):
        s = icon(f"fold_{set_name}_{dname}", f"Keret {set_name} {dname}")
        boom_w(s, ICON_W, parts, arrows=(d == 0))

# AUX: általános nyitószelep (1–4) – a jelentése a gépen beállított nyitási változattól függ
for n in range(1, 5):
    for d, dname in enumerate(("open", "close")):
        s = icon(f"foldn_{n}_{dname}", f"Nyitoszelep {n} {dname}")
        boom_w(s, ICON_W, tuple(ARMS), arrows=(d == 0))
        s.circle(64, 92, 20, WHITE, sw=5)
        s.text(str(n), 57, 82, 20, INK, sw=6)

# ------------------------------------------------------------------ emelés, billentés, szárnyak
for d, dname in enumerate(("up", "down")):
    s = icon(f"lift_{dname}", "Keret emeles" if d == 0 else "Keret leengedes")
    s.rect(46, 62, 82, 84, GREEN, sw=4, rx=6)
    boom_bar(s, y=BOOM_Y + 4, fill=WHITE)
    if d == 0:
        arrow(s, 64, 52, 64, 8, sw=9, head=14)
    else:
        arrow(s, 64, 8, 64, 52, sw=9, head=14)

for d, (dname, deg) in enumerate((("left", -10), ("right", 10))):
    s = icon(f"tilt_{dname}", "Keret billentes " + dname)
    s.add(f'<g transform="rotate({deg} 64 92)">')
    tank(s, 50, 84)
    boom_bar(s, y=BOOM_Y + 4, fill=WHITE)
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
        boom_bar(s, x0=31 if side == "l" else 4, x1=124 if side == "l" else 97)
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
    boom_bar(s, y=BOOM_Y + 6)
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

# ------------------------------------------------------------------ belépés, lapozás
s = icon("hyd", "Hidraulika")
boom_w(s, ICON_W, ("outer_l", "outer_r"), arrows=True)

for m in range(2, 5):
    for n in range(1, m + 1):
        s = icon(f"page_{n}_{m}", f"Lap {n}/{m}")
        s.text(f"{n}/{m}", 26, 8, 40, INK, sw=7)
        s.add('<path d="M34 70H94" stroke="#1e5bd8" stroke-width="7"/>')
        s.add('<path d="M80 58L94 70L80 82" stroke="#1e5bd8" stroke-width="7"/>')
        for i in range(m):
            cx = 64 + (i - (m - 1) / 2) * 24
            s.circle(round(cx), 100, 8, GREEN if i == n - 1 else WHITE, sw=5)


# ------------------------------------------------------------------ a Hidraulika maszk rajza (csempék)
# A felülnézeti W a maszkon 5 csempéből áll (bal külső, bal belső, közép, jobb belső, jobb külső kar); minden
# csempének több állapota van (képcsere objektummutatóval – nincs átlátszóság, minden megjelenítőn működik).
# Maszk-koordináták: a rajz területe x 8–472, y 44–176; TILE_S × TILE_S-es SVG, a bal felső TW × TILE_H rész kell.
TILE_S, TILE_H = 132, 132
TILES = {"outer_l": (8, 104), "inner_l": (104, 200), "centre": (200, 280), "inner_r": (280, 376), "outer_r": (376, 472)}
PAGE_W = {"tip_l": (18, 66), "joint_l": (104, 166), "centre_l": (200, 124), "centre_r": (280, 124),
          "joint_r": (376, 166), "tip_r": (462, 66)}
ARM_STATES = ("idle", "open", "mv_open", "mv_close")   # áll, kinyitva (végállás), nyílik, csukódik
CENTRE_STATES = ("idle", "lift_up", "lift_down", "tilt_l", "tilt_r")


def tile(name, state):
    x0, _x1 = TILES[name]
    s = Svg(f"Hidraulika csempe {name} {state}")
    s.add(f'<g transform="translate({-x0} -44)">')
    if name == "centre":
        s.rect(216, 52, 264, 114, GREEN, sw=4, rx=8)
        s.line([PAGE_W["centre_l"], PAGE_W["centre_r"]], INK, 17)
        s.line([PAGE_W["centre_l"], PAGE_W["centre_r"]], DARK, 9)
        if state == "lift_up":
            arrow(s, 240, 108, 240, 58, WHITE, sw=9, head=16)
        elif state == "lift_down":
            arrow(s, 240, 58, 240, 108, WHITE, sw=9, head=16)
        elif state in ("tilt_l", "tilt_r"):
            arc_arrow(s, 240, 136, 52, -62 if state == "tilt_l" else -118, -118 if state == "tilt_l" else -62,
                      WHITE, 8, 13)
    else:
        a, b = ARMS[name]
        fill = {"idle": GREY, "open": WHITE}.get(state, GREEN)
        s.line([PAGE_W[a], PAGE_W[b]], INK, 19)
        s.line([PAGE_W[a], PAGE_W[b]], fill, 11)
        if state.startswith("mv_"):
            length = math.hypot(PAGE_W[b][0] - PAGE_W[a][0], PAGE_W[b][1] - PAGE_W[a][1])
            arm_arrow(s, PAGE_W[a], PAGE_W[b], state == "mv_open", name[-1], r=length * (0.55 if "inner" in name else 0.8),
                      sw=7, head=13, span=36 if "outer" in name else 30)
    s.add("</g>")
    return s.svg().replace('viewBox="0 0 128 128"', f'viewBox="0 0 {TILE_S} {TILE_S}"').replace(
        'width="128" height="128"', f'width="{TILE_S}" height="{TILE_S}"')


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for name, s in ICONS.items():
        (OUT / f"{name}.svg").write_text(s.svg(), encoding="utf-8")
    for name in TILES:
        for st in (CENTRE_STATES if name == "centre" else ARM_STATES):
            (OUT / f"t_{name}_{st}.svg").write_text(tile(name, st), encoding="utf-8")
    print(f"{len(ICONS)} hidraulika ikon → {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
