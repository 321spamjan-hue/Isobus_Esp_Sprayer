#!/usr/bin/env python3
"""A permetező saját ikonjai az ESC ikonkészlet stílusában (SVG, 128×128 viewBox): #171717 körvonal,
5–6 px vonal, lekerekített végek, zöld / szürke / piros / kék kitöltés – ugyanaz a stílus, mint a
vetőgép- és a szóróvezérlőnél. A közös ikonok (főkapcsoló, beállítások, vissza, nyugtázás, TC,
geometria, kapcsolók, kalibrálás, nyomás, sebesség, gép, diagnosztika …) a két másik projektből
változatlanul vannak átvéve (assets/svg/), így a három rendszer ugyanazokkal a piktogramokkal tanulható.

Futtatás:  python tools/pool/esc_icons.py   (az assets/svg/{main,softkeys,menu}/ alá ír)
"""
from __future__ import annotations

from pathlib import Path

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "assets" / "svg"

INK = "#171717"
GREEN = "#258b28"
GREY = "#8a8a8a"
LIGHT = "#bdbdbd"
RED = "#d32020"
YELLOW = "#ffd600"
BLUE = "#1e5bd8"
WATER = "#2f7fe0"
WHITE = "white"


def svg(title: str, body: str, sw: float = 6) -> str:
    return (f'<svg xmlns="http://www.w3.org/2000/svg" width="128" height="128" viewBox="0 0 128 128">'
            f'<title>{title}</title><g fill="none" stroke="{INK}" stroke-width="{sw}" stroke-linecap="round" '
            f'stroke-linejoin="round">{body}</g></svg>')


# ---------------------------------------------------------------- vonalas számjegyek / betűk (5,5 × 10 rács)
GLYPHS = {
    "0": [[(2.75, 0), (5, 1.2), (5.5, 5), (5, 8.8), (2.75, 10), (0.5, 8.8), (0, 5), (0.5, 1.2), (2.75, 0)]],
    "1": [[(1.5, 2), (3.5, 0), (3.5, 10)]],
    "2": [[(0, 2.5), (1.2, 0.4), (3, 0), (4.6, 0.6), (5.5, 2.4), (5, 4.5), (0, 10), (5.5, 10)]],
    "3": [[(0.3, 1.2), (2, 0), (4.2, 0.3), (5.3, 1.8), (5, 3.8), (2.4, 4.9)],
          [(2.4, 4.9), (4.8, 5.8), (5.5, 7.8), (4.6, 9.5), (2.6, 10), (0.3, 8.9)]],
    "4": [[(4, 10), (4, 0), (0, 7), (5.5, 7)]],
    "5": [[(5, 0), (0.6, 0), (0.3, 4.5), (2.6, 3.8), (4.6, 4.4), (5.5, 6.6), (5, 8.8), (2.8, 10), (0.3, 9)]],
    "6": [[(4.8, 0.6), (2.8, 0), (1, 1), (0.1, 4), (0, 6.5), (0.8, 9), (2.8, 10), (4.8, 9), (5.5, 7), (4.8, 5),
           (2.8, 4.3), (0.8, 5.2), (0.1, 6.5)]],
    "7": [[(0, 0), (5.5, 0), (2, 10)]],
    "8": [[(2.75, 4.8), (0.8, 3.8), (0.6, 1.6), (1.8, 0.2), (3.7, 0.2), (4.9, 1.6), (4.7, 3.8), (2.75, 4.8),
           (0.5, 6), (0, 8), (1.2, 9.7), (2.75, 10), (4.3, 9.7), (5.5, 8), (5, 6), (2.75, 4.8)]],
    "9": [[(0.7, 9.4), (2.7, 10), (4.5, 9), (5.4, 6), (5.5, 3.5), (4.7, 1), (2.7, 0), (0.7, 1), (0, 3), (0.7, 5),
           (2.7, 5.7), (4.7, 4.8), (5.4, 3.5)]],
    "A": [[(0, 10), (2.75, 0), (5.5, 10)], [(1.0, 6.5), (4.5, 6.5)]],
    "B": [[(0, 0), (0, 10), (3.5, 10), (5.2, 9), (5.5, 7.4), (4.6, 5.6), (3.2, 5), (0, 5)],
          [(0, 0), (3, 0), (4.6, 0.8), (5, 2.4), (4.4, 4.2), (3.2, 5)]],
    "C": [[(5.3, 1.4), (3.8, 0.1), (2.2, 0.1), (0.6, 1.4), (0, 5), (0.6, 8.6), (2.2, 9.9), (3.8, 9.9), (5.3, 8.6)]],
    "D": [[(0, 0), (0, 10), (2.6, 10), (4.6, 9), (5.5, 5), (4.6, 1), (2.6, 0), (0, 0)]],
    "J": [[(5, 0), (5, 7.6), (4, 9.6), (2.4, 10), (0.8, 9.4), (0.2, 8)]],
    "K": [[(0.3, 0), (0.3, 10)], [(5.3, 0), (0.6, 5.6)], [(2.2, 4.0), (5.5, 10)]],
    "+": [[(2.75, 2), (2.75, 8)], [(0, 5), (5.5, 5)]],
    "-": [[(0.3, 5), (5.2, 5)]],
    "/": [[(0.5, 10), (5, 0)]],
    "%": [[(0.6, 10), (4.9, 0)], [(0.3, 0.4), (2.0, 0.4), (2.0, 2.8), (0.3, 2.8), (0.3, 0.4)],
          [(3.5, 7.2), (5.2, 7.2), (5.2, 9.6), (3.5, 9.6), (3.5, 7.2)]],
}


