#!/usr/bin/env python3
"""Előnézeti képek a generált object poolból (docs/vt_preview/*.png).

Nem pixelpontos VT-emuláció (a betűk a terminálon a VT saját fix szélességű fontjai lesznek),
de az elrendezést, méreteket, ikonokat és színeket hűen mutatja – ezzel ellenőrizhető, hogy
minden elfér-e, nem lóg-e ki semmi a maszkból.
"""
from __future__ import annotations

from pathlib import Path

import numpy as np
from PIL import Image, ImageDraw, ImageFont

import generate_pool as G
from vtdraw import BLUE, GREY, PALETTE, RED, TRANSPARENT

FONT_FILE = None
for cand in ("/usr/share/fonts/truetype/dejavu/DejaVuSansMono-Bold.ttf",
             "/usr/share/fonts/truetype/dejavu/DejaVuSansMono.ttf",
             "C:/Windows/Fonts/consola.ttf"):
    if Path(cand).exists():
        FONT_FILE = cand
        break
_font_cache = {}


def vt_font(size_code):
    w, h = G.FONT_PX[size_code]
    if (w, h) in _font_cache:
        return _font_cache[(w, h)]
    if FONT_FILE:
        # a DejaVu Mono betűszélessége ~0,6 em: a cellaszélességhez igazítjuk
        px = max(6, int(min(h * 0.95, w / 0.6)))
        f = ImageFont.truetype(FONT_FILE, px)
    else:
        f = ImageFont.load_default()
    _font_cache[(w, h)] = f
    return f


def colour(i):
    return G.PALETTE256[i]


