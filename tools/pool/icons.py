#!/usr/bin/env python3
"""A VT ikonkészlet megrajzolása → assets/icons/*.png

Egyszerű, jól olvasható piktogramok a VT 16 színű palettájával (ESC-stílus).
A PNG-k a repóban vannak, így bármelyik lecserélhető saját rajzra (ugyanakkora méretben,
átlátszó háttérrel); a pool-generátor a PNG-ket olvassa be.

Futtatás:  python tools/pool/icons.py
"""
from __future__ import annotations

import math
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from vtdraw import (BLACK, BLUE, CYAN, GREEN, GREY, LIME, MAROON, NAVY, OLIVE, RED, SILVER, TEAL,  # noqa: E402
                    WHITE, YELLOW, Canvas)

ROOT = Path(__file__).resolve().parents[2]
OUT = ROOT / "assets" / "icons"

ICONS: dict[str, tuple[int, int, callable]] = {}


def icon(name, w, h=None):
    def deco(fn):
        ICONS[name] = (w, h or w, fn)
        return fn
    return deco


# ------------------------------------------------------------------ közös elemek
def power(c: Canvas, cx, cy, r, bg, fg):
    c.circle(cx, cy, r, fill=bg, outline=BLACK, width=1.5)
    c.arc(cx, cy, r * 0.55, -60, 240, fg, width=r * 0.17)
    c.line([(cx, cy - r * 0.68), (cx, cy - r * 0.05)], fg, r * 0.17)


def boom(c: Canvas, x0, x1, y, segs, colors, h=8):
    w = (x1 - x0) / segs
    for i in range(segs):
        c.rect(x0 + i * w + 1, y, x0 + (i + 1) * w - 1, y + h, fill=colors[i % len(colors)], outline=BLACK,
               width=1)


def gear(c: Canvas, cx, cy, r, color, hole=SILVER):
    teeth = 8
    pts = []
    for i in range(teeth * 4):
        a = 2 * math.pi * i / (teeth * 4)
        rr = r if (i % 4) in (0, 1) else r * 0.78
        pts.append((cx + rr * math.cos(a), cy + rr * math.sin(a)))
    c.poly(pts, fill=color, outline=BLACK, width=1)
    c.circle(cx, cy, r * 0.32, fill=hole, outline=BLACK, width=1)


def badge(c: Canvas, text, fill, fg=WHITE, size=None):
    c.rect(1, 6, c.w - 1, c.h - 6, fill=fill, outline=BLACK, width=1.5, radius=5)
    s = size or (c.h - 16) * 0.75
    c.text(text, c.w / 2, c.h / 2 - s / 2, s, fg, align="center", width=max(1.6, s / 6))


def tank_shape(c: Canvas, x0, y0, x1, y1, level, fill=BLUE):
    c.rect(x0, y0, x1, y1, fill=WHITE, outline=BLACK, width=2, radius=6)
    if level > 0:
        ly = y1 - (y1 - y0 - 4) * level - 2
        c.rect(x0 + 2, ly, x1 - 2, y1 - 2, fill=fill, radius=4)
    c.rect(x0, y0, x1, y1, outline=BLACK, width=2, radius=6)


def speedo(c: Canvas, cx, cy, r, needle_deg=-40):
    c.circle(cx, cy, r, fill=WHITE, outline=BLACK, width=2)
    for k in range(7):
        a = math.radians(210 - k * 40)
        c.line([(cx + r * 0.72 * math.cos(a), cy - r * 0.72 * math.sin(a)),
                (cx + r * 0.9 * math.cos(a), cy - r * 0.9 * math.sin(a))], BLACK, 1.5)
    a = math.radians(90 + needle_deg)
    c.line([(cx, cy), (cx + r * 0.75 * math.cos(a), cy - r * 0.75 * math.sin(a))], RED, 2.5)
    c.circle(cx, cy, r * 0.12, fill=BLACK)


def cross(c: Canvas, cx, cy, r, color=RED, width=3):
    c.line([(cx - r, cy - r), (cx + r, cy + r)], color, width)
    c.line([(cx + r, cy - r), (cx - r, cy + r)], color, width)


def check(c: Canvas, cx, cy, r, color=GREEN, width=4):
    c.line([(cx - r, cy), (cx - r * 0.3, cy + r * 0.7), (cx + r, cy - r * 0.7)], color, width)