def digit(ch: str, x: float, y: float, h: float, color=INK, w=6) -> tuple[str, float]:
    s = h / 10.0
    out = []
    for stroke in GLYPHS[ch]:
        pts = " ".join(f"{x + px * s:.1f},{y + py * s:.1f}" for px, py in stroke)
        out.append(f'<polyline points="{pts}" stroke="{color}" stroke-width="{w}"/>')
    return "".join(out), 5.5 * s


def label(text: str, color=INK, h=46, y=62, w=8, cx=64) -> str:
    gap = h * 0.16
    widths = [digit(ch, 0, 0, h)[1] for ch in text]
    total = sum(widths) + gap * (len(text) - 1)
    x = cx - total / 2
    out = ""
    for ch, cw in zip(text, widths):
        out += digit(ch, x, y, h, color=color, w=w)[0]
        x += cw + gap
    return out


def badge(text: str, fill=GREEN, cx=100, cy=100, r=22) -> str:
    return (f'<circle cx="{cx}" cy="{cy}" r="{r}" fill="{fill}" stroke-width="5"/>' +
            label(text, WHITE, h=24, y=cy - 12, w=6, cx=cx))


# ---------------------------------------------------------------- építőelemek
def drop(cx: float, top: float, h: float, fill=WATER, sw=5) -> str:
    """Csepp (hegye felül)."""
    r = h * 0.36
    cy = top + h - r
    return (f'<path d="M{cx:.1f} {top:.1f} C{cx + r * 0.25:.1f} {top + h * 0.3:.1f} {cx + r:.1f} {cy - r * 0.4:.1f} '
            f'{cx + r:.1f} {cy:.1f} A{r:.1f} {r:.1f} 0 0 1 {cx - r:.1f} {cy:.1f} C{cx - r:.1f} {cy - r * 0.4:.1f} '
            f'{cx - r * 0.25:.1f} {top + h * 0.3:.1f} {cx:.1f} {top:.1f}Z" fill="{fill}" stroke-width="{sw}"/>')