class Renderer:
    def __init__(self, pool, overrides=None):
        self.p = pool
        self.ov = overrides or {}

    def val(self, ident, default):
        return self.ov.get(ident, default)

    def text(self, d, x, y, w, h, s, font_id, align):
        meta = self.p.objs[font_id].meta
        f = vt_font(meta["size"])
        fw, fh = G.FONT_PX[meta["size"]]
        tw = d.textlength(s, font=f)
        tx = x if align == 0 else (x + (w - tw) / 2 if align == 1 else x + w - tw)
        d.text((tx, y + (fh - f.size) / 2), s, fill=colour(meta["colour"]), font=f)

    def draw(self, img, d, ident, x, y):
        if ident == G.NULL:
            return
        o = self.p.objs[ident]
        m = o.meta
        t = o.type
        if t == G.T_RECT:
            w, h = self.ov.get(("size", ident), (m["w"], m["h"]))
            fill = self.ov.get(("fill", m["fill"]), self.p.objs[m["fill"]].meta["colour"])
            if self.p.objs[m["fill"]].meta.get("ftype", 2) != 0:
                d.rectangle([x, y, x + w - 1, y + h - 1], fill=colour(fill))
            lc = colour(self.p.objs[m["line"]].meta["colour"])
            lw = self.p.objs[m["line"]].meta["width"]
            s = m["suppress"]
            if not s & 1: d.line([x, y, x + w - 1, y], fill=lc, width=lw)
            if not s & 2: d.line([x + w - 1, y, x + w - 1, y + h - 1], fill=lc, width=lw)
            if not s & 4: d.line([x, y + h - 1, x + w - 1, y + h - 1], fill=lc, width=lw)
            if not s & 8: d.line([x, y, x, y + h - 1], fill=lc, width=lw)
        elif t == G.T_OUTSTR:
            if not m["transparent"]:
                d.rectangle([x, y, x + m["w"] - 1, y + m["h"] - 1], fill=colour(m["bg"]))
            self.text(d, x, y, m["w"], m["h"], self.ov.get(("text", ident), m["text"]), m["font"], m["align"] & 3)
        elif t == G.T_OUTNUM:
            v = (self.val(ident, m["value"]) + m["offset"]) * m["scale"]
            self.text(d, x, y, m["w"], m["h"], f"{v:.{m['decimals']}f}", m["font"], m["align"] & 3)
        elif t == G.T_INNUM:
            d.rectangle([x, y, x + m["w"] - 1, y + m["h"] - 1], fill=colour(1), outline=colour(8))
            v = (self.val(ident, m["value"]) + m["offset"]) * m["scale"]
            self.text(d, x + 4, y + 2, m["w"] - 8, m["h"], f"{v:.{m['decimals']}f}", m["font"], 2)
        elif t == G.T_INLIST:
            d.rectangle([x, y, x + m["w"] - 1, y + m["h"] - 1], fill=colour(1), outline=colour(8))
            item = m["items"][self.val(ident, m["value"])]
            self.draw(img, d, item, x + 4, y + 3)
            d.polygon([(x + m["w"] - 14, y + 8), (x + m["w"] - 4, y + 8), (x + m["w"] - 9, y + 14)], fill=colour(0))
        elif t == G.T_PIC:
            idx = m["idx"]
            h, w = idx.shape
            rgba = np.zeros((h, w, 4), dtype=np.uint8)
            if m.get("pal256"):
                rgba[..., :3] = np.array(G.PALETTE256, dtype=np.uint8)[idx]
                rgba[..., 3] = 255
            else:
                rgba[..., :3] = np.array(PALETTE, dtype=np.uint8)[idx]
                rgba[..., 3] = np.where(idx == TRANSPARENT, 0, 255)
            im = Image.fromarray(rgba, "RGBA")
            img.paste(im, (int(x), int(y)), im)
        elif t == G.T_OBJPTR:
            self.draw(img, d, self.val(ident, m["value"]), x, y)
        elif t == G.T_CONTAINER:
            if self.ov.get(("hidden", ident), m["hidden"]):
                return
            for c, cx, cy in m["kids"]:
                cx, cy = self.ov.get(("pos", ident, c), (cx, cy))
                self.draw(img, d, c, x + cx, y + cy)
        elif t == G.T_BAR:
            w, h = m["w"], m["h"]
            v = self.val(ident, m["value"]) / max(1, m["vmax"])
            d.rectangle([x, y, x + w - 1, y + h - 1], outline=colour(0))
            if m["horizontal"]:
                d.rectangle([x + 1, y + 1, x + 1 + (w - 3) * v, y + h - 2], fill=colour(m["colour"]))
            else:
                d.rectangle([x + 1, y + h - 2 - (h - 3) * v, x + w - 2, y + h - 2], fill=colour(m["colour"]))
        elif t == G.T_BUTTON:
            d.rectangle([x, y, x + m["w"] - 1, y + m["h"] - 1], fill=colour(m["bg"]), outline=colour(0), width=2)
            for c, cx, cy in m["kids"]:
                self.draw(img, d, c, x + cx, y + cy)

    def render_mask(self, mask_id, path, softkey_override=None):
        o = self.p.objs[mask_id]
        keys_w = 2 * G.SOFTKEY + 12
        img = Image.new("RGB", (G.MASK + keys_w, G.MASK), colour(8))
        d = ImageDraw.Draw(img)
        d.rectangle([0, 0, G.MASK - 1, G.MASK - 1], fill=colour(o.meta["bg"]))
        for c, cx, cy in o.meta["kids"]:
            cx, cy = self.ov.get(("pos", mask_id, c), (cx, cy))
            self.draw(img, d, c, cx, cy)
        sk = softkey_override or o.meta["sk"]
        if sk != G.NULL:
            # 10 gombos terminál (2 × 5): az első 5 a jobb, a következő 5 a bal oszlop
            for i, k in enumerate(self.p.objs[sk].meta["keys"][:10]):
                kx = G.MASK + 6 + (1 - i // 5) * (G.SOFTKEY + 2)
                ky = (i % 5) * G.SOFTKEY
                d.rectangle([kx, ky + 1, kx + G.SOFTKEY - 2, ky + G.SOFTKEY - 2], fill=colour(7), outline=colour(0))
                for c, cx, cy in self.p.objs[k].meta["kids"]:
                    self.draw(img, d, c, kx + cx, ky + cy)
        img.save(path)


def boom_layout(widths, total):
    """Ugyanaz a számítás, mint a firmware-ben (src/app/vt_ui.cpp): x pozíció és szélesség pixelben."""
    out = []
    x = 0.0
    for w in widths:
        px0 = round(G.BOOM_X0 + x / total * G.BOOM_W)
        x += w
        px1 = round(G.BOOM_X0 + x / total * G.BOOM_W)
        out.append((px0 + 1, max(4, px1 - px0 - 2)))
    return out


def render_all(pool, outdir: Path):
    outdir.mkdir(parents=True, exist_ok=True)
    n = pool.names
    widths = [0.8, 0.8, 0.8, 0.8, 0.8]
    ov = {
        n["OUT_ACT_RATE"]: 198, n["OUT_TGT_RATE"]: 200, n["OUT_OFFSET"]: 100, n["OUT_BASE_RATE"]: 200,
        n["OUT_TGT_LPM"]: 107, n["OUT_SPEED"]: 82, n["OUT_FLOW"]: 106, n["OP_SPDSRC"]: n["PIC_B_SRC_GPS"],
        n["OP_VALVE"]: n["PIC_B_VALVE_OPEN"], n["OP_SECAUTO"]: n["PIC_B_SEC_AUTO"], n["OP_ALARM"]: n["PIC_B_OK"],
        n["OP_K_MASTER"]: n["KPIC_SK_MASTER_ON"], n["BAR_TANK"]: 72, n["OP_MACHINE"]: G.MACH_PIC[3],
        n["OP_EDGE_L"]: n["PIC_EDGE_L_ON"], n["OP_EDGE_R"]: n["PIC_EDGE_R_OFF"], n["OP_K_LIGHT"]: n["KPIC_SK_LIGHT_ON"], n["OP_K_GREASE"]: n["KPIC_SK_GREASE_AUTO_ON"],
        n["OUT_TANK"]: 720, n["OUT_TANK_PCT"]: 72, n["OUT_REMAIN_HA"]: 360, n["OUT_REMAIN_KM"]: 900,
        n["OP_MSG"]: n["STR_MSG_SPRAYING"], n["OUT_PWM"]: 42, n["OUT_ERR"]: 999, n["OP_WORK"]: n["PIC_WORK_OFF"],
        n["OUT_PRESSURE"]: 37, n["OP_PSRC"]: n["STR_P_THEORY"], n["OUT_ACTW2"]: 320,
        n["OUT_PRESS2"]: 372, n["OUT_PTHEORY2"]: 368, n["OUT_PVOLT"]: 198,
        n["OP_D_EN"]: n["STR_YES"], n["OP_D_IO"]: n["STR_IO_OK"], n["OUT_D_IN1"]: 425, n["OUT_D_IN2"]: 0,
        n["OUT_D_FLOWHZ"]: 1067, n["OUT_D_FLOWTOT"]: 123456, n["OUT_D_WHEELHZ"]: 0, n["OUT_D_WHEELTOT"]: 0,
        n["OUT_D_AIN0"]: 198, n["OUT_D_AIN1"]: 0, n["OUT_D_AIN2"]: 0, n["OUT_D_AIN3"]: 0,
        n["OUT_D_PMEAS"]: 37, n["OUT_D_PTHEORY"]: 37, n["OUT_D_ISEC"]: 4, n["OUT_D_IDRV"]: 12,
        n["OP_D_AOG"]: n["STR_NO"], n["OUT_D_AOGSEC"]: 0,
        ("fill", G.FL_OUT[0]): BLUE, ("fill", G.FL_OUT[1]): BLUE, ("fill", G.FL_OUT[2]): GREY,
        ("fill", G.FL_OUT[3]): BLUE, ("fill", G.FL_OUT[7]): RED,
        n["OUT_DAY_AREA"]: 1234, n["OUT_TOT_AREA"]: 45678, n["OUT_DAY_VOL"]: 2470, n["OUT_TOT_VOL"]: 91350,
        n["OUT_DAY_DIST"]: 3856, n["OUT_TOT_DIST"]: 142730, n["OUT_DAY_TIME"]: 31, n["OUT_TOT_TIME"]: 1102,
        n["OUT_TANK3"]: 720, n["OUT_REMAIN_HA2"]: 360, n["OUT_REMAIN_KM2"]: 900,
        n["OUT_SECSUM"]: 400, n["OUT_SPEED2"]: 82, n["OUT_FLOW2"]: 1067, n["OUT_TANK2"]: 720, n["BAR_TANK2"]: 72,
        n["OUT_TANK_SIZE"]: 1000, n["OP_NOZ_ACTIVE"]: n["STR_COMBO2"], n["OP_NOZ_ACTIVE2"]: n["STR_COMBO2"],
        n["OUT_NOZ_PRESS"]: 31, n["OUT_NOZ_RATE"]: 200, n["OUT_NOZ_DROPLET"]: 3, n["OUT_NOZ_RATE2"]: 200,
        n["OUT_NOZ_DROPLET2"]: 3,
        n["OP_SECMODE"]: n["STR_DYNAMIC"], n["OP_SECAUTO_TXT"]: n["STR_YES"],
    }
    ov[("hidden", G.CONT_EDGE_L)] = False
    ov[("hidden", G.CONT_EDGE_R)] = False
    ov[("hidden", G.CONT_DIAG_EXT[0])] = False
    # fúvókák: quattro 02 sárga / 04 piros / 03 kék / CP4916-47 lapka (folyékony műtrágya, nem automata), dolgozik: B
    isos = [2, 6, 4, 11 + 27]
    for i, k in enumerate(isos):
        ov[("hidden", G.CONT_NCHIP[i])] = False
        ov[("fill", G.FL_NCHIP[i])] = G.ISO_COLOUR[k]
        ov[("hidden", G.CONT_NCHIP_ON[i])] = i != 1
        ov[("hidden", G.CONT_NU[i])] = False
        ov[("fill", G.FL_NU[i])] = G.ISO_COLOUR[k]
        ov[G.OP_NU_ISO[i]] = G.STR_ISO[k]
        ov[("hidden", G.CONT_NU_DROP[i])] = i != 1
        ov[("hidden", G.CONT_NU_AUTO[i])] = i == 3
        ov[("hidden", G.CONT_NCHIP_CP[i])] = i != 3
        ov[("hidden", G.CONT_NU_CP[i])] = i != 3
    # fúvókadiagram: tandem 02 + 04, 200 l/ha, 0,5 m (a firmware számítása szerint, kerekítve)
    rows = [("A", 4.1, 7.4, 4.1, 7.8), ("B", 8.1, 14.9, 7.8, 13.9), ("A+B", 12.2, 22.3, 13.9, 22.3)]
    for i, (nm, v0, v1, a0, a1) in enumerate(rows):
        sx = lambda v: round(v * G.NOZ_W / G.NOZ_VMAX)
        ov[("hidden", G.NOZ_ROWS[i])] = False
        ov[G.NOZ_NAME[i]] = n[f"STR_COMBOS{[1, 2, 3][i]}"]
        ov[("pos", G.NOZ_ROWS[i], G.NOZ_RNG[i])] = (G.NOZ_X0 - 4 + sx(v0), 3)
        ov[("size", G.NOZ_RNG[i])] = (sx(v1) - sx(v0), G.NOZ_ROW_H - 6)
        ov[("pos", G.NOZ_ROWS[i], G.NOZ_ACT[i])] = (G.NOZ_X0 - 4 + sx(a0), 3)
        ov[("size", G.NOZ_ACT[i])] = (sx(a1) - sx(a0), G.NOZ_ROW_H - 6)
        ov[("fill", G.FL_NOZ[i])] = 2 if i == 1 else 15
    ov[("hidden", G.NOZ_MARK)] = False
    ov[("pos", G.DM_NOZDIAG, G.NOZ_MARK)] = (G.NOZ_X0 + round(9.5 * G.NOZ_W / G.NOZ_VMAX), G.NOZ_Y0)
    states = ["on", "on", "closed", "on", "off"]
    col = {"on": BLUE, "off": GREY, "closed": RED}
    for i, (px, pw) in enumerate(boom_layout(widths, sum(widths))):
        ov[("hidden", G.SEC_CONT[i])] = False
        ov[("pos", G.SEC_CONT[i], G.SEC_RECT[i])] = (px - G.BOOM_X0, 0)
        ov[("pos", G.SEC_CONT[i], G.SEC_NUM[i])] = (px - G.BOOM_X0 + 4, 7)
        ov[("size", G.SEC_RECT[i])] = (pw, G.SEC_H)
        ov[("fill", G.FL_SEC[i])] = col[states[i]]
        ov[("hidden", G.DROP_CONT[i])] = states[i] != "on"
        ov[("pos", G.DM_MAIN, G.DROP_CONT[i])] = (px + pw // 2 - 10, G.DROP_Y)
        ov[("hidden", G.SECROW[i])] = False
        ov[(n[f"OUT_SECW{i + 1}"])] = 80
    for i in range(3, G.pd.MAX_SECTIONS):
        ov[("hidden", G.SEC_CONT[i])] = i >= 5
    r = Renderer(pool, ov)
    r.render_mask(G.DM_MAIN, outdir / "01_fokepernyo.png")
    r.render_mask(G.DM_MAIN, outdir / "01b_fokepernyo_2lap.png", G.SK_MAIN_PAGES[1])
    r.render_mask(G.DM_MAIN, outdir / "01c_fokepernyo_3lap.png", G.SK_MAIN_PAGES[2])
    r.render_mask(G.DM_SECTIONS, outdir / "02_szakaszok.png", G.SK_SECTIONS[4])
    r.render_mask(G.DM_INFO, outdir / "03_szamlalok.png")
    r.render_mask(G.DM_MENU, outdir / "04_menu.png")
    r.render_mask(G.DM_DIAG, outdir / "06_diagnosztika_io.png")
    r.render_mask(G.DM_TANK, outdir / "07_tartaly.png")
    r.render_mask(G.DM_NOZZLES, outdir / "08_fuvokak.png")
    r.render_mask(G.DM_NOZDIAG, outdir / "08b_fuvokavaltas_diagram.png")
    for k, (gid, _l, _i, _p) in enumerate(G.pd.VT_GROUPS):
        if gid in G.GROUP_MASK:
            r.render_mask(G.GROUP_MASK[gid], outdir / f"09_{k}_csoport_{gid}.png")
    for k, (pid, _) in enumerate(G.pd.VT_PAGES):
        r.render_mask(G.PAGE_MASK[pid], outdir / f"{10 + k:02d}_beallitas_{pid}.png")
    # hidraulika: 4 szelepes nyitás folyamatban (belső tagok mozognak), keret fent
    hrows = [("Keret nyitás / csukás", "belsõ tagok"), ("Keretemelés", "fent"), ("Keretbillentés", "-"),
             ("Markerkar", "-")]
    for i, (nm, st) in enumerate(hrows):
        r.ov[("hidden", G.CONT_HROW[i])] = False
        r.ov[("text", G.OS_HNAME[i])] = nm
        r.ov[("text", G.OS_HST[i])] = st
        r.ov[("fill", G.FL_HROW[i])] = 2 if i == 0 else 7
    r.ov[("text", G.OS_HMSG)] = "Keret: a belsõ tagok nyílnak"
    for i, st in enumerate([0, 2, 0, 2, 0]):   # a két belső tag nyílik
        r.ov[G.OP_HT[i]] = G.HYD_TILE[i][st]
    r.ov[("hidden", G.HYD_ARROW[("inner_l", 0)])] = False
    r.ov[("hidden", G.HYD_ARROW[("inner_r", 0)])] = False
    r.ov[G.OP_K_HY[0]] = n["KPIC_HYDRO_FOLD_ALL_OPEN"]
    r.ov[G.OP_K_HY[1]] = n["KPIC_HYDRO_FOLD_ALL_CLOSE"]
    r.ov[G.OP_K_HY[2]] = n["KPIC_HYDRO_LIFT_UP"]
    r.ov[G.OP_K_HY[3]] = n["KPIC_HYDRO_LIFT_DOWN"]
    r.ov[G.OP_K_HY[4]] = n["KPIC_HYDRO_TILT_LEFT"]
    r.ov[G.OP_K_HY[5]] = n["KPIC_HYDRO_TILT_RIGHT"]
    r.ov[G.OP_K_HY[6]] = n["KPIC_HYDRO_FOLD_INNER_L_OPEN"]
    r.ov[G.OP_K_HY[7]] = n["KPIC_HYDRO_FOLD_INNER_L_CLOSE"]
    r.ov[G.OP_K_HPAGE] = n["KPIC_HYDRO_PAGE_1_3"]
    r.render_mask(G.DM_HYDRO, outdir / "05_hidraulika.png")
    r.render_mask(G.DM_ALARM, outdir / "90_riasztas.png")
    print(f"Előnézetek: {outdir}")