def arrow_left(c: Canvas, cx, cy, r, color=NAVY):
    c.poly([(cx - r, cy), (cx - r * 0.1, cy - r * 0.8), (cx - r * 0.1, cy - r * 0.3), (cx + r, cy - r * 0.3),
            (cx + r, cy + r * 0.3), (cx - r * 0.1, cy + r * 0.3), (cx - r * 0.1, cy + r * 0.8)], fill=color,
           outline=BLACK, width=1)


def tractor_side(c: Canvas, x, y, s, color=GREEN):
    # egyszerű traktor oldalnézet (s = magasság)
    c.rect(x + s * 0.15, y + s * 0.25, x + s * 0.75, y + s * 0.62, fill=color, outline=BLACK, width=1)
    c.rect(x + s * 0.45, y, x + s * 0.75, y + s * 0.3, fill=CYAN, outline=BLACK, width=1)
    c.circle(x + s * 0.62, y + s * 0.68, s * 0.3, fill=BLACK)
    c.circle(x + s * 0.62, y + s * 0.68, s * 0.12, fill=GREY)
    c.circle(x + s * 0.2, y + s * 0.78, s * 0.2, fill=BLACK)
    c.circle(x + s * 0.2, y + s * 0.78, s * 0.08, fill=GREY)


# ================================================================== softkey ikonok (64×64)
@icon("sk_master_on", 64)
def _(c):
    power(c, 32, 32, 26, GREEN, WHITE)


@icon("sk_master_off", 64)
def _(c):
    power(c, 32, 32, 26, RED, WHITE)


@icon("sk_auto", 64)
def _(c):
    c.rect(3, 14, 61, 50, fill=GREEN, outline=BLACK, width=1.5, radius=6)
    c.text("AUTO", 32, 25, 13, WHITE, align="center", width=2.4)


@icon("sk_manual", 64)
def _(c):
    c.rect(3, 14, 61, 50, fill=OLIVE, outline=BLACK, width=1.5, radius=6)
    c.text("KÉZI", 32, 26, 13, WHITE, align="center", width=2.4)


@icon("sk_plus", 64)
def _(c):
    c.drop(22, 8, 44, fill=BLUE)
    c.circle(45, 42, 15, fill=WHITE, outline=BLACK, width=1.5)
    c.line([(45, 33), (45, 51)], GREEN, 4.5)
    c.line([(36, 42), (54, 42)], GREEN, 4.5)


@icon("sk_minus", 64)
def _(c):
    c.drop(22, 8, 44, fill=BLUE)
    c.circle(45, 42, 15, fill=WHITE, outline=BLACK, width=1.5)
    c.line([(36, 42), (54, 42)], RED, 4.5)


@icon("sk_sections", 64)
def _(c):
    c.rect(24, 8, 40, 34, fill=GREEN, outline=BLACK, width=1.5, radius=3)
    boom(c, 2, 62, 38, 4, [BLUE, BLUE, SILVER, BLUE], h=9)
    for x in (9, 24, 54):
        c.drop(x, 50, 12, fill=BLUE, width=1)


@icon("sk_preset", 64)
def _(c):
    c.rect(3, 8, 61, 56, fill=WHITE, outline=BLACK, width=1.5, radius=6)
    c.text("123", 32, 14, 14, NAVY, align="center", width=2.4)
    c.line([(10, 40), (54, 40)], GREY, 2)
    c.text("L/HA", 32, 44, 9, BLACK, align="center", width=1.6)


@icon("sk_info", 64)
def _(c):
    c.circle(32, 32, 26, fill=NAVY, outline=BLACK, width=1.5)
    c.circle(32, 18, 4, fill=WHITE)
    c.rect(28, 26, 36, 48, fill=WHITE)


@icon("sk_menu", 64)
def _(c):
    gear(c, 32, 32, 26, GREY)


@icon("sk_back", 64)
def _(c):
    arrow_left(c, 32, 32, 26)


@icon("sk_equal", 64)
def _(c):
    boom(c, 4, 60, 22, 3, [BLUE], h=12)
    c.line([(6, 46), (58, 46)], BLACK, 2)
    for x in (6, 24.6, 39.3, 58):
        c.line([(x, 40), (x, 52)], BLACK, 2)