def boom(y: float, cols: list[str], x0=8, x1=120, h=14, gap=4) -> str:
    """Szórókeret szakaszai (téglalapok)."""
    n = len(cols)
    w = (x1 - x0 - gap * (n - 1)) / n
    return "".join(f'<rect x="{x0 + i * (w + gap):.1f}" y="{y}" width="{w:.1f}" height="{h}" rx="3" fill="{c}" '
                   f'stroke-width="4"/>' for i, c in enumerate(cols))


def nozzle(cx: float, y: float, spray: bool, fill=GREEN, s=1.0) -> str:
    """Fúvókatartó: test + fúvóka, alatta permetkúp, ha működik."""
    body = (f'<rect x="{cx - 9 * s:.1f}" y="{y:.1f}" width="{18 * s:.1f}" height="{16 * s:.1f}" rx="3" '
            f'fill="{fill}" stroke-width="4"/>'
            f'<path d="M{cx - 5 * s:.1f} {y + 16 * s:.1f}h{10 * s:.1f}l-2 {7 * s:.1f}h{-6 * s:.1f}Z" fill="{INK}" '
            f'stroke-width="3"/>')
    if spray:
        body += (f'<path d="M{cx:.1f} {y + 24 * s:.1f}L{cx - 16 * s:.1f} {y + 52 * s:.1f}H{cx + 16 * s:.1f}Z" '
                 f'fill="{WATER}" stroke-width="3" opacity="0.9"/>')
    return body


def sprayer_mini(fill=GREEN) -> str:
    """Kis szórókeret 4 szakasszal és cseppekkel (a mennyiség-gombok alapja, mint a szórónál a szalag)."""
    s = boom(12, [fill, fill, fill, fill], h=12)
    for k in range(4):
        s += drop(22 + k * 28, 30, 18, WATER, 3.5)
    return s


def arrow(x0, x1, y, color, w=8) -> str:
    d = 1 if x1 > x0 else -1
    return (f'<path d="M{x0} {y}H{x1}" stroke="{color}" stroke-width="{w}"/>'
            f'<path d="M{x1 - d * 14} {y - 12}L{x1} {y}L{x1 - d * 14} {y + 12}" stroke="{color}" stroke-width="{w}"/>')


def tank(level: float, fill=WATER) -> str:
    s = '<rect x="26" y="14" width="76" height="96" rx="14" fill="white" stroke-width="6"/>'
    if level > 0:
        top = 108 - 90 * level
        s += f'<path d="M30 {top:.0f}H98V96a10 10 0 0 1 -10 10H40a10 10 0 0 1 -10 -10Z" fill="{fill}" stroke="none"/>'
    s += '<rect x="26" y="14" width="76" height="96" rx="14" stroke-width="6"/><path d="M52 8h24" stroke-width="7"/>'
    return s


ICONS: dict[str, str] = {}

# ---------------------------------------------------------------- mennyiség, mód (mint a szórónál, de szórókerettel)
ICONS["softkeys/softkey_rate_plus"] = svg("Mennyiseg +%", sprayer_mini() + label("+%", BLUE, y=66))
ICONS["softkeys/softkey_rate_minus"] = svg("Mennyiseg -%", sprayer_mini() + label("-%", BLUE, y=66))
ICONS["softkeys/softkey_rate_reset"] = svg("Mennyiseg 100%", sprayer_mini() + label("100%", INK, h=40, y=70, w=7))
ICONS["softkeys/softkey_mode_auto"] = svg("Szabalyzas automata", sprayer_mini() + label("A", GREEN, h=50, y=66, w=9))
ICONS["softkeys/softkey_mode_manual"] = svg("Kezi szabalyzas", sprayer_mini(GREY) + label("K", BLUE, h=50, y=66, w=9))

# ---------------------------------------------------------------- szakaszok
ICONS["softkeys/softkey_sections"] = svg("Szakaszok", boom(30, [GREEN, GREEN, LIGHT, GREEN], h=20) +
                                         "".join(drop(22 + k * 28, 62, 30) for k in (0, 1, 3)))
