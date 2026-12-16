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


ICONS: dict[str, Svg] = {}


def icon(name, title):
    s = Svg(title)
    ICONS[name] = s
    return s


# ------------------------------------------------------------------ hátulnézeti, rácsos szórókeret (sematikus)
# 5 rész: középrész, belső és külső tagok, kifelé vékonyodó rácsos tartó (felső és alsó öv + átlók).
SEG = (("outer_l", -1.0, -0.58), ("inner_l", -0.58, -0.18), ("centre", -0.18, 0.18), ("inner_r", 0.18, 0.58),
       ("outer_r", 0.58, 1.0))


def seg_height(u, h):
    """a tartó magassága a középtől mért u (0…1) arányos távolságban"""
    u = abs(u)
    return h if u <= 0.18 else h * (1.0 - 0.55 * (u - 0.18) / 0.82)


def truss(s: Svg, cx, cy, half, h, fills=None, sw=3.0, dsw=2.0, wing=None, tilt=0.0):
    """rácsos keret hátulnézetben. fills: rész → szín; wing: (oldal 'l'/'r', szög) – a külső tag elfordul"""
    fills = fills or {}
    s.add(f'<g transform="rotate({tilt} {cx} {cy})">')
    for name, u0, u1 in SEG:
        x0, x1 = cx + u0 * half, cx + u1 * half
        h0, h1 = seg_height(u0, h), seg_height(u1, h)
        top0, top1 = cy - h0 / 2, cy - h1 / 2
        bot0, bot1 = cy + h0 / 2, cy + h1 / 2
        g = ""
        if wing and name == "outer_" + wing[0]:
            px = x1 if wing[0] == "l" else x0      # a belső tag felőli csukló (alsó öv)
            py = bot1 if wing[0] == "l" else bot0
            g = f'<g transform="rotate({wing[1]} {px:.1f} {py:.1f})">'
            s.add(g)
        fill = fills.get(name, GREY if name != "centre" else DARK)
        s.poly([(x0, top0), (x1, top1), (x1, bot1), (x0, bot0)], fill, sw=sw)
        n = max(2, round((x1 - x0) / (h * 0.9)))
        pts = []
        for k in range(n + 1):
            t = k / n
            x = x0 + (x1 - x0) * t
            hh = h0 + (h1 - h0) * t
            pts.append((x, cy - hh / 2 if k % 2 else cy + hh / 2))
        s.line(pts, INK, dsw)
        if g:
            s.add("</g>")
    s.add("</g>")


# ------------------------------------------------------------------ felülnézet: fejjel lefelé W (a tagok a tartály mellé csukódnak)
# Oldalanként két tag: a belső a középrész csuklójától előre (felfelé) és kifelé, a külső a csuklótól vissza
# (lefelé) és kifelé. Nyitás: a tagok kifelé fordulnak (zöld nyíl kifelé), csukás: befelé.
ARMS = {"inner_l": ("hinge_l", "joint_l"), "outer_l": ("joint_l", "tip_l"),
        "inner_r": ("hinge_r", "joint_r"), "outer_r": ("joint_r", "tip_r")}


def mirror(pts, cx):
    out = dict(pts)
    for k in list(pts):
        if k.endswith("_l"):
            out[k[:-2] + "_r"] = (2 * cx - pts[k][0], pts[k][1])
    return out


def topview(s: Svg, pts, cx, tank_box, frame, hl=(), arrows=None, k=1.0, arm_fill=GREY, hl_fill=WHITE,
            arrow_y=None, joints=True):
    x0, y0, x1, y1 = tank_box
    s.rect(x0, y0, x1, y1, GREEN, sw=4 * k, rx=10 * k)
    fx0, fy0, fx1, fy1 = frame
    s.rect(fx0, fy0, fx1, fy1, DARK, sw=4 * k, rx=3 * k)
    for name, (a, b) in ARMS.items():
        s.line([pts[a], pts[b]], INK, 15 * k)
        s.line([pts[a], pts[b]], hl_fill if name in hl else arm_fill, 9 * k)
    if joints:
        for j in ("hinge_l", "hinge_r", "joint_l", "joint_r"):
            s.circle(*pts[j], 5.5 * k, DARK, sw=3 * k)
    if arrows is None:
        return
    for name in hl:
        side = -1 if name.endswith("_l") else 1
        d = 1 if arrows else -1                      # 1: kifelé (nyit), −1: befelé (csuk)
        if name.startswith("inner"):
            px, y = pts["joint" + name[-2:]][0], arrow_y[0]
        else:
            px, y = pts["tip" + name[-2:]][0], arrow_y[1]
        L = 22 * k
        xa, xb = (px - side * L * 0.35, px + side * L * 0.65) if d > 0 else (px + side * L * 0.65, px - side * L * 0.35)
        arrow(s, xa, y, xb, y, GREEN, 7 * k, 10 * k)