@icon("sk_tank_full", 64)
def _(c):
    tank_shape(c, 10, 6, 54, 58, 1.0)
    c.line([(32, 16), (32, 44)], WHITE, 4)
    c.line([(18, 30), (46, 30)], WHITE, 4)


@icon("sk_tank_empty", 64)
def _(c):
    tank_shape(c, 10, 6, 54, 58, 0.0)
    c.text("0", 32, 22, 20, RED, align="center", width=3)


@icon("sk_start", 64)
def _(c):
    c.circle(32, 32, 26, fill=GREEN, outline=BLACK, width=1.5)
    c.poly([(24, 18), (24, 46), (48, 32)], fill=WHITE)


@icon("sk_stop", 64)
def _(c):
    c.circle(32, 32, 26, fill=RED, outline=BLACK, width=1.5)
    c.rect(21, 21, 43, 43, fill=WHITE)


@icon("sk_save", 64)
def _(c):
    c.rect(8, 8, 56, 56, fill=NAVY, outline=BLACK, width=1.5, radius=4)
    c.rect(18, 8, 46, 26, fill=SILVER, outline=BLACK, width=1)
    c.rect(16, 34, 48, 56, fill=WHITE, outline=BLACK, width=1)
    check(c, 32, 45, 9, GREEN, 3.5)


@icon("sk_cancel", 64)
def _(c):
    c.circle(32, 32, 26, fill=WHITE, outline=BLACK, width=1.5)
    cross(c, 32, 32, 13, RED, 6)


@icon("sk_ack", 64)
def _(c):
    c.circle(32, 32, 26, fill=WHITE, outline=BLACK, width=1.5)
    check(c, 32, 33, 15, GREEN, 6)


@icon("sk_sec_all", 64)
def _(c):
    boom(c, 2, 62, 24, 4, [BLUE], h=12)
    for i in range(4):
        c.drop(9.5 + i * 15, 40, 18, fill=BLUE, width=1)


@icon("sk_sec_auto", 64)
def _(c):
    boom(c, 2, 62, 36, 4, [BLUE, SILVER, BLUE, BLUE], h=10)
    c.rect(8, 4, 56, 30, fill=GREEN, outline=BLACK, width=1.5, radius=5)
    c.text("AUTO", 32, 11, 12, WHITE, align="center", width=2.2)
    c.text("TC", 32, 50, 10, BLACK, align="center", width=2)


@icon("sk_reset", 64)
def _(c):
    c.rect(4, 8, 60, 56, fill=WHITE, outline=BLACK, width=1.5, radius=6)
    c.text("NAPI", 32, 14, 12, NAVY, align="center", width=2.2)
    c.text("0", 32, 32, 18, RED, align="center", width=3)


for n in range(1, 13):
    def _mk(nn):
        def fn(c):
            c.rect(4, 4, 60, 40, fill=WHITE, outline=BLACK, width=1.5, radius=5)
            c.text(str(nn), 32, 10, 24, NAVY, align="center", width=3.6)
            boom(c, 6, 58, 46, 1, [BLUE], h=8)
            c.drop(32, 54, 10, fill=BLUE, width=1)
        return fn
    ICONS[f"sk_sec_{n}"] = (64, 64, _mk(n))


# ================================================================== főképernyő ikonok (48×48)
@icon("ic_rate", 48)
def _(c):
    c.poly([(2, 44), (12, 30), (46, 30), (46, 44)], fill=GREEN, outline=BLACK, width=1)
    for x in (10, 20, 30, 40):
        c.line([(x, 41), (x + 4, 33)], LIME, 1.5)
    c.drop(26, 2, 28, fill=BLUE)


@icon("ic_speed", 48)
def _(c):
    speedo(c, 24, 26, 21, -30)


@icon("ic_flow", 48)
def _(c):
    c.rect(2, 16, 46, 32, fill=SILVER, outline=BLACK, width=1.5)
    c.circle(24, 24, 11, fill=WHITE, outline=BLACK, width=1.5)
    c.line([(16, 24), (32, 24)], BLUE, 3)
    c.poly([(28, 18), (36, 24), (28, 30)], fill=BLUE)
    c.drop(24, 36, 11, fill=BLUE, width=1)