ICONS["softkeys/softkey_sec_all"] = svg("Minden szakasz", boom(30, [GREEN] * 4, h=20) +
                                        "".join(drop(22 + k * 28, 62, 30) for k in range(4)))
ICONS["softkeys/softkey_sec_auto"] = svg("Automata szakaszolas", boom(30, [GREEN, GREEN, LIGHT, GREEN], h=20) +
                                         "".join(drop(22 + k * 28, 62, 30) for k in (0, 1, 3)) +
                                         '<circle cx="100" cy="98" r="24" fill="white" stroke-width="5"/>' +
                                         label("A", GREEN, h=28, y=84, w=6, cx=100))
for _n in range(1, 17):
    _t = str(_n)
    ICONS[f"softkeys/softkey_sec_{_n}"] = svg(
        f"Szakasz {_n}", '<rect x="16" y="8" width="96" height="62" rx="10" fill="white" stroke-width="5"/>' +
        label(_t, BLUE, h=42, y=18, w=8) + boom(80, [GREEN], x0=24, x1=104, h=14) + drop(64, 98, 26))
# szám nélküli szakasz-ikon az AUX-N Touch Joysticknak (a számot a joystick írja a fehér mezőbe)
ICONS["softkeys/softkey_sec_blank"] = svg(
    "Szakasz", '<rect x="16" y="8" width="96" height="62" rx="10" fill="white" stroke-width="5"/>' +
    boom(80, [GREEN], x0=24, x1=104, h=14) + drop(64, 98, 26))


def seq(side: str, close: bool) -> str:
    """Müller-féle sorban kapcsolás: a szélső szakasz zár / nyit, nyíl a haladás irányába."""
    cols = [GREEN] * 4
    edge = 0 if side == "l" else 3
    if close:
        cols[edge] = LIGHT
    s = boom(58, cols, h=16)
    for k in range(4):
        if cols[k] == GREEN:
            s += drop(22 + k * 28, 80, 26)
    if close:
        x = 22 if side == "l" else 106
        s += f'<path d="M{x - 9} 82l18 18M{x + 9} 82l-18 18" stroke="{RED}" stroke-width="6"/>'
    inward = (side == "l") == close
    col = RED if close else GREEN
    s += arrow(30, 98, 30, col) if inward else arrow(98, 30, 30, col)
    s += label("B" if side == "l" else "J", INK, h=22, y=6, w=5, cx=12 if side == "l" else 116)
    return s


ICONS["softkeys/softkey_l_close"] = svg("Balrol zar", seq("l", True))
ICONS["softkeys/softkey_l_open"] = svg("Balra nyit", seq("l", False))
ICONS["softkeys/softkey_r_close"] = svg("Jobbrol zar", seq("r", True))
ICONS["softkeys/softkey_r_open"] = svg("Jobbra nyit", seq("r", False))


def edge(side: str, on: bool) -> str:
    """Szélszóró fúvóka (Müller peremfúvóka): a keret vége, kifelé szóró legyező."""
    if side == "l":
        s = boom(30, [GREEN, GREEN], x0=60, x1=120, h=16)
        s += nozzle(48, 26, False)
        if on:
            s += f'<path d="M48 52L8 112H40Z" fill="{WATER}" stroke-width="4"/>'
        s += arrow(110, 80, 92, GREEN if on else GREY, 7)
    else:
        s = boom(30, [GREEN, GREEN], x0=8, x1=68, h=16)
        s += nozzle(80, 26, False)
        if on:
            s += f'<path d="M80 52L120 112H88Z" fill="{WATER}" stroke-width="4"/>'
        s += arrow(18, 48, 92, GREEN if on else GREY, 7)
    if not on:
        x = 34 if side == "l" else 94
        s += f'<path d="M{x - 14} 66l28 28M{x + 14} 66l-28 28" stroke="{RED}" stroke-width="7"/>'
    return s


for _sd in ("l", "r"):
    for _on in (True, False):
        ICONS[f"softkeys/softkey_edge_{_sd}_{'on' if _on else 'off'}"] = svg(
            f"Szelszoro {_sd} {'be' if _on else 'ki'}", edge(_sd, _on))