ICON_PTS = mirror({"hinge_l": (42, 101), "joint_l": (32, 34), "tip_l": (18, 96)}, 64)
ICON_ARGS = dict(cx=64, tank_box=(52, 28, 76, 92), frame=(38, 96, 90, 106), arrow_y=(16, 116))

for set_name, parts in SETS.items():
    for d, dname in enumerate(("open", "close")):
        s = icon(f"fold_{set_name}_{dname}", f"Keret {set_name} {dname}")
        topview(s, ICON_PTS, hl=parts, arrows=(d == 0), **ICON_ARGS)

# AUX: általános nyitószelep (1–4) – a jelentése a gépen beállított nyitási változattól függ
for n in range(1, 5):
    for d, dname in enumerate(("open", "close")):
        s = icon(f"foldn_{n}_{dname}", f"Nyitoszelep {n} {dname}")
        topview(s, ICON_PTS, hl=tuple(ARMS), arrows=(d == 0), **ICON_ARGS)
        s.circle(64, 62, 17, WHITE, sw=5)
        s.text(str(n), 58, 53, 18, INK, sw=6)

# ------------------------------------------------------------------ emelés, billentés, szárnyak (hátulnézet)
ALL_WHITE = {n: WHITE for n, _a, _b in SEG if n != "centre"}
for d, dname in enumerate(("up", "down")):
    s = icon(f"lift_{dname}", "Keret emeles" if d == 0 else "Keret leengedes")
    truss(s, 64, 92, 60, 20, ALL_WHITE)
    if d == 0:
        arrow(s, 64, 70, 64, 18, sw=9, head=14)
    else:
        arrow(s, 64, 18, 64, 70, sw=9, head=14)

for d, (dname, deg) in enumerate((("left", -9), ("right", 9))):
    s = icon(f"tilt_{dname}", "Keret billentes " + dname)
    truss(s, 64, 84, 60, 20, ALL_WHITE, tilt=deg)
    if d == 0:
        arc_arrow(s, 64, 84, 52, -150, -205)
    else:
        arc_arrow(s, 64, 84, 52, -30, 25)

for side in ("l", "r"):
    for d, dname in enumerate(("up", "down")):
        s = icon(f"wing{side}_{dname}", f"Szarny {side} {dname}")
        sign = 1 if side == "l" else -1
        deg = (26 if d == 0 else -18) * sign
        truss(s, 64, 84, 60, 20, {"outer_" + side: WHITE}, wing=(side, deg))
        x = 22 if side == "l" else 106
        if d == 0:
            arrow(s, x, 62, x, 18)
        else:
            arrow(s, x, 22, x, 66)

# ------------------------------------------------------------------ ingazár, vonórúd, szabad funkciók
for d, dname in enumerate(("lock", "unlock")):
    s = icon(f"lock_{dname}", "Ingazar " + dname)
    truss(s, 64, 100, 60, 18)
    s.rect(44, 44, 84, 78, GREEN if d == 0 else GREY, sw=5, rx=6)
    if d == 0:
        s.add('<path d="M51 44V31a13 13 0 0 1 26 0V44" stroke-width="7"/>')
    else:
        s.add('<path d="M51 44V31a13 13 0 0 1 26 0V24" stroke-width="7" transform="translate(20 -6)"/>')
    s.circle(64, 60, 5, INK, sw=2)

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
topview(s, ICON_PTS, hl=tuple(ARMS), arrows=True, **ICON_ARGS)

for m in range(2, 5):
    for n in range(1, m + 1):
        s = icon(f"page_{n}_{m}", f"Lap {n}/{m}")
        s.text(f"{n}/{m}", 26, 8, 40, INK, sw=7)
        s.add('<path d="M34 70H94" stroke="#1e5bd8" stroke-width="7"/>')
        s.add('<path d="M80 58L94 70L80 82" stroke="#1e5bd8" stroke-width="7"/>')
        for i in range(m):
            cx = 64 + (i - (m - 1) / 2) * 24
            s.circle(round(cx), 100, 8, GREEN if i == n - 1 else WHITE, sw=5)