@icon("ic_width", 48)
def _(c):
    c.line([(4, 24), (44, 24)], BLACK, 2)
    c.poly([(2, 24), (10, 18), (10, 30)], fill=BLACK)
    c.poly([(46, 24), (38, 18), (38, 30)], fill=BLACK)
    c.line([(2, 10), (2, 38)], BLACK, 2)
    c.line([(46, 10), (46, 38)], BLACK, 2)


@icon("ic_tank", 48)
def _(c):
    tank_shape(c, 8, 4, 40, 44, 0.6)


@icon("ic_pwm", 48)
def _(c):
    pts = [(2, 34), (8, 34), (8, 14), (18, 14), (18, 34), (24, 34), (24, 14), (34, 14), (34, 34), (40, 34),
           (40, 14), (46, 14)]
    c.line(pts, NAVY, 2.5, round_caps=False)


# ================================================================== állapotjelzők (40×40)
@icon("b_auto", 40)
def _(c):
    badge(c, "A", GREEN)


@icon("b_manual", 40)
def _(c):
    badge(c, "K", OLIVE)


@icon("b_tc", 40)
def _(c):
    badge(c, "TC", TEAL, size=16)


for _n in (1, 2, 3):
    ICONS[f"b_p{_n}"] = (40, 40, (lambda nn: (lambda c: badge(c, f"E{nn}", NAVY, size=14)))(_n))


@icon("b_hold", 40)
def _(c):
    badge(c, "A", GREY)
    cross(c, 30, 30, 6, RED, 2.5)


@icon("b_valve_open", 40)
def _(c):
    c.rect(2, 14, 38, 26, fill=SILVER, outline=BLACK, width=1)
    c.circle(20, 20, 10, fill=GREEN, outline=BLACK, width=1.5)
    c.line([(20, 11), (20, 29)], WHITE, 3)
    c.drop(20, 30, 10, fill=BLUE, width=1)


@icon("b_valve_closed", 40)
def _(c):
    c.rect(2, 14, 38, 26, fill=SILVER, outline=BLACK, width=1)
    c.circle(20, 20, 10, fill=RED, outline=BLACK, width=1.5)
    c.line([(11, 20), (29, 20)], WHITE, 3)


@icon("b_sec_auto", 40)
def _(c):
    boom(c, 2, 38, 26, 3, [BLUE, SILVER, BLUE], h=7)
    c.rect(6, 4, 34, 22, fill=GREEN, outline=BLACK, width=1, radius=4)
    c.text("SC", 20, 8, 10, WHITE, align="center", width=2)


@icon("b_sec_manual", 40)
def _(c):
    boom(c, 2, 38, 26, 3, [BLUE, SILVER, BLUE], h=7)
    c.rect(6, 4, 34, 22, fill=GREY, outline=BLACK, width=1, radius=4)
    c.text("SC", 20, 8, 10, WHITE, align="center", width=2)


@icon("b_alarm", 40)
def _(c):
    c.poly([(20, 2), (38, 36), (2, 36)], fill=RED, outline=BLACK, width=1.5)
    c.rect(18, 13, 22, 26, fill=WHITE)
    c.rect(18, 29, 22, 33, fill=WHITE)


@icon("b_warning", 40)
def _(c):
    c.poly([(20, 2), (38, 36), (2, 36)], fill=YELLOW, outline=BLACK, width=1.5)
    c.rect(18, 13, 22, 26, fill=BLACK)
    c.rect(18, 29, 22, 33, fill=BLACK)


@icon("b_ok", 40)
def _(c):
    c.circle(20, 20, 16, fill=GREEN, outline=BLACK, width=1.5)
    check(c, 20, 21, 9, WHITE, 3.5)


@icon("b_sim", 40)
def _(c):
    badge(c, "SIM", MAROON, size=12)


@icon("b_src_wheel", 40)
def _(c):
    c.circle(20, 20, 17, fill=BLACK)
    c.circle(20, 20, 9, fill=GREY, outline=BLACK, width=1)
    for k in range(8):
        a = 2 * math.pi * k / 8
        c.line([(20 + 11 * math.cos(a), 20 + 11 * math.sin(a)), (20 + 16 * math.cos(a), 20 + 16 * math.sin(a))],
               GREY, 2)