# ---------------------------------------------------------------- nyomás nullázás, tartály, számlálók
ICONS["softkeys/softkey_zero"] = svg(
    "Nyomas nullazas", '<circle cx="64" cy="58" r="46" fill="white"/>' + label("0", BLUE, h=50, y=33, w=9) +
    '<path d="M30 112h68" stroke-width="6"/>')
ICONS["softkeys/softkey_tank_full"] = svg("Tartaly tele", tank(1.0) + f'<path d="M64 70V40M50 54l14-14 14 14" '
                                          f'stroke="white" stroke-width="7"/>')
ICONS["softkeys/softkey_tank_empty"] = svg("Tartaly ures", tank(0.0) + f'<path d="M44 52l40 40M84 52l-40 40" '
                                           f'stroke="{RED}" stroke-width="7"/>')
ICONS["softkeys/softkey_equal"] = svg(
    "Egyenlo osztas", boom(30, [GREEN] * 4, h=18) + '<path d="M8 76h112" stroke-width="5"/>' +
    "".join(f'<path d="M{x} 66v20" stroke-width="5"/>' for x in (8, 36, 64, 92, 120)) +
    f'<path d="M44 100h40M44 112h40" stroke="{BLUE}" stroke-width="6"/>')
ICONS["softkeys/softkey_reset_day"] = svg(
    "Napi szamlalo torles", '<rect x="12" y="16" width="104" height="96" rx="12" fill="white"/>' +
    label("0", RED, h=50, y=40, w=9) + '<path d="M28 34h72" stroke-width="6"/>')

# ---------------------------------------------------------------- több fúvókás tartó (tandem / quattro)
def holder(active: list[bool], num: str | None = None) -> str:
    s = '<path d="M8 18h112" stroke-width="7"/><path d="M64 18v12" stroke-width="6"/>'
    xs = [22, 50, 78, 106]
    for x, a in zip(xs, active):
        s += nozzle(x, 30, a, GREEN if a else LIGHT, 0.9)
    if num:
        s += f'<rect x="88" y="78" width="36" height="44" rx="7" fill="white" stroke-width="5"/>' + \
             label(num, BLUE, h=28, y=86, w=6, cx=106)
    return s


ICONS["softkeys/softkey_nozzles"] = svg("Fuvokatarto", holder([True, False, True, False]))
for _k in range(4):
    _a = [i == _k for i in range(4)]
    ICONS[f"softkeys/softkey_noz_{_k + 1}"] = svg(f"Fuvoka {'ABCD'[_k]}", holder(_a, "ABCD"[_k]))
ICONS["softkeys/softkey_noz_auto"] = svg(
    "Fuvokavaltas automata", holder([True, True, False, False]) +
    '<circle cx="100" cy="98" r="24" fill="white" stroke-width="5"/>' + label("A", GREEN, h=28, y=84, w=6, cx=100))

# ---------------------------------------------------------------- menügombok (a beállítások csoportjai / oldalai)
ICONS["menu/menu_rate"] = svg(
    "Kijuttatas", f'<path d="M6 116l20-34h96v34Z" fill="{GREEN}" stroke-width="5"/>' +
    "".join(f'<path d="M{x} 110l8-20" stroke="#7fd36b" stroke-width="5"/>' for x in (26, 50, 74, 98)) +
    drop(76, 6, 66))
ICONS["menu/menu_nozzles"] = svg(
    "Fuvoka es nyomas", '<path d="M8 20h112" stroke-width="7"/>' + nozzle(40, 26, True, GREEN, 1.3) +
    '<circle cx="96" cy="86" r="26" fill="white" stroke-width="5"/>'
    f'<path d="M96 86L110 72" stroke="{RED}" stroke-width="6"/><circle cx="96" cy="86" r="5" fill="{INK}"/>')