# ------------------------------------------------------------------ a Hidraulika maszk rajza
# Felülnézet (fejjel lefelé W) 5 csempéből: bal külső tag, bal belső tag, közép (tartály + középrész, állandó),
# jobb belső, jobb külső; tagonként 4 állapotkép (áll / kinyitva / nyílik / csukódik), objektummutatóval
# cserélve. Alatta hátulnézeti rácsos keret: áll / emel / süllyeszt / billen / szárny fel-le.
# Maszk-koordináták: felülnézet x 8–472, y TOP_Y0 … +TOP_H; hátulnézet x 4–476, y REAR_Y0 … +REAR_H.
TOP_Y0, TOP_H = 42, 140
REAR_Y0, REAR_W, REAR_H = 184, 472, 58
PAGE_PTS = mirror({"hinge_l": (190, 167), "joint_l": (150, 76), "tip_l": (100, 150)}, 240)
TILES = {"outer_l": (8, 150), "inner_l": (150, 190), "centre": (190, 290), "inner_r": (290, 330), "outer_r": (330, 472)}
ARM_STATES = ("idle", "open", "moving")   # áll, kinyitva (végállás), mozog – az irányt külön nyíl mutatja
# Mozgásnyilak (külön, elrejthető konténerekben a rajz fölötti / alatti üres sávban): a belső tagé fent a
# csukló fölött, a külső tagé lent a tag vége alatt; kifelé = nyit, befelé = csuk.
ARROW_W, ARROW_H = 40, 18
REAR_STATES = ("idle", "lift_up", "lift_down", "tilt_l", "tilt_r", "wingl_up", "wingl_down", "wingr_up", "wingr_down")


def sized(s: Svg, size):
    return s.svg().replace('viewBox="0 0 128 128"', f'viewBox="0 0 {size} {size}"').replace(
        'width="128" height="128"', f'width="{size}" height="{size}"')


def tile(name, state):
    x0, _x1 = TILES[name]
    s = Svg(f"Hidraulika csempe {name} {state}")
    s.add(f'<g transform="translate({-x0} {-TOP_Y0})">')
    if name == "centre":
        s.rect(212, 64, 268, 156, GREEN, sw=4, rx=12)
        s.rect(186, 160, 294, 174, DARK, sw=4, rx=3)
    else:
        a, b = ARMS[name]
        fill = {"idle": GREY, "open": WHITE}.get(state, GREEN)
        s.line([PAGE_PTS[a], PAGE_PTS[b]], INK, 21)
        s.line([PAGE_PTS[a], PAGE_PTS[b]], fill, 13)
    # csuklók: a szomszédos csempék mindegyike rajzolja (a vágás így nem látszik)
    for j in ("hinge_l", "hinge_r", "joint_l", "joint_r"):
        s.circle(*PAGE_PTS[j], 10, DARK, sw=4)
    s.add("</g>")
    return sized(s, 160)


def arrow_pic(d):
    s = Svg("nyil " + d)
    if d == "left":
        arrow(s, 36, 9, 5, 9, GREEN, 7, 9)
    else:
        arrow(s, 4, 9, 35, 9, GREEN, 7, 9)
    return sized(s, ARROW_W)


def rear(state):
    s = Svg(f"Hidraulika hatulnezet {state}")
    cx, cy, half, h = REAR_W / 2, 36, 214, 22
    fills, wing, tilt = {}, None, 0.0
    if state in ("lift_up", "lift_down", "tilt_l", "tilt_r"):
        fills = {n: GREEN for n, _a, _b in SEG if n != "centre"}
        tilt = {"tilt_l": -3.5, "tilt_r": 3.5}.get(state, 0.0)
    elif state.startswith("wing"):
        side = state[4]
        fills = {"outer_" + side: GREEN}
        wing = (side, (14 if state.endswith("up") else -10) * (1 if side == "l" else -1))
    truss(s, cx, cy, half, h, fills, sw=3, dsw=2, wing=wing, tilt=tilt)
    if state == "lift_up":
        arrow(s, cx, 22, cx, 2, GREEN, 7, 10)
    elif state == "lift_down":
        arrow(s, cx, 2, cx, 22, GREEN, 7, 10)
    elif state == "tilt_l":
        arrow(s, 60, 6, 60, 26, GREEN, 7, 10), arrow(s, REAR_W - 60, 26, REAR_W - 60, 6, GREEN, 7, 10)
    elif state == "tilt_r":
        arrow(s, 60, 26, 60, 6, GREEN, 7, 10), arrow(s, REAR_W - 60, 6, REAR_W - 60, 26, GREEN, 7, 10)
    elif wing:
        x = 40 if wing[0] == "l" else REAR_W - 40
        if state.endswith("up"):
            arrow(s, x, 24, x, 4, GREEN, 7, 10)
        else:
            arrow(s, x, 34, x, 54, GREEN, 7, 10)
    return sized(s, REAR_W)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for name, s in ICONS.items():
        (OUT / f"{name}.svg").write_text(s.svg(), encoding="utf-8")
    for name in TILES:
        for st in (("idle",) if name == "centre" else ARM_STATES):
            (OUT / f"t_{name}_{st}.svg").write_text(tile(name, st), encoding="utf-8")
    for d in ("left", "right"):
        (OUT / f"a_{d}.svg").write_text(arrow_pic(d), encoding="utf-8")
    for st in REAR_STATES:
        (OUT / f"r_{st}.svg").write_text(rear(st), encoding="utf-8")
    print(f"{len(ICONS)} hidraulika ikon → {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