@icon("b_src_gps", 40)
def _(c):
    c.rect(14, 14, 26, 26, fill=NAVY, outline=BLACK, width=1)
    c.rect(2, 16, 13, 24, fill=BLUE, outline=BLACK, width=1)
    c.rect(27, 16, 38, 24, fill=BLUE, outline=BLACK, width=1)
    c.arc(20, 30, 10, 200, 340, BLACK, 1.5)
    c.arc(20, 30, 15, 210, 330, BLACK, 1.5)
    c.text("GPS", 20, 31, 7, BLACK, align="center", width=1.3)


@icon("b_src_tractor", 40)
def _(c):
    tractor_side(c, 3, 4, 32)


@icon("b_src_sim", 40)
def _(c):
    speedo(c, 20, 21, 16, 20)
    c.text("S", 20, 26, 8, MAROON, align="center", width=1.6)


@icon("b_src_none", 40)
def _(c):
    speedo(c, 20, 21, 16, -80)
    cross(c, 20, 20, 12, RED, 3)


# ================================================================== gép rajza a főképernyőn
@icon("m_sprayer", 112, 132)
def _(c):
    # felülnézet: vonórúd + tartály (a tartály belseje átlátszó, mögötte a szintjelző oszlop)
    c.line([(56, 2), (56, 20)], BLACK, 4)
    c.rect(18, 18, 94, 116, outline=BLACK, width=3, radius=14)
    c.rect(4, 70, 18, 110, fill=BLACK, radius=3)
    c.rect(94, 70, 108, 110, fill=BLACK, radius=3)
    c.rect(52, 116, 60, 132, fill=BLACK)


@icon("m_drop", 20, 24)
def _(c):
    c.drop(10, 1, 22, fill=BLUE, width=1.2)


# ================================================================== menü gombok (48×48)
@icon("mn_rate", 48)
def _(c):
    ICONS["ic_rate"][2](c)


@icon("mn_machine", 48)
def _(c):
    c.rect(18, 4, 30, 22, fill=GREEN, outline=BLACK, width=1, radius=2)
    boom(c, 2, 46, 26, 3, [BLUE], h=7)
    c.line([(2, 40), (46, 40)], BLACK, 1.5)


@icon("mn_widths", 48)
def _(c):
    boom(c, 2, 46, 12, 3, [BLUE, CYAN, BLUE], h=9)
    c.line([(2, 32), (46, 32)], BLACK, 1.5)
    for x in (2, 16.7, 31.3, 46):
        c.line([(x, 26), (x, 38)], BLACK, 1.5)


@icon("mn_regulator", 48)
def _(c):
    c.rect(2, 20, 46, 32, fill=SILVER, outline=BLACK, width=1.5)
    c.poly([(10, 14), (24, 26), (10, 38)], fill=NAVY, outline=BLACK, width=1)
    c.poly([(38, 14), (24, 26), (38, 38)], fill=NAVY, outline=BLACK, width=1)
    c.rect(20, 2, 28, 18, fill=GREY, outline=BLACK, width=1)
    c.rect(14, 2, 34, 8, fill=RED, outline=BLACK, width=1)


@icon("mn_speed", 48)
def _(c):
    speedo(c, 24, 24, 21, 30)


@icon("mn_flow", 48)
def _(c):
    ICONS["ic_flow"][2](c)


@icon("mn_tank", 48)
def _(c):
    tank_shape(c, 8, 4, 40, 44, 0.5)


@icon("mn_geometry", 48)
def _(c):
    tractor_side(c, 1, 10, 26)
    c.line([(26, 30), (34, 30)], BLACK, 2)
    c.rect(32, 18, 46, 34, fill=SILVER, outline=BLACK, width=1)
    c.line([(44, 36), (44, 46)], BLUE, 2)
    c.line([(2, 46), (46, 46)], BLACK, 1)


@icon("mn_diag", 48)
def _(c):
    c.line([(10, 38), (32, 16)], GREY, 6)
    c.circle(34, 14, 9, fill=GREY, outline=BLACK, width=1)
    c.rect(32, 4, 38, 12, fill=WHITE)
    c.circle(10, 38, 6, fill=GREY, outline=BLACK, width=1)
    c.text("SIM", 24, 36, 8, MAROON, align="center", width=1.6)