ICONS["menu/menu_combos"] = svg("Fuvokakombinaciok", holder([True, True, False, True]) +
                                '<path d="M14 116h100" stroke-width="5"/>')
ICONS["menu/menu_widths"] = svg(
    "Szakaszszelesseg", boom(24, [GREEN, BLUE, GREEN], h=20) + '<path d="M8 76h112" stroke-width="5"/>' +
    "".join(f'<path d="M{x} 62v28" stroke-width="5"/>' for x in (8, 45, 83, 120)) +
    f'<path d="M50 104h28M58 96l-8 8 8 8M70 96l8 8-8 8" stroke="{BLUE}" stroke-width="5"/>')
ICONS["menu/menu_offsets"] = svg(
    "Szakasz eltolas", f'<rect x="8" y="60" width="32" height="16" rx="3" fill="{GREEN}" stroke-width="4"/>'
    f'<rect x="48" y="32" width="32" height="16" rx="3" fill="{BLUE}" stroke-width="4"/>'
    f'<rect x="88" y="60" width="32" height="16" rx="3" fill="{GREEN}" stroke-width="4"/>'
    '<path d="M8 96h112" stroke-width="4" stroke-dasharray="8 6"/>'
    f'<path d="M64 52v38M54 62l10-10 10 10" stroke="{RED}" stroke-width="6"/>')
ICONS["menu/menu_edge"] = svg("Szelszoro", edge("r", True))
ICONS["menu/menu_flow"] = svg(
    "Atfolyasmero", '<path d="M6 52h116v28H6Z" fill="#d9d9d9" stroke-width="5"/>'
    '<circle cx="64" cy="66" r="26" fill="white" stroke-width="5"/>' + arrow(46, 84, 66, BLUE, 6) +
    drop(64, 96, 28))
ICONS["menu/menu_tank"] = svg("Tartaly", tank(0.6))
ICONS["menu/menu_outputs"] = svg(
    "Kimenetek", '<rect x="10" y="22" width="108" height="84" rx="8" fill="#d9d9d9" stroke-width="5"/>' +
    "".join(f'<rect x="{20 + k * 25}" y="36" width="16" height="30" rx="3" fill="{GREEN if k % 2 == 0 else "white"}" '
            f'stroke-width="4"/>' for k in range(4)) +
    '<path d="M24 86h80" stroke-width="5"/><circle cx="24" cy="86" r="6" fill="#171717"/>'
    '<circle cx="104" cy="86" r="6" fill="#171717"/>')

ICONS["menu/menu_machine"] = svg(
    "Gep (permetezo)", f'<path d="M64 6v14" stroke-width="6"/>'
    '<rect x="34" y="18" width="60" height="62" rx="14" fill="white" stroke-width="6"/>'
    f'<path d="M38 50h52v18a10 10 0 0 1 -10 10H48a10 10 0 0 1 -10 -10Z" fill="{WATER}" stroke="none"/>'
    '<rect x="34" y="18" width="60" height="62" rx="14" stroke-width="6"/>'
    '<rect x="20" y="44" width="12" height="28" rx="3" fill="#171717"/><rect x="96" y="44" width="12" height="28" rx="3" fill="#171717"/>' +
    boom(90, [GREEN] * 4, x0=6, x1=122, h=12) + "".join(drop(19 + k * 30, 106, 18, WATER, 3.5) for k in range(4)))
ICONS["menu/menu_regulator"] = svg(
    "Szabalyzo", '<path d="M6 70h116" stroke-width="6"/>'
    '<rect x="6" y="56" width="116" height="28" fill="#d9d9d9" stroke-width="5"/>'
    f'<path d="M30 46L64 70L30 94Z" fill="{BLUE}" stroke-width="5"/><path d="M98 46L64 70L98 94Z" fill="{BLUE}" stroke-width="5"/>'
    '<path d="M64 70V34" stroke-width="6"/><rect x="44" y="10" width="40" height="24" rx="4" fill="#5a5a5a" stroke-width="5"/>'
    f'<path d="M94 22a14 14 0 1 1 -2 -10" stroke="{GREEN}" stroke-width="5"/>')