@icon("mn_counters", 48)
def _(c):
    c.rect(4, 6, 44, 42, fill=WHITE, outline=BLACK, width=1.5, radius=4)
    c.text("HA", 24, 12, 10, NAVY, align="center", width=2)
    c.text("123", 24, 27, 9, BLACK, align="center", width=1.8)


# ================================================================== riasztás (96×96)
@icon("al_alarm", 96)
def _(c):
    c.poly([(48, 4), (92, 88), (4, 88)], fill=RED, outline=BLACK, width=2.5)
    c.rect(43, 30, 53, 64, fill=WHITE)
    c.rect(43, 70, 53, 80, fill=WHITE)


@icon("logo", 64)
def _(c):
    # working set ikon a terminál programlistájába
    c.rect(2, 2, 62, 62, fill=WHITE, outline=BLACK, width=1.5, radius=8)
    c.rect(24, 8, 40, 30, fill=GREEN, outline=BLACK, width=1.2, radius=3)
    boom(c, 6, 58, 34, 4, [BLUE], h=7)
    for i in range(4):
        c.drop(12.5 + i * 13, 44, 14, fill=BLUE, width=1)


# ================================================================== szakaszok sorban (bal / jobb) és kiegészítők
def _seq_icon(c, side, close):
    """Szórókeret 4 szakasszal; a bal/jobb szélső szakasz zárva/nyitva, nyíl a lépés irányába."""
    cols = [BLUE, BLUE, BLUE, BLUE]
    edge = 0 if side == "l" else 3
    cols[edge] = GREY if close else BLUE
    boom(c, 2, 62, 40, 4, cols, h=10)
    if close:
        ex = 9.5 if side == "l" else 54.5
        cross(c, ex, 45, 5, RED, 2.5)
    else:
        for i in range(4):
            c.drop(9.5 + i * 15, 52, 10, fill=BLUE, width=1)
    # nyíl: zárás befelé, nyitás kifelé
    inward = (side == "l") == close
    if inward:
        c.poly([(46, 18), (30, 6), (30, 13), (14, 13), (14, 23), (30, 23), (30, 30)], fill=RED if close else GREEN,
               outline=BLACK, width=1)
    else:
        c.poly([(18, 18), (34, 6), (34, 13), (50, 13), (50, 23), (34, 23), (34, 30)], fill=RED if close else GREEN,
               outline=BLACK, width=1)
    c.text("B" if side == "l" else "J", 6 if side == "l" else 58, 2, 10, BLACK, align="center", width=2)


for _side in ("l", "r"):
    for _close in (True, False):
        ICONS[f"sk_{_side}_{'close' if _close else 'open'}"] = (
            64, 64, (lambda sd, cl: (lambda c: _seq_icon(c, sd, cl)))(_side, _close))


def _edge_icon(c, side, on):
    # szélszóró fúvóka: a keret vége + kifelé szóró legyező
    x = 44 if side == "l" else 20
    c.rect(4 if side == "r" else 40, 14, 24 if side == "r" else 60, 22, fill=BLUE, outline=BLACK, width=1)
    if on:
        tip = (x - 26, 58) if side == "l" else (x + 26, 58)
        c.poly([(x, 24), (tip[0], tip[1]), (x + (6 if side == "l" else -6), 58)], fill=CYAN, outline=NAVY, width=1)
    else:
        cross(c, 32, 42, 9, RED, 3)
    c.circle(x, 24, 4, fill=NAVY)
    c.text("B" if side == "l" else "J", 10 if side == "l" else 54, 2, 10, BLACK, align="center", width=2)


for _side in ("l", "r"):
    for _on in (True, False):
        ICONS[f"sk_edge_{_side}_{'on' if _on else 'off'}"] = (
            64, 64, (lambda sd, o: (lambda c: _edge_icon(c, sd, o)))(_side, _on))


@icon("sk_funcs", 64)
def _(c):
    for i, col in enumerate((BLUE, GREEN, OLIVE)):
        y = 8 + i * 18
        c.rect(6, y, 22, y + 14, fill=col, outline=BLACK, width=1, radius=3)
        c.rect(26, y + 4, 58, y + 10, fill=BLACK)


@icon("sk_zero", 64)
def _(c):
    c.circle(32, 32, 26, fill=WHITE, outline=BLACK, width=2)
    c.text("0", 32, 14, 22, NAVY, align="center", width=3.4)
    c.text("bar", 32, 40, 10, BLACK, align="center", width=1.8)


@icon("sk_diag", 64)
def _(c):
    c.rect(4, 8, 60, 50, fill=WHITE, outline=BLACK, width=1.5, radius=4)
    pts = [(8, 36), (16, 36), (20, 18), (26, 44), (32, 24), (36, 36), (56, 36)]
    c.line(pts, GREEN, 2.5)
    c.text("I/O", 32, 52, 9, BLACK, align="center", width=1.8)


def _pressure_gauge(c, s):
    r = s * 0.44
    cx, cy = s / 2, s / 2 + 2
    c.circle(cx, cy, r, fill=WHITE, outline=BLACK, width=2)
    for k in range(5):
        a = math.radians(210 - k * 60)
        c.line([(cx + r * 0.7 * math.cos(a), cy - r * 0.7 * math.sin(a)),
                (cx + r * 0.9 * math.cos(a), cy - r * 0.9 * math.sin(a))], BLACK, 1.5)
    a = math.radians(60)
    c.line([(cx, cy), (cx + r * 0.75 * math.cos(a), cy - r * 0.75 * math.sin(a))], RED, 2.5)
    c.circle(cx, cy, r * 0.12, fill=BLACK)
    c.text("bar", cx, cy + r * 0.25, s * 0.16, NAVY, align="center", width=1.4)


@icon("ic_pressure", 48)
def _(c):
    _pressure_gauge(c, 46)


@icon("mn_pressure", 48)
def _(c):
    _pressure_gauge(c, 46)


@icon("mn_offsets", 48)
def _(c):
    # felülnézet: keret szakaszai eltérő előre/hátra helyzetben
    c.rect(4, 26, 16, 32, fill=BLUE, outline=BLACK, width=1)
    c.rect(18, 14, 30, 20, fill=CYAN, outline=BLACK, width=1)
    c.rect(32, 26, 44, 32, fill=BLUE, outline=BLACK, width=1)
    c.line([(2, 38), (46, 38)], BLACK, 1)
    c.line([(24, 22), (24, 34)], RED, 2)
    c.poly([(24, 8), (20, 14), (28, 14)], fill=RED)


@icon("mn_outputs", 48)
def _(c):
    c.rect(4, 8, 44, 40, fill=SILVER, outline=BLACK, width=1.5, radius=3)
    for i in range(4):
        x = 8 + i * 9
        c.rect(x, 14, x + 6, 26, fill=GREEN if i % 2 == 0 else GREY, outline=BLACK, width=1)
    c.line([(10, 32), (38, 32)], BLACK, 1.5)
    c.circle(10, 32, 3, fill=BLACK)
    c.circle(38, 32, 3, fill=BLACK)


@icon("mn_aog", 48)
def _(c):
    c.rect(4, 6, 44, 34, fill=WHITE, outline=BLACK, width=1.5, radius=3)
    c.poly([(10, 30), (20, 12), (30, 30)], fill=GREEN, outline=BLACK, width=1)
    c.line([(20, 30), (36, 14)], RED, 2)
    c.rect(16, 36, 32, 42, fill=GREY, outline=BLACK, width=1)
    c.text("UDP", 24, 42, 6, BLACK, align="center", width=1.2)


@icon("m_edge_l", 24, 24)
def _(c):
    c.poly([(22, 2), (0, 22), (8, 22)], fill=CYAN, outline=NAVY, width=1)


@icon("m_edge_r", 24, 24)
def _(c):
    c.poly([(2, 2), (24, 22), (16, 22)], fill=CYAN, outline=NAVY, width=1)


@icon("b_press_sensor", 40)
def _(c):
    badge(c, "P", TEAL)


@icon("b_press_theory", 40)
def _(c):
    badge(c, "P~", GREY, size=14)


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    for name, (w, h, fn) in ICONS.items():
        c = Canvas(w, h)
        fn(c)
        c.to_png(OUT / f"{name}.png")
    print(f"{len(ICONS)} ikon → {OUT.relative_to(ROOT)}")


if __name__ == "__main__":
    main()