# working set jelölő (a terminál programlistájában)
ICONS["main/main_logo"] = svg(
    "Permetezo", '<rect x="6" y="6" width="116" height="116" rx="16" fill="white"/>'
    f'<rect x="46" y="16" width="36" height="40" rx="6" fill="{GREEN}" stroke-width="5"/>' +
    boom(62, [GREEN] * 4, x0=12, x1=116, h=12) + "".join(drop(25 + k * 26, 82, 26) for k in range(4)))

# ---------------------------------------------------------------- v0.4: lapváltó, munkalámpa, csepp ±
def page_key(k: int, n: int = 3) -> str:
    dots = "".join(f'<circle cx="{64 + (i - (n - 1) / 2) * 26:.0f}" cy="100" r="9" '
                   f'fill="{GREEN if i == k - 1 else "white"}" stroke-width="5"/>' for i in range(n))
    return svg(f"Lap {k}/{n}", label(f"{k}/{n}", INK, h=40, y=8, w=7) + arrow(34, 94, 70, BLUE, w=7) + dots)


for _k in (1, 2, 3):
    ICONS[f"softkeys/softkey_page_{_k}"] = page_key(_k)


def lamp(on: bool) -> str:
    body = (f'<path d="M30 52a26 26 0 0 1 52 0v26H30Z" fill="{YELLOW if on else LIGHT}" stroke-width="6"/>'
            '<rect x="24" y="78" width="64" height="12" rx="3" fill="#5a5a5a" stroke-width="5"/>'
            '<path d="M56 90v20M40 112h32" stroke-width="7"/>')
    if on:
        body += "".join(f'<path d="M{92 + 4 * i} {40 + 16 * i}l{24} {-6 + 6 * i}" stroke="{INK}" stroke-width="6"/>'
                        for i in range(3))
    return body


ICONS["softkeys/softkey_light_on"] = svg("Munkalampa BE", lamp(True))
ICONS["softkeys/softkey_light_off"] = svg("Munkalampa KI", lamp(False))
ICONS["softkeys/softkey_drop_plus"] = svg("Nagyobb csepp (korabbi valtas)",
                                          drop(48, 14, 92, WATER, 6) + badge("+", GREEN, cx=98, cy=98, r=24))
ICONS["softkeys/softkey_drop_minus"] = svg("Kisebb csepp (kesobbi valtas)",
                                           drop(48, 34, 64, WATER, 6) + badge("-", BLUE, cx=98, cy=98, r=24))


# ---------------------------------------------------------------- v0.4: géprajzok a főlapra (felülnézet, a keret alul)
# A tartály belseje (a pool erre rajzolja a szintjelzőt): TANK_IN = x, y, w, h (viewBox egységben)
TANK_IN = (34, 32, 60, 74)


def tank_outline() -> str:
    x, y, w, h = TANK_IN
    return f'<rect x="{x - 4}" y="{y - 4}" width="{w + 8}" height="{h + 8}" rx="12" fill="white" stroke-width="6"/>'


def wheels(y: float, h: float = 30) -> str:
    return (f'<rect x="12" y="{y}" width="14" height="{h}" rx="3" fill="{INK}"/>'
            f'<rect x="102" y="{y}" width="14" height="{h}" rx="3" fill="{INK}"/>')


STUB = '<path d="M64 112V128" stroke-width="10"/>'
ICONS["machine/m_trailed"] = svg("Vontatott", '<path d="M64 26V6" stroke-width="7"/><circle cx="64" cy="6" r="5" '
                                 'fill="white" stroke-width="4"/>' + wheels(56) + tank_outline() + STUB)
ICONS["machine/m_mounted"] = svg("Fuggesztett", '<path d="M44 28L38 6M84 28L90 6M64 28V10" stroke-width="7"/>'
                                 '<path d="M30 6h68" stroke-width="5"/>' + tank_outline() + STUB)
_CAB_TOP = (f'<rect x="38" y="2" width="52" height="22" rx="5" fill="{LIGHT}" stroke-width="5"/>'
            '<path d="M46 8h36" stroke-width="5"/>')
ICONS["machine/m_sp_rear"] = svg("Onjaro, hatso keret", wheels(4, 22) + wheels(84) + tank_outline() + _CAB_TOP + STUB)
ICONS["machine/m_sp_front"] = svg("Onjaro, elso keret", wheels(14) + wheels(96, 22) + tank_outline() +
                                  f'<rect x="38" y="106" width="52" height="20" rx="5" fill="{LIGHT}" stroke-width="5"/>'
                                  '<path d="M46 120h36" stroke-width="5"/>')


def edge(side: str, on: bool) -> str:
    d = -1 if side == "l" else 1
    x0 = 64 - d * 30
    fan = f'<path d="M{x0} 20L{x0 + d * 90} 116H{x0 - d * 6}Z" fill="{WATER if on else "none"}" stroke-width="12"/>'
    return svg(f"Szelszoro {side} {'BE' if on else 'KI'}", fan + f'<circle cx="{x0}" cy="16" r="12" fill="{INK}"/>')


ICONS["softkeys/softkey_chart"] = svg(
    "Fuvokavaltas diagram", '<path d="M14 10V112H120" stroke-width="6"/>'
    f'<rect x="26" y="22" width="40" height="16" rx="3" fill="{BLUE}" stroke-width="4"/>'
    f'<rect x="50" y="50" width="44" height="16" rx="3" fill="{GREEN}" stroke-width="4"/>'
    f'<rect x="78" y="78" width="36" height="16" rx="3" fill="{BLUE}" stroke-width="4"/>'
    f'<path d="M72 14V104" stroke="{RED}" stroke-width="5"/>')

for _sd in "lr":
    ICONS[f"main/edge_{_sd}_on"] = edge(_sd, True)
    ICONS[f"main/edge_{_sd}_off"] = edge(_sd, False)



# ---------------------------------------------------------------- automata zsírzó (zsírzóprés; A = automata, K = kézi)
GREASE = "#d99a00"


def grease_gun(running: bool, mode: str) -> str:
    body = (f'<rect x="38" y="22" width="66" height="30" rx="6" fill="{GREEN if running else LIGHT}" stroke-width="6"/>'
            '<path d="M106 28v18" stroke-width="10"/>'                     # hátsó zárókupak
            '<path d="M38 37H20L10 56" stroke-width="7"/>'                  # cső a csőrrel
            '<rect x="46" y="52" width="16" height="48" rx="4" fill="#5a5a5a" stroke-width="5"/>'   # markolat
            '<path d="M72 52l16 40" stroke-width="8"/>')                    # kar
    if running:
        body += f'<circle cx="10" cy="70" r="10" fill="{GREASE}" stroke-width="4"/>'
    fill = GREEN if mode == "A" else (GREEN if running else RED)
    if mode == "A" and not running:
        fill = GREY
    return body + badge(mode, fill, cx=102, cy=102, r=22)


ICONS["softkeys/softkey_grease_auto_on"] = svg("Zsirzo automata, jar", grease_gun(True, "A"))
ICONS["softkeys/softkey_grease_auto_off"] = svg("Zsirzo automata, all", grease_gun(False, "A"))
ICONS["softkeys/softkey_grease_on"] = svg("Zsirzo kezi BE", grease_gun(True, "K"))
ICONS["softkeys/softkey_grease_off"] = svg("Zsirzo kezi KI", grease_gun(False, "K"))


if __name__ == "__main__":
    for name, text in ICONS.items():
        p = OUT / f"{name}.svg"
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(text + "\n", encoding="utf-8")
    print(f"{len(ICONS)} saját ikon → {OUT.relative_to(ROOT)}")
