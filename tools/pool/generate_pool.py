#!/usr/bin/env python3
"""ISO 11783-6 (VT3) object pool generálása a folyadékkijuttatóhoz.

Kimenetek:
  generated/object_pool.iop        – a firmware-be ágyazott bináris pool
  include/sprayer/vt_ids.hpp       – objektumazonosítók és elrendezési konstansok a C++ kódnak
  docs/vt_preview/*.png            – előnézeti képek minden maszkról (--preview)

Tervezési méret: 480×480 data mask, 80×80 softkey. Más felbontású terminálon az AgIsoStack++
feltöltés előtt automatikusan átméretezi a poolt (set_object_pool_scaling).

Futtatás:  python tools/pool/generate_pool.py [--preview]
"""
from __future__ import annotations

import sys
from dataclasses import dataclass, field
from pathlib import Path
from struct import pack

HERE = Path(__file__).resolve().parent
ROOT = HERE.parents[1]
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(ROOT / "tools"))

import params_def as pd  # noqa: E402
from vtdraw import (BLACK, BLUE, GREEN, GREY, NAVY, RED, SILVER, TRANSPARENT, WHITE, YELLOW,  # noqa: E402
                    load_png_indices, pack_4bit)
from svgr import render as svg_render  # noqa: E402

OUT_IOP = ROOT / "generated" / "object_pool.iop"
OUT_HPP = ROOT / "include" / "sprayer" / "vt_ids.hpp"
OUT_SCALE = ROOT / "include" / "sprayer" / "vt_scale.hpp"
ICON_DIR = ROOT / "assets" / "icons"
SVG_DIR = ROOT / "assets" / "svg"      # ESC stílusú ikonok (közösek a vetőgéppel / szóróval, ahol általánosak)
PREVIEW_DIR = ROOT / "docs" / "vt_preview"

MASK = 480          # tervezési data mask méret
SOFTKEY = 80        # tervezési softkey designator méret
NULL = 0xFFFF
VT_INPUT_BASE = 9000  # == tools/gen_params.py

# ------------------------------------------------------------------ objektumtípusok
T_WS, T_DATAMASK, T_ALARMMASK, T_CONTAINER, T_SKMASK, T_KEY, T_BUTTON = 0, 1, 2, 3, 4, 5, 6
T_INNUM, T_INLIST, T_OUTSTR, T_OUTNUM, T_LINE, T_RECT, T_BAR = 9, 10, 11, 12, 13, 14, 18
T_PIC, T_NUMVAR, T_FONT, T_LINEATTR, T_FILLATTR, T_OBJPTR = 20, 21, 23, 24, 25, 27
T_AUXFN2 = 31
AUX_MOMENTARY = 2   # AuxiliaryFunctionType2: kétállású, visszaugró (nyomógomb)

# VT font méretkódok (ISO 11783-6): 2=8×12, 3=12×16, 5=16×24, 6=24×32, 8=32×48
FONT_PX = {0: (6, 8), 1: (8, 8), 2: (8, 12), 3: (12, 16), 4: (16, 16), 5: (16, 24), 6: (24, 32),
           7: (32, 32), 8: (32, 48), 9: (48, 64)}

# Latin-1 font: az ő/ű nincs benne, a megszokott õ/û helyettesítést használjuk
LATIN1_MAP = str.maketrans({"ő": "õ", "Ő": "Õ", "ű": "û", "Ű": "Û", "–": "-", "→": ">", "…": "..."})


def vt_text(s: str) -> bytes:
    return s.translate(LATIN1_MAP).encode("latin-1")


# VT 256 színű paletta (ISO 11783-6 B. melléklet) – az ESC ikonok 8 bites képek
_LEVELS = (0, 51, 102, 153, 204, 255)
PALETTE256 = [(0, 0, 0), (255, 255, 255), (0, 153, 0), (0, 153, 153), (153, 0, 0), (153, 0, 153), (153, 153, 0),
              (204, 204, 204), (153, 153, 153), (0, 0, 255), (0, 255, 0), (0, 255, 255), (255, 0, 0),
              (255, 0, 255), (255, 255, 0), (0, 0, 153)] + \
    [(_LEVELS[r], _LEVELS[g], _LEVELS[b]) for r in range(6) for g in range(6) for b in range(6)]
_near: dict = {}


def nearest256(rgb):
    if rgb not in _near:
        r, g, b = rgb
        _near[rgb] = min(range(len(PALETTE256)), key=lambda i: (PALETTE256[i][0] - r) ** 2 +
                         (PALETTE256[i][1] - g) ** 2 + (PALETTE256[i][2] - b) ** 2)
    return _near[rgb]


def svg_indices(name: str, size: int, bg: int, ss: int = 8):
    """SVG → 8 bites palettaindexek (numpy, sor × oszlop), a háttérszínre simítva (nincs átlátszóság).
    ss: élsimítás (túlmintavételezés); 1 = éles szélek, sokkal kisebb RLE-kép (nagy maszkrajzokhoz)"""
    import numpy as np
    from PIL import Image
    rgba = svg_render(SVG_DIR / f"{name}.svg", size, ss=ss)
    base = Image.new("RGBA", rgba.size, PALETTE256[bg] + (255,))
    base.alpha_composite(rgba)
    img = base.convert("RGB")
    w, h = img.size
    px = img.load()
    return np.array([[nearest256(px[x, y]) for x in range(w)] for y in range(h)], dtype=np.uint8)


def rle8(data: bytes) -> bytes:
    out = bytearray()
    i = 0
    while i < len(data):
        j = i
        while j < len(data) and data[j] == data[i] and j - i < 255:
            j += 1
        out += bytes((j - i, data[i]))
        i = j
    return bytes(out)


# ------------------------------------------------------------------ pool modell
@dataclass
class Obj:
    id: int
    type: int
    body: bytes
    meta: dict = field(default_factory=dict)


class Pool:
    def __init__(self):
        self.objs: dict[int, Obj] = {}
        self.names: dict[str, int] = {}
        self.counters: dict[str, int] = {}

    def new_id(self, base: int) -> int:
        n = self.counters.get(str(base), base)
        while n in self.objs:
            n += 1
        self.counters[str(base)] = n + 1
        return n

    def put(self, ident: int, kind: int, body: bytes, name: str | None = None, **meta) -> int:
        assert 0 <= ident < NULL, ident
        assert ident not in self.objs, f"duplikált ID {ident} ({name})"
        self.objs[ident] = Obj(ident, kind, body, meta)
        if name:
            assert name not in self.names, name
            self.names[name] = ident
        return ident

    def binary(self) -> bytes:
        out = bytearray()
        for ident in sorted(self.objs):
            o = self.objs[ident]
            out += pack("<HB", o.id, o.type) + o.body
        return bytes(out)

    # ---------------------------------------------------------------- objektumok
    @staticmethod
    def _children(items):
        return b"".join(pack("<Hhh", c, x, y) for c, x, y in items)

    def working_set(self, ident, active_mask, children, bg=SILVER):
        return self.put(ident, T_WS, pack("<BBHBBB", bg, 1, active_mask, len(children), 0, 0) +
                        self._children(children), kids=children, bg=bg)

    def data_mask(self, ident, softkey_mask, children, bg=SILVER, name=None):
        return self.put(ident, T_DATAMASK, pack("<BHBB", bg, softkey_mask, len(children), 0) +
                        self._children(children), name, kids=children, bg=bg, sk=softkey_mask)

    def alarm_mask(self, ident, softkey_mask, children, bg=WHITE, priority=1, acoustic=1, name=None):
        return self.put(ident, T_ALARMMASK, pack("<BHBBBB", bg, softkey_mask, priority, acoustic, len(children), 0)
                        + self._children(children), name, kids=children, bg=bg, sk=softkey_mask)

    def container(self, ident, w, h, children, hidden=False, name=None):
        return self.put(ident, T_CONTAINER, pack("<HHBBB", w, h, 1 if hidden else 0, len(children), 0) +
                        self._children(children), name, kids=children, w=w, h=h, hidden=hidden)

    def softkey_mask(self, ident, keys, bg=SILVER, name=None):
        return self.put(ident, T_SKMASK, pack("<BBB", bg, len(keys), 0) + b"".join(pack("<H", k) for k in keys),
                        name, keys=keys, bg=bg)

    def key(self, ident, code, children, bg=SILVER, name=None):
        return self.put(ident, T_KEY, pack("<BBBB", bg, code, len(children), 0) + self._children(children), name,
                        kids=children, bg=bg)

    def button(self, ident, w, h, code, children, bg=WHITE, border=BLACK, name=None):
        return self.put(ident, T_BUTTON, pack("<HHBBBBBB", w, h, bg, border, code, 0, len(children), 0) +
                        self._children(children), name, kids=children, w=w, h=h, bg=bg)

    def font(self, ident, colour, size, name=None):
        return self.put(ident, T_FONT, pack("<BBBBB", colour, size, 0, 0, 0), name, colour=colour, size=size)

    def line_attr(self, ident, colour, width=1, name=None):
        return self.put(ident, T_LINEATTR, pack("<BBHB", colour, width, 0xFFFF, 0), name, colour=colour, width=width)

    def fill_attr(self, ident, colour, name=None, ftype=2):
        return self.put(ident, T_FILLATTR, pack("<BBHB", ftype, colour, NULL, 0), name, colour=colour, ftype=ftype)

    def rect(self, ident, w, h, line_attr, fill_attr, suppress=0, name=None):
        return self.put(ident, T_RECT, pack("<HHHBHB", line_attr, w, h, suppress, fill_attr, 0), name,
                        w=w, h=h, line=line_attr, fill=fill_attr, suppress=suppress)

    def line(self, ident, w, h, line_attr, direction=0, name=None):
        return self.put(ident, T_LINE, pack("<HHHBB", line_attr, w, h, direction, 0), name, w=w, h=h,
                        line=line_attr)

    def out_str(self, ident, text, w, h, font, bg=WHITE, transparent=True, align=0, name=None):
        raw = vt_text(text)
        return self.put(ident, T_OUTSTR, pack("<HHBHBHBH", w, h, bg, font, 1 if transparent else 0, NULL, align,
                                              len(raw)) + raw + b"\x00", name, text=text, w=w, h=h, font=font,
                        bg=bg, transparent=transparent, align=align)

    def out_num(self, ident, w, h, font, value=0, scale=1.0, offset=0, decimals=0, align=2, bg=WHITE,
                transparent=True, name=None):
        return self.put(ident, T_OUTNUM, pack("<HHBHBHIifBBBB", w, h, bg, font, 1 if transparent else 0, NULL,
                                              value, offset, scale, decimals, 0, align, 0), name,
                        w=w, h=h, font=font, value=value, scale=scale, offset=offset, decimals=decimals,
                        align=align, bg=bg, transparent=transparent)

    def in_num(self, ident, w, h, font, value, vmin, vmax, scale, offset, decimals, bg=WHITE, name=None):
        return self.put(ident, T_INNUM, pack("<HHBHBHIIIifBBBBB", w, h, bg, font, 0, NULL, value, vmin, vmax,
                                             offset, scale, decimals, 0, 2, 1, 0), name,
                        w=w, h=h, font=font, value=value, scale=scale, offset=offset, decimals=decimals, bg=bg)

    def in_list(self, ident, w, h, items, value=0, name=None):
        return self.put(ident, T_INLIST, pack("<HHHBBBB", w, h, NULL, value, len(items), 1, 0) +
                        b"".join(pack("<H", i) for i in items), name, w=w, h=h, items=items, value=value)

    def bar(self, ident, w, h, colour, vmax, value=0, horizontal=False, name=None):
        options = 0x01 | (0x10 if horizontal else 0)  # keret + tájolás
        return self.put(ident, T_BAR, pack("<HHBBBBHHHHHHB", w, h, colour, RED, options, 0, 0, vmax, NULL, value,
                                           NULL, 0, 0), name, w=w, h=h, colour=colour, vmax=vmax, value=value,
                        horizontal=horizontal)

    def picture(self, ident, icon_name, name=None, display_width=None):
        idx = load_png_indices(ICON_DIR / f"{icon_name}.png")
        h, w = idx.shape
        raw = pack_4bit(idx)
        dw = display_width or w
        return self.put(ident, T_PIC, pack("<HHHBBBIB", dw, w, h, 1, 0x01, TRANSPARENT, len(raw), 0) + raw, name,
                        w=w, h=h, icon=icon_name, idx=idx)

    def svg_picture(self, ident, icon, size, bg, name=None):
        """8 bites ESC ikon (RLE, ha kisebb), a háttérszínre simítva."""
        idx = svg_indices(icon, size, bg)
        h, w = idx.shape
        pix = idx.tobytes()
        packed = rle8(pix)
        use_rle = len(packed) < len(pix)
        data = packed if use_rle else pix
        return self.put(ident, T_PIC, pack("<HHHBBBIB", w, w, h, 2, 0x04 if use_rle else 0x00, 0, len(data), 0) +
                        data, name, w=w, h=h, icon=icon, idx=idx, pal256=True)

    def svg_tile(self, ident, icon, w, h, size, bg, name=None, ss=1):
        """nem négyzetes kép: size × size-os SVG bal felső w × h része (8 bit, RLE; alapból élsimítás nélkül,
        mint a terminálok saját rajzai – így a nagy maszkrajzok töredékméretűek)"""
        idx = svg_indices(icon, size, bg, ss)[:h, :w].copy()
        pix = idx.tobytes()
        packed = rle8(pix)
        use_rle = len(packed) < len(pix)
        data = packed if use_rle else pix
        return self.put(ident, T_PIC, pack("<HHHBBBIB", w, w, h, 2, 0x04 if use_rle else 0x00, 0, len(data), 0) +
                        data, name, w=w, h=h, icon=icon, idx=idx, pal256=True)

    def obj_ptr(self, ident, target, name=None):
        return self.put(ident, T_OBJPTR, pack("<H", target), name, value=target)

    def aux_function(self, ident, ftype, children, bg=SILVER, name=None):
        return self.put(ident, T_AUXFN2, pack("<BBB", bg, ftype, len(children)) + self._children(children), name,
                        kids=children)


P = Pool()

# ------------------------------------------------------------------ alapobjektumok
F_SMALL = P.font(23000, BLACK, 2, "F_SMALL")        # 8×12
F_LABEL = P.font(23001, BLACK, 3, "F_LABEL")        # 12×16
F_LABEL_W = P.font(23002, WHITE, 3, "F_LABEL_W")
F_VALUE = P.font(23003, BLACK, 5, "F_VALUE")        # 16×24
F_BIG = P.font(23004, BLACK, 6, "F_BIG")            # 24×32
F_HUGE = P.font(23005, NAVY, 8, "F_HUGE")           # 32×48
F_TITLE = P.font(23006, WHITE, 5, "F_TITLE")
F_INPUT = P.font(23007, NAVY, 5, "F_INPUT")         # beviteli mezők 16×24
F_INPUT_S = P.font(23008, NAVY, 3, "F_INPUT_S")     # beviteli listák 12×16
F_RED = P.font(23009, RED, 5, "F_RED")
F_VALUE_N = P.font(23010, NAVY, 5, "F_VALUE_N")

L_BLACK = P.line_attr(24000, BLACK, 1, "L_BLACK")
L_NAVY2 = P.line_attr(24001, NAVY, 2, "L_NAVY2")
L_BLACK2 = P.line_attr(24002, BLACK, 2, "L_BLACK2")

FL_WHITE = P.fill_attr(25000, WHITE, "FL_WHITE")
FL_NAVY = P.fill_attr(25001, NAVY, "FL_NAVY")
FL_SILVER = P.fill_attr(25002, SILVER, "FL_SILVER")
FL_BLACK = P.fill_attr(25003, BLACK, "FL_BLACK")
FL_SEC = [P.fill_attr(25010 + i, GREY, f"FL_SEC{i + 1}") for i in range(pd.MAX_SECTIONS)]

# ------------------------------------------------------------------ képek
# Maszkon használt képek (30000-től). A softkey-k és a working set jelölő képei KÜLÖN objektumok
# (KPIC, 31000-től), mert a feltöltéskori méretezés a kettőt eltérően kezeli: a maszkképek a maszk
# arányában, a softkey-képek a gomb méretéhez igazodnak (src/app/pool_scaler.cpp).
# A maszkképek csak akkor kerülnek a poolba, ha valami hivatkozik rájuk (a használatlan régi ikonok nem
# foglalnak helyet a terminál memóriájában).
MASK_SVG = {"sk_master_on": "softkeys/softkey_master_on", "sk_master_off": "softkeys/softkey_master_off"}


class _MaskPics(dict):
    def __missing__(self, icon):
        ident = 30000 + len(self)
        if icon in MASK_SVG:
            v = P.svg_picture(ident, MASK_SVG[icon], 64, SILVER, "PIC_" + icon.upper())
        else:
            v = P.picture(ident, icon, "PIC_" + icon.upper())
        self[icon] = v
        return v


PIC = _MaskPics()
# a VtUi által futásidőben választott állapotképek
for _ic in ("b_alarm", "b_auto", "b_hold", "b_manual", "b_ok", "b_p1", "b_p2", "b_p3", "b_sec_auto", "b_sec_manual",
            "b_sim", "b_src_gps", "b_src_none", "b_src_sim", "b_src_tractor", "b_src_wheel", "b_tc", "b_valve_closed",
            "b_valve_open", "b_warning", "al_alarm"):
    PIC[_ic]
KPIC: dict[str, int] = {}


# A softkey-k ESC stílusú (SVG) képei; ami nincs SVG-ben, az a régi PNG (assets/icons).
KEY_SVG = {
    "sk_master_on": "softkeys/softkey_master_on", "sk_master_off": "softkeys/softkey_master_off",
    "sk_auto": "softkeys/softkey_mode_auto", "sk_manual": "softkeys/softkey_mode_manual",
    "sk_edge_l_on": "softkeys/softkey_edge_l_on", "sk_edge_l_off": "softkeys/softkey_edge_l_off",
    "sk_edge_r_on": "softkeys/softkey_edge_r_on", "sk_edge_r_off": "softkeys/softkey_edge_r_off",
    "sk_plus": "softkeys/softkey_rate_plus", "sk_minus": "softkeys/softkey_rate_minus",
    "sk_rate_reset": "softkeys/softkey_rate_reset",
    "sk_sections": "softkeys/softkey_sections", "sk_preset": "softkeys/softkey_preset",
    "sk_info": "menu/menu_counters", "sk_menu": "softkeys/softkey_set", "sk_back": "softkeys/softkey_back",
    "sk_sec_all": "softkeys/softkey_sec_all", "sk_sec_auto": "softkeys/softkey_sec_auto",
    "sk_reset": "softkeys/softkey_reset_day", "sk_equal": "softkeys/softkey_equal",
    "sk_tank": "menu/menu_tank", "sk_tank_full": "softkeys/softkey_tank_full",
    "sk_tank_empty": "softkeys/softkey_tank_empty", "sk_start": "softkeys/softkey_start",
    "sk_stop": "softkeys/softkey_stop", "sk_save": "softkeys/softkey_save", "sk_cancel": "softkeys/softkey_cancel",
    "sk_ack": "softkeys/softkey_ack", "sk_l_close": "softkeys/softkey_l_close", "sk_l_open": "softkeys/softkey_l_open",
    "sk_r_close": "softkeys/softkey_r_close", "sk_r_open": "softkeys/softkey_r_open",
    "sk_funcs": "softkeys/softkey_func", "sk_zero": "softkeys/softkey_zero",
    "sk_nozzles": "softkeys/softkey_nozzles", "sk_noz_auto": "softkeys/softkey_noz_auto",
    "logo": "main/main_logo",
    "sk_light_on": "softkeys/softkey_light_on", "sk_light_off": "softkeys/softkey_light_off",
    "sk_drop_plus": "softkeys/softkey_drop_plus", "sk_drop_minus": "softkeys/softkey_drop_minus",
    "sk_page_1": "softkeys/softkey_page_1", "sk_page_2": "softkeys/softkey_page_2", "sk_page_3": "softkeys/softkey_page_3",
    "sk_diagram": "softkeys/softkey_chart", "sk_noz_set": "softkeys/softkey_set", "sk_combos": "menu/menu_combos",
    "sk_grease_auto_on": "softkeys/softkey_grease_auto_on", "sk_grease_auto_off": "softkeys/softkey_grease_auto_off",
    "sk_grease_on": "softkeys/softkey_grease_on", "sk_grease_off": "softkeys/softkey_grease_off",
}
KEY_SVG.update({f"sk_sec_{i}": f"softkeys/softkey_sec_{i}" for i in range(1, 17)})
KEY_SVG.update({f"sk_noz_{i}": f"softkeys/softkey_noz_{i}" for i in range(1, 5)})
KEY_ICON_PX = 64
_kpic_n = [0, 0]   # [általános, hidraulika] softkey-képek száma


def key_pic(icon: str) -> int:
    """Softkey / working set kép (egy ikonhoz egy objektum, csak gombokon használva).
    Az icon lehet régi PNG név (sk_…) vagy közvetlenül SVG útvonal (pl. menu/menu_rate)."""
    if icon not in KPIC:
        hyd = icon.startswith("hydro/")
        ident = (31600 + _kpic_n[1]) if hyd else (31000 + _kpic_n[0])
        _kpic_n[1 if hyd else 0] += 1
        svg = KEY_SVG.get(icon, icon if "/" in icon else None)
        if svg:
            KPIC[icon] = P.svg_picture(ident, svg, KEY_ICON_PX, SILVER, "KPIC_" + icon.upper().replace("/", "_"))
        else:
            KPIC[icon] = P.picture(ident, icon, "KPIC_" + icon.upper())
    return KPIC[icon]


BTN_PIC: dict[tuple, int] = {}


def btn_pic(svg: str, size: int = 56) -> int:
    """Maszkon (érintőgombon) használt ESC kép, fehér háttérre simítva."""
    k = (svg, size)
    if k not in BTN_PIC:
        BTN_PIC[k] = P.svg_picture(P.new_id(30600), svg, size, WHITE,
                                   "PIC_B_" + svg.split("/")[-1].upper() + ("" if size == 56 else f"_{size}"))
    return BTN_PIC[k]

# ------------------------------------------------------------------ közös szövegek
_str_id = [11000]


def S(text, w=None, h=None, font=F_LABEL, align=0, name=None, transparent=True, bg=WHITE):
    fw, fh = FONT_PX[P.objs[font].meta["size"]]
    w = w or fw * len(text) + 2
    h = h or fh + 4
    ident = P.new_id(11000)
    return P.out_str(ident, text, w, h, font, bg=bg, transparent=transparent, align=align, name=name)


def N(name, w, font=F_VALUE, decimals=0, scale=1.0, offset=0, align=2, h=None, value=0):
    fh = FONT_PX[P.objs[font].meta["size"]][1]
    return P.out_num(P.new_id(12000), w, h or fh + 4, font, value=value, scale=scale, offset=offset,
                     decimals=decimals, align=align, name=name)


def R(w, h, fill=FL_WHITE, line=L_BLACK, suppress=0, name=None):
    return P.rect(P.new_id(14000), w, h, line, fill, suppress, name)


def title_bar(text):
    return [(R(MASK, 40, FL_NAVY, L_BLACK, 0x0F), 0, 0), (S(text, 460, 28, F_TITLE), 10, 8)]


# ------------------------------------------------------------------ softkey-ek
_key_code = [1]


def KEY(name, icon=None, child=None):
    code = _key_code[0]
    _key_code[0] += 1
    c = child if child is not None else key_pic(icon)
    w = P.objs[c].meta.get("w", 64) if P.objs[c].type == T_PIC else 64
    off = max(0, (SOFTKEY - w) // 2)
    return P.key(P.new_id(5000), code, [(c, off, off)], name=name)


for _ic in ("sk_master_on", "sk_master_off", "sk_auto", "sk_manual", "sk_edge_l_on", "sk_edge_l_off", "sk_edge_r_on",
            "sk_edge_r_off"):
    key_pic(_ic)
OP_K_MASTER = P.obj_ptr(27000, KPIC["sk_master_off"], "OP_K_MASTER")
OP_K_MODE = P.obj_ptr(27001, KPIC["sk_auto"], "OP_K_MODE")
OP_K_EDGE_L = P.obj_ptr(27002, KPIC["sk_edge_l_off"], "OP_K_EDGE_L")
OP_K_EDGE_R = P.obj_ptr(27003, KPIC["sk_edge_r_off"], "OP_K_EDGE_R")
K_MASTER = KEY("K_MASTER", child=OP_K_MASTER)
K_MODE = KEY("K_MODE", child=OP_K_MODE)
K_PLUS = KEY("K_PLUS", "sk_plus")
K_MINUS = KEY("K_MINUS", "sk_minus")
K_SECTIONS = KEY("K_SECTIONS", "sk_sections")
K_PRESET = KEY("K_PRESET", "sk_preset")
K_INFO = KEY("K_INFO", "sk_info")
K_MENU = KEY("K_MENU", "sk_menu")
K_BACK = KEY("K_BACK", "sk_back")
K_SEC_ALL = KEY("K_SEC_ALL", "sk_sec_all")
K_SEC_AUTO = KEY("K_SEC_AUTO", "sk_sec_auto")
K_SEC = [KEY(f"K_S{i + 1}", f"sk_sec_{i + 1}") for i in range(pd.MAX_SECTIONS)]
K_RESET_DAY = KEY("K_RESET_DAY", "sk_reset")
K_TANK = KEY("K_TANK", "sk_tank")
K_EQUAL = KEY("K_EQUAL", "sk_equal")
K_TANK_FULL = KEY("K_TANK_FULL", "sk_tank_full")
K_TANK_EMPTY = KEY("K_TANK_EMPTY", "sk_tank_empty")
K_FCAL_START = KEY("K_FCAL_START", "sk_start")
K_FCAL_STOP = KEY("K_FCAL_STOP", "sk_stop")
K_FCAL_SAVE = KEY("K_FCAL_SAVE", "sk_save")
K_FCAL_CANCEL = KEY("K_FCAL_CANCEL", "sk_cancel")
K_WCAL_START = KEY("K_WCAL_START", "sk_start")
K_WCAL_STOP = KEY("K_WCAL_STOP", "sk_stop")
K_WCAL_SAVE = KEY("K_WCAL_SAVE", "sk_save")
K_WCAL_CANCEL = KEY("K_WCAL_CANCEL", "sk_cancel")
K_ACK = KEY("K_ACK", "sk_ack")
K_L_CLOSE = KEY("K_L_CLOSE", "sk_l_close")
K_L_OPEN = KEY("K_L_OPEN", "sk_l_open")
K_R_CLOSE = KEY("K_R_CLOSE", "sk_r_close")
K_R_OPEN = KEY("K_R_OPEN", "sk_r_open")
K_EDGE_L = KEY("K_EDGE_L", child=OP_K_EDGE_L)
K_EDGE_R = KEY("K_EDGE_R", child=OP_K_EDGE_R)
K_PZERO = KEY("K_PZERO", "sk_zero")
K_RATE_RESET = KEY("K_RATE_RESET", "sk_rate_reset")
# gépfüggő gombok: objektummutatóval, hogy a VtUi üresre tehesse (a hely megmarad, a gombok nem csúsznak)
for _ic in ("sk_nozzles", "sk_drop_plus", "sk_drop_minus", "sk_light_on", "sk_light_off", "sk_page_1", "sk_page_2",
            "sk_page_3", "sk_l_close", "sk_l_open", "sk_r_open", "sk_r_close") + tuple(f"sk_sec_{i}" for i in (1, 2, 3, 4)):
    key_pic(_ic)
OP_K_NOZZLES = P.obj_ptr(P.new_id(27100), KPIC["sk_nozzles"], "OP_K_NOZZLES")
OP_K_DROP_PLUS = P.obj_ptr(P.new_id(27100), KPIC["sk_drop_plus"], "OP_K_DROP_PLUS")
OP_K_DROP_MINUS = P.obj_ptr(P.new_id(27100), KPIC["sk_drop_minus"], "OP_K_DROP_MINUS")
OP_K_LIGHT = P.obj_ptr(P.new_id(27100), KPIC["sk_light_off"], "OP_K_LIGHT")
OP_K_PAGE = P.obj_ptr(P.new_id(27100), KPIC["sk_page_1"], "OP_K_PAGE")
OP_K_SLOT = [P.obj_ptr(P.new_id(27100), KPIC[f"sk_sec_{i + 1}"], f"OP_K_SLOT{i + 1}") for i in range(4)]
K_NOZZLES = KEY("K_NOZZLES", child=OP_K_NOZZLES)
K_DROP_PLUS = KEY("K_DROP_PLUS", child=OP_K_DROP_PLUS)
K_DROP_MINUS = KEY("K_DROP_MINUS", child=OP_K_DROP_MINUS)
K_LIGHT = KEY("K_LIGHT", child=OP_K_LIGHT)
K_PAGE_NEXT = KEY("K_PAGE_NEXT", child=OP_K_PAGE)
K_SLOT = [KEY(f"K_SLOT{i + 1}", child=OP_K_SLOT[i]) for i in range(4)]
K_DIAGRAM = KEY("K_DIAGRAM", "sk_diagram")
K_NOZ_SET = KEY("K_NOZ_SET", "sk_noz_set")
K_COMBOS = KEY("K_COMBOS", "sk_combos")
_blank_n = [0]


def BLANK():
    """Üres softkey (a hely megmarad)."""
    _blank_n[0] += 1
    code = _key_code[0]
    _key_code[0] += 1
    return P.key(P.new_id(5000), code, [], name=f"K_BLANK{_blank_n[0]}")

K_NOZ = [KEY(f"K_NOZ_{'ABCD'[i]}", f"sk_noz_{i + 1}") for i in range(4)]
K_NOZ_AUTO = KEY("K_NOZ_AUTO", "sk_noz_auto")

# Beállítások: csoportok (menü) → oldalak. Minden oldal pontosan egy helyen érhető el (params_def.VT_GROUPS).
GROUP_IDS = [g[0] for g in pd.VT_GROUPS]
K_GROUP = {gid: KEY("K_GR_" + gid.upper(), icon) for gid, _l, icon, _p in pd.VT_GROUPS}
K_PAGE = {pid: KEY("K_PG_" + pid.upper(), pd.PAGE_ICON[pid]) for pid, _ in pd.VT_PAGES}
K_PAGE["io"] = KEY("K_PG_IO", pd.PAGE_ICON["io"])
K_PAGE["noz_unit"] = KEY("K_PG_NOZ_UNIT", pd.PAGE_ICON["noz_unit"])

# ------------------------------------------------------------------ hidraulika (külön modul az ISOBUS-on)
# A funkciógombok helyén objektummutatók: a VtUi a modulon beállított funkciók szerint tölti fel őket
# (lapozva, 4 funkció × 2 irány laponként). Az ikonok: assets/svg/hydro (tools/pool/hydro_icons.py).
HYD_SETS = ("all", "whole", "inner", "outer", "inner_l", "inner_r", "outer_l", "outer_r")
HYD_KEY_ICONS = (["hydro/hyd"] + [f"hydro/fold_{st}_{d}" for st in HYD_SETS for d in ("open", "close")] +
                 [f"hydro/foldn_{n}_{d}" for n in range(1, 5) for d in ("open", "close")] +
                 ["hydro/lift_up", "hydro/lift_down", "hydro/tilt_left", "hydro/tilt_right", "hydro/wingl_up",
                  "hydro/wingl_down", "hydro/wingr_up", "hydro/wingr_down", "hydro/lock_lock", "hydro/lock_unlock",
                  "hydro/drawbar_left", "hydro/drawbar_right", "hydro/aux1_a", "hydro/aux1_b", "hydro/aux2_a",
                  "hydro/aux2_b"] +
                 [f"hydro/page_{n}_{m}" for m in range(2, 5) for n in range(1, m + 1)])
for _ic in HYD_KEY_ICONS:
    key_pic(_ic)
# saját ID-tartomány (5900-, 27300-) és gombkód (200-): a meglévő objektumok azonosítói nem tolódnak el
_hyd_key = [5900, 200]


def HKEY(name, child):
    ident, code = _hyd_key
    _hyd_key[0] += 1
    _hyd_key[1] += 1
    off = (SOFTKEY - KEY_ICON_PX) // 2
    return P.key(ident, code, [(child, off, off)], name=name)


OP_K_HYD = P.obj_ptr(27300, KPIC["hydro/hyd"], "OP_K_HYD")
K_HYD = HKEY("K_HYD", OP_K_HYD)
OP_K_HY = [P.obj_ptr(27301 + i, KPIC["hydro/hyd"], f"OP_K_HY{i + 1}") for i in range(8)]
K_HY = [HKEY(f"K_HY{i + 1}", OP_K_HY[i]) for i in range(8)]
OP_K_HPAGE = P.obj_ptr(27309, KPIC["hydro/page_1_2"], "OP_K_HPAGE")
K_HPAGE = HKEY("K_HPAGE", OP_K_HPAGE)
HYD_KEY_BASE = 0xF000   # AUX-N hidraulikafunkciók belső kódja: HYD_KEY_BASE + parancs * 2 + irány

# Automata zsírzó gomb a 2. lap korábban üres helyén: a gomb az üres gomb helyét (ID, kód) foglalja el, a
# mutató saját ID-t kap, a képek a generátor végén (lent) jönnek létre – a régi ID-k nem tolódnak.
OP_K_GREASE = P.obj_ptr(27341, KPIC["sk_light_off"], "OP_K_GREASE")   # a VtUi állítja (vagy üresre)
K_GREASE = KEY("K_GREASE", child=OP_K_GREASE)
_blank_n[0] += 1   # a régi üres gomb sorszáma (a többi K_BLANKn neve ne változzon)

# Főképernyő: 10 gombos terminál (Müller BASIC: 2 × 5), 3 lap; a lapváltó mindig a bal oszlop alján, körbe lapoz.
# Sorrend a maszkban: jobb oszlop fentről le (0–4), bal oszlop fentről le (5–9). A gépen nem létező funkció
# helye üres marad (a VtUi az objektummutatót NULL-ra állítja).
SK_MAIN_PAGES = [
    P.softkey_mask(4000, [K_MASTER, K_PLUS, K_MINUS, K_RATE_RESET, K_MODE] + K_SLOT + [K_PAGE_NEXT], name="SK_MAIN"),
    P.softkey_mask(4033, [K_SEC_AUTO, K_DROP_PLUS, K_DROP_MINUS, K_NOZZLES, K_PRESET, K_EDGE_L, K_EDGE_R, K_LIGHT,
                          K_GREASE, K_PAGE_NEXT], name="SK_MAIN2"),
    P.softkey_mask(4034, [K_SECTIONS, K_INFO, K_TANK, K_MENU, K_HYD, BLANK(), BLANK(), BLANK(), BLANK(),
                          K_PAGE_NEXT], name="SK_MAIN3"),
]
BLANK()   # a K_HYD helyén korábban üres gomb volt – a számlálók miatt marad, így a régi ID-k nem tolódnak
SK_MAIN = SK_MAIN_PAGES[0]
SK_PRESS = P.softkey_mask(4031, [K_BACK, K_PZERO], name="SK_PRESS")
SK_NOZ = P.softkey_mask(4032, [K_BACK] + K_NOZ + [K_NOZ_AUTO, K_DROP_MINUS, K_DROP_PLUS, K_DIAGRAM, K_NOZ_SET],
                        name="SK_NOZ")
SK_NOZDIAG = P.softkey_mask(4035, [K_BACK, K_DROP_MINUS, K_DROP_PLUS, K_COMBOS], name="SK_NOZDIAG")
SK_HYDRO = P.softkey_mask(4036, [K_BACK] + K_HY + [K_HPAGE], name="SK_HYDRO")
SK_BACK = P.softkey_mask(4001, [K_BACK], name="SK_BACK")
SK_INFO = P.softkey_mask(4002, [K_BACK, K_RESET_DAY], name="SK_INFO")
SK_MENU = P.softkey_mask(4003, [K_BACK] + [K_GROUP[g] for g in GROUP_IDS], name="SK_MENU")
SK_SECW = P.softkey_mask(4004, [K_BACK, K_EQUAL], name="SK_SECW")
SK_TANK = P.softkey_mask(4005, [K_BACK, K_TANK_FULL, K_TANK_EMPTY], name="SK_TANK")
SK_FCAL = P.softkey_mask(4006, [K_BACK, K_FCAL_START, K_FCAL_STOP, K_FCAL_SAVE, K_FCAL_CANCEL], name="SK_FCAL")
SK_WCAL = P.softkey_mask(4007, [K_BACK, K_WCAL_START, K_WCAL_STOP, K_WCAL_SAVE, K_WCAL_CANCEL], name="SK_WCAL")
SK_ALARM = P.softkey_mask(4008, [K_ACK], name="SK_ALARM")
SK_SECTIONS = [P.softkey_mask(4010 + n, [K_BACK, K_SEC_ALL] + K_SEC[:n], name=f"SK_SECTIONS_{n}")
               for n in range(1, pd.MAX_SECTIONS + 1)]
SK_GROUP = {}
for _gi, (_gid, _l, _ic, _pages) in enumerate(pd.VT_GROUPS):
    if len(_pages) > 1:
        SK_GROUP[_gid] = P.softkey_mask(4040 + _gi, [K_BACK] + [K_PAGE[pg] for pg in _pages], name="SK_GR_" + _gid.upper())

# ------------------------------------------------------------------ állapotszövegek (object pointerrel váltva)
MSG = {}
for key, text in [("master_off", "FÕKAPCSOLÓ KI"), ("spraying", "KIJUTTATÁS"),
                  ("no_sections", "NINCS BEKAPCSOLT SZAKASZ"), ("speed_low", "SEBESSÉG A KÜSZÖB ALATT"),
                  ("no_speed", "NINCS SEBESSÉGJEL"), ("hold", "KIJUTTATÁS - SZABÁLYZÁS ÁLL (LASSÚ)"),
                  ("calibrating", "ÁTFOLYÁSMÉRÕ KALIBRÁLÁS"), ("manual", "KIJUTTATÁS - KÉZI MÓD"),
                  ("work_up", "MUNKAKAPCSOLÓ: NINCS MUNKÁBAN")]:
    MSG[key] = S(text, 460, 24, F_LABEL, name="STR_MSG_" + key.upper())
ALARM_TEXTS = ["Nincs átfolyás", "Elõírt érték nem tartható", "Nincs sebességjel",
               "ISOBUS sebesség kiesett, kerékszenzor", "Tartály alacsony szint", "Tartály üres",
               "Átfolyásmérõ nincs kalibrálva", "Kerékszenzor nincs kalibrálva",
               "Szakaszszélességek összege eltér", "Szimuláció aktív", "Task Controller kapcsolat megszakadt",
               "Nyomás a minimum alatt", "Nyomás a maximum fölött", "Nyomásszenzor hiba", "AgOpenGPS kapcsolat megszakadt",
               "Kimenetek letiltva", "Fúvóka a munkanyomáson kívül"]
STR_ALARM = [S(t.upper(), 460, 24, F_LABEL, name=f"STR_ALARM_{i}") for i, t in enumerate(ALARM_TEXTS)]
STR_ALARM_BIG = [S(t, 440, 56, F_RED, name=f"STR_ALARMBIG_{i}") for i, t in enumerate(ALARM_TEXTS)]
CAL_STATE = [S("Indításra kész", 300, 22, F_LABEL, name="STR_CAL_IDLE"),
             S("Mérés folyamatban...", 300, 22, F_LABEL, name="STR_CAL_RUN"),
             S("Kész - ellenõrizd, mentsd", 300, 22, F_LABEL, name="STR_CAL_STOP")]
STR_DIR_MORE = S("TÖBB", 120, 22, F_LABEL, name="STR_DIR_MORE")
STR_DIR_LESS = S("KEVESEBB", 120, 22, F_LABEL, name="STR_DIR_LESS")
STR_YES = S("IGEN", 120, 22, F_LABEL, name="STR_YES")
STR_NO = S("NEM", 120, 22, F_LABEL, name="STR_NO")
STR_OK = S("RENDBEN", 120, 22, F_LABEL, name="STR_OK")
STR_DIFF = S("ELTÉR!", 120, 22, F_RED, name="STR_DIFF")
STR_TC_ON = S("Kapcsolódva", 200, 22, F_LABEL, name="STR_TC_ON")
STR_TC_OFF = S("Nincs kapcsolat", 200, 22, F_LABEL, name="STR_TC_OFF")
STR_TC_DIS = S("Kikapcsolva", 200, 22, F_LABEL, name="STR_TC_DIS")
STR_P_MEAS = S("mért", 60, 16, F_SMALL, name="STR_P_MEAS")
STR_P_THEORY = S("elméleti", 70, 16, F_SMALL, name="STR_P_THEORY")
STR_IO_OK = S("RENDBEN", 140, 22, F_LABEL, name="STR_IO_OK")
STR_IO_ERR = S("HIBA", 140, 22, F_RED, name="STR_IO_ERR")
STR_IO_NONE = S("nincs kimenet", 140, 22, F_LABEL, name="STR_IO_NONE")
STR_AUTO = S("Automata", 120, 22, F_LABEL, name="STR_AUTO")
STR_MANUAL = S("Kézi", 120, 22, F_LABEL, name="STR_MANUAL")
# fúvókakombinációk nevei (A, B, A+B, …) a bitmaszk szerint (index = maszk, 0 = üres)
COMBO_NAMES = ["", "A", "B", "A+B", "C", "A+C", "B+C", "A+B+C", "D", "A+D", "B+D", "A+B+D", "C+D", "A+C+D", "B+C+D",
               "A+B+C+D"]
STR_COMBO = [S(COMBO_NAMES[m] or "-", 120, 22, F_LABEL, name=f"STR_COMBO{m}") for m in range(16)]
STR_COMBO_S = [S(COMBO_NAMES[m] or "-", 64, 14, F_SMALL, name=f"STR_COMBOS{m}") for m in range(16)]

# ================================================================== FŐKÉPERNYŐ (1000)
main_kids = []
add = main_kids.append
add((R(234, 150), 4, 4))
add((R(234, 150), 242, 4))
# bal panel: kijuttatás
add((PIC["ic_rate"], 10, 12))
add((N("OUT_ACT_RATE", 136, F_HUGE, h=52), 60, 6))
add((S("l/ha", font=F_SMALL), 198, 40))
add((P.obj_ptr(27010, PIC["b_auto"], "OP_MODE"), 12, 62))
add((N("OUT_TGT_RATE", 84, F_VALUE_N, decimals=0), 58, 70))
add((S("l/ha", font=F_SMALL), 146, 78))
add((N("OUT_OFFSET", 58, F_LABEL, offset=-100, value=100), 160, 74))
add((S("%", font=F_LABEL), 220, 74))
add((P.obj_ptr(27011, PIC["b_p1"], "OP_RATESRC"), 12, 108))
add((S("Elõírt:", font=F_SMALL), 58, 112))
add((N("OUT_BASE_RATE", 70, F_LABEL), 112, 110))
add((S("l/ha", font=F_SMALL), 186, 114))
add((S("Cél:", font=F_SMALL), 58, 132))
add((N("OUT_TGT_LPM", 70, F_LABEL, decimals=1, scale=0.1), 112, 130))
add((S("l/min", font=F_SMALL), 186, 134))
# jobb panel: sebesség, átfolyás, állapotjelzők
add((PIC["ic_speed"], 248, 10))
add((N("OUT_SPEED", 112, F_BIG, decimals=1, scale=0.1, h=36), 300, 12))
add((S("km/h", font=F_SMALL), 418, 30))
add((PIC["ic_flow"], 248, 58))
add((N("OUT_FLOW", 112, F_BIG, decimals=1, scale=0.1, h=36), 300, 62))
add((S("l/min", font=F_SMALL), 418, 80))
add((P.obj_ptr(27012, PIC["b_src_none"], "OP_SPDSRC"), 248, 108))
add((P.obj_ptr(27013, PIC["b_valve_closed"], "OP_VALVE"), 292, 108))
add((P.obj_ptr(27014, PIC["b_sec_manual"], "OP_SECAUTO"), 336, 108))
add((P.obj_ptr(27015, PIC["b_ok"], "OP_ALARM"), 380, 108))
add((P.obj_ptr(27016, NULL, "OP_SIM"), 424, 108))
# középső sáv: fúvókaszínek (bal), géprajz a géptípus szerint + tartályszint, tartály adatok (jobb)
# fúvókák: ISO színnel, a dolgozó (vagy amit a gép választana) alatt csepp és vastag keret
ISO_RGB = [(255, 128, 0), (0, 170, 0), (255, 225, 0), (175, 120, 220), (0, 90, 255), (150, 40, 50), (225, 0, 0),
           (140, 80, 20), (128, 128, 128), (255, 255, 255), (130, 200, 255)]
ISO_SHORT = ["01", "015", "02", "025", "03", "035", "04", "05", "06", "08", "10"]
# a fúvókaválasztó lista: 11 ISO, utána a TeeJet CP4916 lapkák (sötétszürke korong „CP” felirattal)
CP_RGB = (60, 60, 60)
ISO_COLOUR = [nearest256(c) for c in ISO_RGB] + [nearest256(CP_RGB)] * len(pd.CP4916)   # VT 256 színű index
NOZ_SHORT = ISO_SHORT + [f"CP {n}" for n, _q in pd.CP4916]
F_SMALL_W = P.font(P.new_id(23010), WHITE, 2, "F_SMALL_W")
L_THICK = P.line_attr(24003, BLACK, 3, "L_THICK")
FL_NONE = P.fill_attr(25004, WHITE, "FL_NONE", ftype=0)
NCHIP_W, NCHIP_X0, NCHIP_Y = 30, 12, 174
FL_NCHIP, CONT_NCHIP, CONT_NCHIP_ON, CONT_NCHIP_CP = [], [], [], []
add((S("FÚVÓKA", font=F_SMALL), 12, 160))
for i in range(4):
    fl = P.fill_attr(P.new_id(25070), ISO_COLOUR[4], f"FL_NCHIP{i + 1}")
    on = P.container(P.new_id(3170), 36, 66, [(R(36, 46, FL_NONE, L_THICK, 0), 0, 0), (PIC["m_drop"], 8, 44)],
                     hidden=True, name=f"CONT_NCHIP_ON{i + 1}")
    cp = P.container(P.new_id(3170), 24, 14, [(S("CP", 24, 14, F_SMALL_W, align=1), 0, 0)], hidden=True,
                     name=f"CONT_NCHIP_CP{i + 1}")
    c = P.container(P.new_id(3170), 38, 86, [(on, 0, 18), (S("ABCD"[i], 16, 16, F_SMALL, align=1), 10, 0),
                                              (R(NCHIP_W, 40, fl, L_BLACK, 0), 3, 21), (cp, 6, 34)],
                    hidden=i > 0, name=f"CONT_NCHIP{i + 1}")
    CONT_NCHIP_CP.append(cp)
    FL_NCHIP.append(fl)
    CONT_NCHIP.append(c)
    CONT_NCHIP_ON.append(on)
    add((c, NCHIP_X0 + i * 40, NCHIP_Y))
MACH_ICONS = ["machine/m_sp_front", "machine/m_sp_rear", "machine/m_mounted", "machine/m_trailed"]   # = machine_type
MACH_PX = 132
TANK_X, TANK_Y = 178, 160
MACH_PIC = [P.svg_picture(P.new_id(30700), ic, MACH_PX, SILVER, "PIC_" + ic.split("/")[-1].upper()) for ic in MACH_ICONS]
add((P.obj_ptr(P.new_id(27100), MACH_PIC[2], "OP_MACHINE"), TANK_X, TANK_Y))
_k = MACH_PX / 128.0
_tx, _ty, _tw, _th = (round(v * _k) for v in (34, 32, 60, 74))   # = esc_icons.TANK_IN
add((R(_tw, _th, FL_WHITE, L_BLACK, 0x0F), TANK_X + _tx, TANK_Y + _ty))
add((P.bar(18000, _tw, _th, BLUE, 100, 0, False, "BAR_TANK"), TANK_X + _tx, TANK_Y + _ty))
add((N("OUT_TANK", 104, F_VALUE), 318, 180))
add((S("l", font=F_LABEL), 424, 184))
add((N("OUT_TANK_PCT", 64, F_LABEL), 318, 212))
add((S("%", font=F_LABEL), 386, 212))
add((N("OUT_REMAIN_HA", 80, F_LABEL, decimals=2, scale=0.01), 318, 240))
add((S("ha marad", font=F_SMALL), 402, 244))
add((N("OUT_REMAIN_KM", 80, F_LABEL, decimals=2, scale=0.01), 318, 262))
add((S("km marad", font=F_SMALL), 402, 266))
# szórókeret-sáv: szakaszok (futásidőben pozicionálva)
BOOM_X0, BOOM_W, BOOM_Y, SEC_Y, SEC_H, DROP_Y = 6, 468, 296, 306, 28, 338
add((R(BOOM_W, 4, FL_BLACK, L_BLACK, 0x0F), BOOM_X0, BOOM_Y))
SEC_CONT, SEC_RECT, SEC_NUM, DROP_CONT = [], [], [], []
default_w = BOOM_W // 3
for i in range(pd.MAX_SECTIONS):
    # A konténer fixen a teljes szórókeretet fedi; futásidőben a benne lévő téglalapot és számot
    # mozgatjuk (change child position), így semmi sem lóg ki a maszkból.
    r = R(default_w - 4, SEC_H, FL_SEC[i], L_BLACK, 0, f"RECT_SEC{i + 1}")
    num = N(f"OUT_SECNUM{i + 1}", 26, F_SMALL, value=i + 1, align=0)
    x_rel = 2 + (i % 3) * default_w
    c = P.container(3000 + i, BOOM_W, SEC_H, [(r, x_rel, 0), (num, x_rel + 4, 7)], hidden=i >= 3,
                    name=f"CONT_SEC{i + 1}")
    SEC_CONT.append(c)
    SEC_RECT.append(r)
    SEC_NUM.append(num)
    d = P.container(3020 + i, 20, 24, [(PIC["m_drop"], 0, 0)], hidden=True, name=f"CONT_DROP{i + 1}")
    DROP_CONT.append(d)
for i in range(pd.MAX_SECTIONS):
    add((SEC_CONT[i], BOOM_X0, SEC_Y))
    add((DROP_CONT[i], BOOM_X0 + (i % 3) * default_w + default_w // 2 - 10, DROP_Y))
# szélszóró fúvókák a keret két végén: engedélyezve csak körvonal, szóráskor kitöltve
EDGE_PIC = {k: P.svg_picture(P.new_id(30700), f"main/edge_{k}", 24, SILVER, f"PIC_EDGE_{k.upper()}")
            for k in ("l_on", "l_off", "r_on", "r_off")}
OP_EDGE_L = P.obj_ptr(P.new_id(27100), EDGE_PIC["l_off"], "OP_EDGE_L")
OP_EDGE_R = P.obj_ptr(P.new_id(27100), EDGE_PIC["r_off"], "OP_EDGE_R")
CONT_EDGE_L = P.container(3090, 24, 24, [(OP_EDGE_L, 0, 0)], hidden=True, name="CONT_EDGE_L")
CONT_EDGE_R = P.container(3091, 24, 24, [(OP_EDGE_R, 0, 0)], hidden=True, name="CONT_EDGE_R")
add((CONT_EDGE_L, 0, DROP_Y))
add((CONT_EDGE_R, MASK - 24, DROP_Y))
# alsó állapotsor (a munkaszélességet és a fúvókát a rajz mutatja)
add((R(472, 86), 4, 382))
add((P.obj_ptr(27018, MSG["master_off"], "OP_MSG"), 12, 390))
# munkakapcsoló (kapcsolójel: zárt zöld = munkában, nyitott = kiemelve / nincs munkában); csak ha be van állítva.
# Saját ID-k (30790-, 27340): a többi objektum azonosítója nem tolódik.
PIC_WORK_ON = P.svg_picture(30790, "status/work_on", 52, WHITE, "PIC_WORK_ON")
PIC_WORK_OFF = P.svg_picture(30791, "status/work_off", 52, WHITE, "PIC_WORK_OFF")
add((P.obj_ptr(27340, NULL, "OP_WORK"), 416, 410))
add((S("Nyomás:", font=F_SMALL), 12, 428))
add((N("OUT_PRESSURE", 60, F_LABEL, decimals=1, scale=0.1), 76, 424))
add((S("bar", font=F_SMALL), 138, 428))
add((P.obj_ptr(27019, STR_P_THEORY, "OP_PSRC"), 172, 428))
add((S("Szabályzás:", font=F_SMALL), 12, 452))
add((N("OUT_PWM", 50, F_LABEL), 104, 448))
add((S("%", font=F_SMALL), 158, 452))
add((S("Eltérés:", font=F_SMALL), 196, 452))
add((N("OUT_ERR", 54, F_LABEL, offset=-1000, value=1000), 262, 448))
add((S("%", font=F_SMALL), 320, 452))
DM_MAIN = P.data_mask(1000, SK_MAIN, main_kids, name="DM_MAIN")

# ================================================================== SZAKASZOK (1010)
sec_kids = title_bar("SZAKASZOK")
SECROW = []
SECROWS_PER_COL = (pd.MAX_SECTIONS + 1) // 2
for i in range(pd.MAX_SECTIONS):
    col, row = i // SECROWS_PER_COL, i % SECROWS_PER_COL
    kids = [(S(f"{i + 1}.", 36, 26, F_VALUE), 0, 2),
            (R(60, 24, FL_SEC[i], L_BLACK), 40, 2),
            (N(f"OUT_SECW{i + 1}", 76, F_VALUE, decimals=2, scale=0.01), 104, 0),
            (S("m", font=F_SMALL), 184, 10)]
    c = P.container(3040 + i, 228, 30, kids, hidden=i >= 3, name=f"CONT_SECROW{i + 1}")
    SECROW.append(c)
    sec_kids.append((c, 10 + col * 236, 48 + row * 31))
assert 48 + SECROWS_PER_COL * 31 <= 300
sec_kids += [
    (R(472, 120), 4, 300),
    (S("Bekapcsolt szélesség:", font=F_LABEL), 12, 312), (N("OUT_ACTW2", 90, F_VALUE, decimals=2, scale=0.01), 270, 308),
    (S("m", font=F_LABEL), 364, 312),
    (S("Szakaszolás:", font=F_LABEL), 12, 344), (P.obj_ptr(27020, NULL, "OP_SECMODE"), 270, 344),
    (S("Automatikus (TC-SEC):", font=F_LABEL), 12, 376), (P.obj_ptr(27021, STR_NO, "OP_SECAUTO_TXT"), 270, 376),
    (S("Szürke: ki   Kék: permetez   Piros: zárva", font=F_SMALL), 12, 432),
]
STR_BYPASS = S("Bypass", 160, 22, F_LABEL, name="STR_BYPASS")
STR_DYNAMIC = S("Dinamikus", 160, 22, F_LABEL, name="STR_DYNAMIC")
P.objs[27020].body = pack("<H", STR_BYPASS)
P.objs[27020].meta["value"] = STR_BYPASS
DM_SECTIONS = P.data_mask(1010, SK_SECTIONS[2], sec_kids, name="DM_SECTIONS")

# ================================================================== SZÁMLÁLÓK (1020)
info = title_bar("SZÁMLÁLÓK")
info += [(S("NAPI", 140, 26, F_VALUE, align=2), 200, 50), (S("ÖSSZES", 140, 26, F_VALUE, align=2), 330, 50)]
rows = [("Terület", "ha", "AREA", 2), ("Kijuttatva", "l", "VOL", 0), ("Megtett út", "km", "DIST", 2),
        ("Munkaidõ", "óra", "TIME", 1)]
for r_i, (lab, unit, key, dec) in enumerate(rows):
    y = 90 + r_i * 44
    info += [(S(lab, font=F_LABEL), 10, y + 4), (S(unit, font=F_SMALL), 148, y + 8),
             (N(f"OUT_DAY_{key}", 120, F_VALUE, decimals=dec, scale=10 ** -dec), 210, y),
             (N(f"OUT_TOT_{key}", 130, F_VALUE, decimals=dec, scale=10 ** -dec), 340, y)]
info += [(R(472, 2, FL_BLACK, L_BLACK, 0x0F), 4, 268),
         (S("Tartály", font=F_LABEL), 10, 284), (N("OUT_TANK3", 120, F_VALUE), 210, 280), (S("l", font=F_LABEL), 336, 284),
         (S("Maradék terület", font=F_LABEL), 10, 324), (N("OUT_REMAIN_HA2", 120, F_VALUE, decimals=2, scale=0.01), 210, 320),
         (S("ha", font=F_LABEL), 336, 324),
         (S("Maradék út", font=F_LABEL), 10, 364), (N("OUT_REMAIN_KM2", 120, F_VALUE, decimals=2, scale=0.01), 210, 360),
         (S("km", font=F_LABEL), 336, 364),
         (S("A napi számláló a NAPI 0 gombbal törölhetõ.", font=F_SMALL), 10, 440)]
DM_INFO = P.data_mask(1020, SK_INFO, info, name="DM_INFO")

# ================================================================== MENÜ (1030) – a beállítások csoportjai
# 3 oszlopos rács, ESC ikon fölül, felirat alul. Egy oldalas csoport közvetlenül az oldalt nyitja,
# több oldalasnál a csoport almenüje jön (DM_GROUP_…). Minden beállítás pontosan egy helyen van.
menu = title_bar("BEÁLLÍTÁSOK")
GBTN = {}
MB_W, MB_H, MB_GAP = 152, 128, 6
assert len(pd.VT_GROUPS) <= 9
for i, (gid, label, icon, _pages) in enumerate(pd.VT_GROUPS):
    col, row = i % 3, i // 3
    lab = S(label, MB_W - 8, 16, F_SMALL, align=1)
    b = P.button(6000 + i, MB_W, MB_H, 100 + i, [(btn_pic(icon, 64), (MB_W - 64) // 2, 14), (lab, 4, 98)],
                 name="BTN_GR_" + gid.upper())
    GBTN[gid] = b
    menu.append((b, 6 + col * (MB_W + MB_GAP), 46 + row * (MB_H + 8)))
DM_MENU = P.data_mask(1030, SK_MENU, menu, name="DM_MENU")

PAGE_DESC = {"io": "Kimenetek, bemenetek, áramok, I2C bõvítõk", "sim": "Szimulált átfolyás, sebesség, kerék",
             "noz_unit": "Szórótest, kézi / automata váltás, diagram"}
for _pid, _ in pd.VT_PAGES:
    _labels = [p.vt_label for p in pd.P if p.vt_page == _pid]
    if _pid in ("sections_w", "sections_x"):
        _labels = [_labels[0].split()[0] + " 1 ... " + str(pd.MAX_SECTIONS)]
    elif _pid == "combos":
        _labels = ["A, B, C, D és együttes mûködésük engedélyezése"]
    PAGE_DESC.setdefault(_pid, ", ".join(_labels[:4]))
PBTN = {}   # oldal → érintőgomb a csoport almenüjében
GROUP_MASK = {}
for gi, (gid, label, icon, pages) in enumerate(pd.VT_GROUPS):
    if len(pages) < 2:
        continue
    kids = title_bar(label.upper())
    bh = min(120, (MASK - 52) // len(pages) - 8)
    for k, pid in enumerate(pages):
        desc = PAGE_DESC.get(pid, "")
        if len(desc) > 44:
            desc = desc[:43] + "…"
        b = P.button(6200 + gi * 4 + k, MASK - 12, bh, 120 + gi * 4 + k,
                     [(btn_pic(pd.PAGE_ICON[pid], 64), 12, (bh - 64) // 2),
                      (S(pd.PAGE_LABEL[pid], 360, 22, F_VALUE), 92, bh // 2 - 26),
                      (S(desc, 370, 16, F_SMALL), 92, bh // 2 + 6)], name="BTN_PG_" + pid.upper())
        PBTN[pid] = b
        kids.append((b, 6, 48 + k * (bh + 8)))
    GROUP_MASK[gid] = P.data_mask(1090 + gi, SK_GROUP[gid], kids, name="DM_GR_" + gid.upper())

# ================================================================== TARTÁLY TÖLTÉS (1060)
tank_kids = title_bar("TARTÁLY")
tank_kids += [
    (S("Tartályszint", font=F_LABEL), 12, 64), (N("OUT_TANK2", 150, F_BIG, h=36), 220, 56), (S("l", font=F_LABEL), 380, 64),
    (S("Tartály mérete", font=F_LABEL), 12, 112), (N("OUT_TANK_SIZE", 150, F_VALUE), 220, 108), (S("l", font=F_LABEL), 380, 112),
    (P.bar(18001, 440, 40, BLUE, 100, 0, True, "BAR_TANK2"), 20, 156),
    (S("Új tartályszint", font=F_LABEL), 12, 236),
]
TANK_NEW_ROW_Y = 230
tank_kids += [
    (S("Teli tartály: tele gomb, kiürült: üres gomb.", font=F_SMALL), 12, 300),
    (S("Részleges töltésnél írd be az új szintet.", font=F_SMALL), 12, 320),
]

# ================================================================== FÚVÓKÁK (1061) – a fúvóka egység
# Sematikus szórótest (egyes / tandem / quattro): fúvókánként ISO szín és méret, a dolgozó alatt csepp,
# „AUTO” = részt vesz az automata váltásban. Softkey: A–D (kézi), Automata, Csepp −/+, Diagram, Beállítás.
nu = title_bar("FÚVÓKÁK")
NU_X0, NU_COL, NU_Y = 40, 104, 92
nu += [(R(4 * NU_COL - 24, 16, FL_SILVER, L_BLACK2, 0), NU_X0 - 6, NU_Y - 30)]   # a szórótest (cső)
FL_NU, CONT_NU, CONT_NU_DROP, CONT_NU_AUTO, OP_NU_ISO = [], [], [], [], []
STR_ISO = [S(t, 76, 22, F_LABEL, align=1, name=f"STR_ISO{k}") for k, t in enumerate(NOZ_SHORT)]
CONT_NU_CP = []
for i in range(4):
    fl = P.fill_attr(P.new_id(25070), ISO_COLOUR[4], f"FL_NU{i + 1}")
    drop = P.container(P.new_id(3170), 40, 30, [(PIC["m_drop"], 10, 2)], hidden=True, name=f"CONT_NU_DROP{i + 1}")
    auto = P.container(P.new_id(3170), 80, 20, [(S("AUTO", 80, 18, F_SMALL, align=1), 0, 0)], hidden=True,
                       name=f"CONT_NU_AUTO{i + 1}")
    iso = P.obj_ptr(P.new_id(27100), STR_ISO[4], f"OP_NU_ISO{i + 1}")
    cpl = P.container(P.new_id(3170), 40, 20, [(S("CP", 40, 20, F_LABEL_W, align=1), 0, 0)], hidden=True,
                      name=f"CONT_NU_CP{i + 1}")
    CONT_NU_CP.append(cpl)
    kids = [(R(8, 16, FL_BLACK, L_BLACK, 0), 36, 0),                    # tartócsonk
            (S("ABCD"[i], 40, 26, F_VALUE, align=1), 20, 18),
            (R(56, 64, fl, L_BLACK2, 0), 12, 46),                       # fúvóka, ISO színnel / lapka: sötét
            (cpl, 20, 68), (iso, 2, 114), (drop, 20, 138), (auto, 0, 170)]
    c = P.container(P.new_id(3170), 80, 192, kids, hidden=i > 0, name=f"CONT_NU{i + 1}")
    FL_NU.append(fl)
    CONT_NU.append(c)
    CONT_NU_DROP.append(drop)
    CONT_NU_AUTO.append(auto)
    OP_NU_ISO.append(iso)
    nu.append((c, NU_X0 + i * NU_COL - 12, NU_Y - 14))
nu += [(R(472, 168), 4, 300),
       (S("Aktív:", font=F_LABEL), 12, 312), (P.obj_ptr(27023, STR_COMBO[1], "OP_NOZ_ACTIVE"), 92, 312),
       (S("Mód:", font=F_LABEL), 240, 312), (P.obj_ptr(27024, STR_AUTO, "OP_NOZ_MODE"), 300, 312),
       (S("Nyomás:", font=F_LABEL), 12, 344), (N("OUT_NOZ_PRESS", 64, F_LABEL, decimals=1, scale=0.1), 104, 344),
       (S("bar", font=F_SMALL), 172, 348),
       (S("Elõírt:", font=F_LABEL), 240, 344), (N("OUT_NOZ_RATE", 64, F_LABEL), 326, 344),
       (S("l/ha", font=F_SMALL), 394, 348),
       (S("Csepp / fedés:", font=F_LABEL), 12, 380), (N("OUT_NOZ_DROPLET", 24, F_VALUE, value=3, align=0), 184, 376),
       (S("1 = nagy csepp (korai váltás)", font=F_SMALL), 12, 414),
       (S("6 = nagy fedés (késõi váltás)", font=F_SMALL), 12, 434),
       (S("Csepp -/+ gombbal léptethetõ.", font=F_SMALL), 250, 414)]
DM_NOZZLES = P.data_mask(1061, SK_NOZ, nu, name="DM_NOZZLES")

# ================================================================== FÚVÓKAVÁLTÁS – DIAGRAM (1062)
# Melyik fúvóka(kombináció) milyen sebességnél dolgozik az aktuális l/ha-nál: világos sáv = a teljes
# munkanyomás-tartomány, sötét sáv = ahol ténylegesen ez a kombináció aktív (a cseppméret-csúszka szerinti
# váltási pontokkal), függőleges vonal = a mostani sebesség. Innen nyílik a tiltott kombinációk menüje.
NOZ_X0, NOZ_W, NOZ_Y0, NOZ_ROW_H, NOZ_VMAX = 72, 396, 136, 20, 40
noz_kids = title_bar("FÚVÓKAVÁLTÁS – DIAGRAM")
noz_kids += [
    (S("Aktív:", font=F_LABEL), 12, 50), (P.obj_ptr(P.new_id(27100), STR_COMBO[1], "OP_NOZ_ACTIVE2"), 92, 50),
    (S("Elõírt:", font=F_LABEL), 230, 50), (N("OUT_NOZ_RATE2", 64, F_LABEL), 316, 50), (S("l/ha", font=F_SMALL), 384, 54),
    (S("Csepp / fedés:", font=F_LABEL), 12, 80), (N("OUT_NOZ_DROPLET2", 24, F_VALUE, value=3, align=0), 184, 76),
    (S("(1 nagy csepp ... 6 fedés)", font=F_SMALL), 230, 84),
]
NOZ_ROWS, NOZ_RNG, NOZ_ACT, NOZ_NAME, FL_NOZ = [], [], [], [], []
for i in range(15):
    rng = R(40, NOZ_ROW_H - 6, FL_SILVER, L_BLACK, 0, f"RECT_NOZRNG{i + 1}")
    fl = P.fill_attr(25050 + i, NAVY, f"FL_NOZ{i + 1}")
    act = R(20, NOZ_ROW_H - 6, fl, L_BLACK, 0, f"RECT_NOZACT{i + 1}")
    nm = P.obj_ptr(27070 + i, STR_COMBO_S[1], f"OP_NOZROW{i + 1}")
    c = P.container(3140 + i, MASK - 8, NOZ_ROW_H, [(nm, 0, 3), (rng, NOZ_X0 - 4, 3), (act, NOZ_X0 + 10, 3)],
                    hidden=True, name=f"CONT_NOZROW{i + 1}")
    NOZ_ROWS.append(c)
    NOZ_RNG.append(rng)
    NOZ_ACT.append(act)
    NOZ_NAME.append(nm)
    FL_NOZ.append(fl)
    noz_kids.append((c, 4, NOZ_Y0 + i * NOZ_ROW_H))
_axis_y = NOZ_Y0 + 15 * NOZ_ROW_H + 2
noz_kids.append((R(NOZ_W, 2, FL_BLACK, L_BLACK, 0x0F), NOZ_X0, _axis_y))
for v in range(0, NOZ_VMAX + 1, 10):
    x = NOZ_X0 + v * NOZ_W // NOZ_VMAX
    noz_kids.append((R(2, 6, FL_BLACK, L_BLACK, 0x0F), min(x, NOZ_X0 + NOZ_W - 2), _axis_y))
    noz_kids.append((S(str(v), 28, 14, F_SMALL, align=1), max(0, x - 14), _axis_y + 6))
noz_kids.append((S("km/h", font=F_SMALL), 12, _axis_y + 6))
NOZ_MARK = P.container(3160, 4, 15 * NOZ_ROW_H, [(R(3, 15 * NOZ_ROW_H, P.fill_attr(P.new_id(25070), RED, "FL_NOZ_MARK"),
                                                   L_BLACK, 0x0F), 0, 0)], hidden=True, name="CONT_NOZ_MARK")
noz_kids.append((NOZ_MARK, NOZ_X0, NOZ_Y0))
assert _axis_y + 22 <= MASK
DM_NOZDIAG = P.data_mask(1062, SK_NOZDIAG, noz_kids, name="DM_NOZDIAG")

# ================================================================== DIAGNOSZTIKA – nyers I/O (1080)
diag = title_bar("DIAGNOSZTIKA (I/O)")
diag += [(S("Szelepkimenetek (PCA9685, bõvítõkkel 32):", font=F_LABEL), 8, 44)]
FL_OUT = [P.fill_attr(P.new_id(25100), WHITE, f"FL_OUT{i + 1}") for i in range(pd.MAX_OUTPUTS)]   # szelepkimenetek


def out_cells(first):
    cells = []
    for k in range(8):
        x = 8 + k * 58
        cells += [(R(50, 28, FL_OUT[first + k], L_BLACK, 0, f"RECT_OUT{first + k + 1}"), x, 0),
                  (N(f"OUT_DIAG_OUTNUM{first + k + 1}", 26, F_LABEL, value=first + k + 1, align=0), x + 4, 5)]
    return cells


for c, x, yy in out_cells(0):
    diag.append((c, x, 66 + yy))
CONT_DIAG_EXT = []   # a bővítők kimenetei (9–16, 17–24, 25–32), soronként rejthető
for e in range(1, pd.MAX_OUTPUTS // 8):
    ce = P.container(3093 if e == 1 else P.new_id(3170), MASK, 30, out_cells(8 * e), hidden=True,
                     name="CONT_DIAG_EXT" if e == 1 else f"CONT_DIAG_EXT{e}")
    CONT_DIAG_EXT.append(ce)
    diag.append((ce, 0, 66 + e * 31))
DIAG_ROWS = [  # (felirat, objektum, egység, x)
    ("Kimenetek engedélyezve", lambda: P.obj_ptr(27063, STR_NO, "OP_D_EN"), "", 226),
    ("I/O bõvítõk (I2C)", lambda: P.obj_ptr(27064, STR_IO_NONE, "OP_D_IO"), "", 226),
    ("H-híd IN1 / IN2 (%)", lambda: N("OUT_D_IN1", 90, F_VALUE_N, decimals=1, scale=0.1), "", 220),
    ("Átfolyás Hz / impulzus", lambda: N("OUT_D_FLOWHZ", 90, F_VALUE_N, decimals=1, scale=0.1), "", 220),
    ("Kerék Hz / impulzus", lambda: N("OUT_D_WHEELHZ", 90, F_VALUE_N, decimals=1, scale=0.1), "", 220),
    ("AIN0 / AIN1 (V)", lambda: N("OUT_D_AIN0", 90, F_VALUE_N, decimals=2, scale=0.01), "", 220),
    ("AIN2 / AIN3 (V)", lambda: N("OUT_D_AIN2", 90, F_VALUE_N, decimals=2, scale=0.01), "", 220),
    ("Nyomás mért / elm. (bar)", lambda: N("OUT_D_PMEAS", 90, F_VALUE_N, decimals=1, scale=0.1), "", 220),
    ("Áram szakasz / motor (A)", lambda: N("OUT_D_ISEC", 90, F_VALUE_N, decimals=1, scale=0.1), "", 220),
    ("AgOpenGPS / szakaszok", lambda: P.obj_ptr(27065, STR_NO, "OP_D_AOG"), "", 226),
]
SECOND = {"OUT_D_IN1": ("OUT_D_IN2", 1, 0.1), "OUT_D_FLOWHZ": ("OUT_D_FLOWTOT", 0, 1),
          "OUT_D_WHEELHZ": ("OUT_D_WHEELTOT", 0, 1), "OUT_D_AIN0": ("OUT_D_AIN1", 2, 0.01),
          "OUT_D_AIN2": ("OUT_D_AIN3", 2, 0.01), "OUT_D_PMEAS": ("OUT_D_PTHEORY", 1, 0.1),
          "OUT_D_ISEC": ("OUT_D_IDRV", 1, 0.1)}
y = 66 + (pd.MAX_OUTPUTS // 8) * 31 + 2
for label, mk, unit, x in DIAG_ROWS:
    obj = mk()
    diag += [(S(label, 210, 16, F_SMALL), 8, y + 8), (obj, x, y + (4 if x == 226 else 0))]
    nm = next((k for k, v in P.names.items() if v == obj), "")
    if nm in SECOND:
        n2, dec, sc = SECOND[nm]
        diag.append((N(n2, 140, F_VALUE_N, decimals=dec, scale=sc), 326, y))
    if nm == "OP_D_AOG":
        diag.append((N("OUT_D_AOGSEC", 140, F_VALUE_N), 326, y))
    y += 28
assert y <= MASK, y
DM_DIAG = P.data_mask(1080, SK_BACK, diag, name="DM_DIAG")

# ================================================================== BEÁLLÍTÓOLDALAK (1040+)
VT_OPTION_SHORT = {
    "reg_type": ("Motoros", "Arányos"),
    "speed_src": ("Kerék", "ISOBUS", "ISOBUS+kerék", "Szimulált", "AgOpenGPS"),
    "press_src": ("Elméleti", "Szenzor"),
    "nozzle_iso": ("01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna", "04 piros", "05 barna",
                   "06 szürke", "08 fehér", "10 v.kék"),
    "main_out": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "noz_out_a": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "noz_out_b": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "noz_out_c": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "noz_out_d": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "edge_l_out": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "edge_r_out": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "light_out": ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, pd.MAX_OUTPUTS + 1)),
    "machine_type": ("Önj. elöl", "Önj. hátul", "Függesztett", "Vontatott"),
    "sec_keys": ("Automatikus", "Egyenként", "Léptetõ"),
    "noz_iso_b": ("01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna", "04 piros", "05 barna",
                  "06 szürke", "08 fehér", "10 v.kék") + tuple(f"CP4916-{n}" for n, _q in pd.CP4916),
    "section_ctrl": ("Szakaszszelep", "Tartókkal"),
    "circulation": ("Van", "Nincs"),
    "work_sw": ("Nincs", "NO (zár)", "NC (bont)"),
    "main_mode": ("Polaritásv.", "Kivezérlés"),
    "io_ext": ("Nincs (8)", "1 db (16)", "2 db (24)", "3 db (32)"),
    "holder_type": ("Egyes", "Tandem", "Quattro"),
    "noz_mode": ("Automata", "Kézi"),
    "valve_wiring": ("Kétvezetékes", "Egyvezetékes", "Háromvezetékes"),
    "edge_l_mode": ("Nincs", "Önálló", "Szakasszal"),
    "edge_r_mode": ("Nincs", "Önálló", "Szakasszal"),
    "sec_src": ("TC", "AgOpenGPS"),
    "isobus_speed_pref": ("Automatikus", "Föld/radar", "Trakt. kerék", "Gép választ.", "NMEA GPS"),
    "machine_type": ("Önjáró elöl", "Önjáró hátul", "Függesztett", "Vontatott"),
    "section_mode": ("Bypass", "Dinamikus"),
    "rate_preset": ("1. érték", "2. érték", "3. érték"),
}
VT_OPTION_SHORT["noz_iso_c"] = VT_OPTION_SHORT["noz_iso_d"] = VT_OPTION_SHORT["nozzle_iso"] = VT_OPTION_SHORT["noz_iso_b"]


def raw_scale(step, vmin, vmax):
    """Mérnöki érték ↔ VT nyers érték: kijelzett = (nyers + offset) × skála."""
    offset = round(vmin / step) if vmin < 0 else 0
    return step, offset, round(vmax / step) - offset, round(vmin / step) - offset


ROW_X_LABEL, ROW_X_INPUT, ROW_W_INPUT, ROW_X_UNIT = 8, 262, 150, 418
CUSTOM_INPUTS = {}  # név → (id, step, min, max, decimals)


def input_number(ident, step, vmin, vmax, decimals, value, h, name=None):
    scale, offset, rmax, rmin = raw_scale(step, vmin, vmax)
    raw = round(value / step) - offset
    font = F_INPUT if h >= 30 else F_INPUT_S
    return P.in_num(ident, ROW_W_INPUT, h, font, max(rmin, min(rmax, raw)), rmin, rmax, scale, offset, decimals,
                    name=name)


LIST_STR: dict = {}   # a választólisták elemei közösek (pl. „N. kimenet” 7 paraméternél)


def param_row(p: pd.Param, index: int, h: int):
    ident = VT_INPUT_BASE + index
    kids = [(S(p.vt_label, 252, h - 4, F_LABEL), ROW_X_LABEL, (h - 20) // 2)]
    if p.kind in ("enum", "bool"):
        opts = VT_OPTION_SHORT.get(p.key, p.options)
        items = [LIST_STR.setdefault((o, h), S(o, ROW_W_INPUT, h - 6, F_INPUT_S)) for o in opts]
        P.in_list(ident, ROW_W_INPUT, h - 6, items, int(p.default))
    else:
        input_number(ident, p.step, p.min, p.max, p.decimals, float(p.default), h - 6)
    kids.append((ident, ROW_X_INPUT, 3))
    if p.unit:
        kids.append((S(p.unit, 60, 16, F_SMALL), ROW_X_UNIT, (h - 12) // 2))
    return kids


def custom_row(label, name, step, vmin, vmax, decimals, unit, h, value=0.0):
    ident = P.new_id(9500)
    CUSTOM_INPUTS[name] = (ident, step, vmin, vmax, decimals)
    input_number(ident, step, vmin, vmax, decimals, value, h - 6, name=name)
    kids = [(S(label, 252, h - 4, F_LABEL), ROW_X_LABEL, (h - 20) // 2), (ident, ROW_X_INPUT, 3)]
    if unit:
        kids.append((S(unit, 60, 16, F_SMALL), ROW_X_UNIT, (h - 12) // 2))
    return kids


def output_row(label, child, unit, h, x=ROW_X_INPUT):
    kids = [(S(label, 252, h - 4, F_LABEL), ROW_X_LABEL, (h - 20) // 2), (child, x, (h - 28) // 2 + 2)]
    if unit:
        kids.append((S(unit, 60, 16, F_SMALL), ROW_X_UNIT, (h - 12) // 2))
    return kids


def section_heading(text, h):
    return [(R(MASK - 8, h - 8, FL_SILVER, L_NAVY2, 0x07), 4, 4), (S(text, 400, 20, F_LABEL), 10, (h - 18) // 2)]


PAGE_MASK = {}
PAGE_SK = {"sections_w": SK_SECW, "flow_cal": SK_FCAL, "speed": SK_WCAL, "pressure": SK_PRESS}
param_index = {p.key: i for i, p in enumerate(pd.P)}
SECW_ROWS = []
SECX_ROWS = []
# Gépfüggő sorok: konténerben, a VtUi elrejti, ami az adott gépen nem értelmezett (pl. tandemnél a C/D fúvóka).
HIDE_KEYS = (["section_ctrl", "work_sw_tc", "cp_p_min", "cp_p_max", "noz_iso_b", "noz_iso_c", "noz_iso_d", "noz_auto_a", "noz_auto_b", "noz_auto_c", "noz_auto_d",
              "noz_max", "noz_overlap_ms", "noz_out_a", "noz_out_b", "noz_out_c", "noz_out_d", "edge_l_sec",
              "edge_l_out", "edge_r_sec", "edge_r_out"] + [f"comb{i}" for i in range(1, 16)])
HIDE_ROWS = {}   # kulcs → konténer

for page_no, (pid, title) in enumerate(pd.VT_PAGES):
    params = [p for p in pd.P if p.vt_page == pid]
    extra = []   # (sor-gyártó függvény) a paraméterek után
    if pid == "machine":
        extra = [lambda h: output_row("Szakaszok összege", N("OUT_SECSUM", ROW_W_INPUT, F_VALUE_N, decimals=2,
                                                                  scale=0.01), "m", h),
                 lambda h: output_row("Ellenõrzés", P.obj_ptr(27030, STR_OK, "OP_SECSUM_OK"), "", h)]
    elif pid == "speed":
        extra = [lambda h: output_row("Aktuális sebesség", N("OUT_SPEED2", ROW_W_INPUT, F_VALUE_N, decimals=1,
                                                                  scale=0.1), "km/h", h),
                 lambda h: section_heading("KERÉKKALIBRÁLÁS (100 m)", h),
                 lambda h: custom_row("Mért távolság", "VT_IN_WCAL_DIST", 1, 10, 1000, 0, "m", h, 100),
                 lambda h: custom_row("Számolt impulzus", "VT_IN_WCAL_PULSES", 1, 0, 1000000, 0, "imp", h),
                 lambda h: output_row("Eredmény", N("OUT_WCAL_RES", ROW_W_INPUT, F_VALUE_N, decimals=1, scale=0.1),
                                      "imp/100m", h),
                 lambda h: output_row("Állapot", P.obj_ptr(27031, CAL_STATE[0], "OP_WCAL_STATE"), "", h, x=160)]
    elif pid == "flow_cal":
        extra = [lambda h: output_row("Átfolyás most", N("OUT_FLOW2", ROW_W_INPUT, F_VALUE_N, decimals=2, scale=0.01),
                                      "l/min", h),
                 lambda h: section_heading("KALIBRÁLÁS TARTÁLY-MÉRLEGELÉSSEL", h),
                 lambda h: output_row("Állapot", P.obj_ptr(27032, CAL_STATE[0], "OP_FCAL_STATE"), "", h, x=160),
                 lambda h: output_row("Számolt impulzus", N("OUT_FCAL_PULSES", ROW_W_INPUT, F_VALUE_N), "imp", h),
                 lambda h: custom_row("Tömeg elõtte", "VT_IN_CAL_BEFORE", 0.1, 0, 60000, 1, "kg", h),
                 lambda h: custom_row("Tömeg utána", "VT_IN_CAL_AFTER", 0.1, 0, 60000, 1, "kg", h),
                 lambda h: custom_row("vagy kijuttatott víz", "VT_IN_CAL_LITERS", 0.1, 0, 20000, 1, "l", h),
                 lambda h: output_row("Kijuttatott", N("OUT_FCAL_L", ROW_W_INPUT, F_VALUE_N, decimals=1, scale=0.1),
                                      "l", h),
                 lambda h: output_row("Eredmény", N("OUT_FCAL_PPL", ROW_W_INPUT, F_VALUE_N, decimals=2, scale=0.01),
                                      "imp/l", h)]
    elif pid == "geometry":
        extra = [lambda h: output_row("TC kapcsolat", P.obj_ptr(27033, STR_TC_OFF, "OP_TC_STATE"), "", h, x=200)]
    elif pid == "pressure":
        extra = [lambda h: output_row("Nyomás most", N("OUT_PRESS2", ROW_W_INPUT, F_VALUE_N, decimals=2, scale=0.01),
                                      "bar", h),
                 lambda h: output_row("Elméleti (fúvókából)", N("OUT_PTHEORY2", ROW_W_INPUT, F_VALUE_N, decimals=2,
                                                                 scale=0.01), "bar", h),
                 lambda h: output_row("Szenzor feszültség", N("OUT_PVOLT", ROW_W_INPUT, F_VALUE_N, decimals=2,
                                                              scale=0.01), "V", h)]
    elif pid == "aog":
        extra = [lambda h: output_row("Kapcsolat", P.obj_ptr(27036, STR_TC_DIS, "OP_AOG_STATE"), "", h, x=200),
                 lambda h: output_row("Szakaszok (AOG)", N("OUT_AOG_SECBITS", ROW_W_INPUT, F_VALUE_N), "bit", h),
                 lambda h: output_row("Sebesség (AOG)", N("OUT_AOG_SPEED", ROW_W_INPUT, F_VALUE_N, decimals=1,
                                                          scale=0.1), "km/h", h)]
    elif pid == "sim":
        extra = [lambda h: section_heading("SZÁMOLT KIMENETEK", h),
                 lambda h: output_row("Fõelzáró", P.obj_ptr(27034, STR_NO, "OP_DIAG_MAIN"), "", h),
                 lambda h: output_row("Szakasz kimenetek", N("OUT_DIAG_SECBITS", ROW_W_INPUT, F_VALUE_N), "bit", h),
                 lambda h: output_row("Szabályzó PWM", N("OUT_DIAG_PWM", ROW_W_INPUT, F_VALUE_N, decimals=1,
                                                         scale=0.1), "%", h),
                 lambda h: output_row("Szabályzó irány", P.obj_ptr(27035, STR_DIR_MORE, "OP_DIAG_DIR"), "", h),
                 lambda h: output_row("Szelep helyzet (becsült)", N("OUT_DIAG_POS", ROW_W_INPUT, F_VALUE_N), "%", h),
                 lambda h: output_row("Átfolyásmérõ", N("OUT_DIAG_FLOWHZ", ROW_W_INPUT, F_VALUE_N, decimals=1,
                                                        scale=0.1), "Hz", h),
                 lambda h: output_row("Kerékszenzor", N("OUT_DIAG_WHEELHZ", ROW_W_INPUT, F_VALUE_N, decimals=1,
                                                        scale=0.1), "Hz", h)]
    nrows = len(params) + len(extra)
    h = max(26, min(44, (MASK - 46) // max(1, nrows)))
    kids = title_bar(title)
    y = 44
    for p in params:
        row = param_row(p, param_index[p.key], h)
        if pid in ("sections_w", "sections_x"):
            base, rows_list, nm = (3060, SECW_ROWS, "CONT_SECW") if pid == "sections_w" else (3100, SECX_ROWS, "CONT_SECX")
            c = P.container(base + p.array_index, MASK, h, row, hidden=p.array_index >= 3,
                            name=f"{nm}{p.array_index + 1}")
            rows_list.append(c)
            kids.append((c, 0, y))
        elif p.key in HIDE_KEYS:
            c = P.container(P.new_id(3200), MASK, h, row, name="CONT_P_" + p.key.upper())
            HIDE_ROWS[p.key] = c
            kids.append((c, 0, y))
        else:
            kids += [(cid, x, y + yy) for cid, x, yy in row]
        y += h
    for fn in extra:
        kids += [(cid, x, y + yy) for cid, x, yy in fn(h)]
        y += h
    assert y <= MASK + 2, (pid, y)
    PAGE_MASK[pid] = P.data_mask(1040 + page_no, PAGE_SK.get(pid, SK_BACK), kids, name="DM_PAGE_" + pid.upper())

# ---------------------------------------------------------------- tartály töltés maszk (a beviteli sorral)
for cid, x, yy in custom_row("Új tartályszint", "VT_IN_TANK_NEW", 1, 0, 20000, 0, "l", 40):
    if P.objs[cid].type != T_OUTSTR:
        tank_kids.append((cid, x, TANK_NEW_ROW_Y + yy))
DM_TANK = P.data_mask(1060, SK_TANK, tank_kids, name="DM_TANK")

# ================================================================== RIASZTÁS (1100)
alarm_kids = [(PIC["al_alarm"], 192, 40),
              (P.obj_ptr(27040, STR_ALARM_BIG[0], "OP_ALARM_TEXT"), 20, 180),
              (S("Nyugtázás: pipa gomb", 440, 24, F_LABEL), 20, 300)]
DM_ALARM = P.alarm_mask(1100, SK_ALARM, alarm_kids, name="AM_ALARM")

# ================================================================== AUX-N (joystick / gombdoboz) funkciók
# A terminál „AUX hozzárendelés” menüjében ezek köthetők az AUX eszköz gombjaihoz. A firmware a lenyomásra
# az azonos softkey műveletét hajtja végre (src/app/aux_n.cpp); a "hold" funkciók a lenyomást, a nyomva
# tartást és az elengedést is megkapják (kézi módban a +/− a szabályzót mozgatja, amíg nyomva van).
AUX_FUNCS = [  # (név, ikon, softkey, nyomva tartásos)
    ("AUX_MASTER", "sk_master_on", "K_MASTER", False),
    ("AUX_RATE_PLUS", "sk_plus", "K_PLUS", True),
    ("AUX_RATE_MINUS", "sk_minus", "K_MINUS", True),
    ("AUX_L_CLOSE", "sk_l_close", "K_L_CLOSE", False),
    ("AUX_L_OPEN", "sk_l_open", "K_L_OPEN", False),
    ("AUX_R_OPEN", "sk_r_open", "K_R_OPEN", False),
    ("AUX_R_CLOSE", "sk_r_close", "K_R_CLOSE", False),
    ("AUX_SEC_AUTO", "sk_sec_auto", "K_SEC_AUTO", False),
    ("AUX_SEC_ALL", "sk_sec_all", "K_SEC_ALL", False),
    ("AUX_EDGE_L", "sk_edge_l_on", "K_EDGE_L", False),
    ("AUX_EDGE_R", "sk_edge_r_on", "K_EDGE_R", False),
    ("AUX_MODE", "sk_auto", "K_MODE", False),
    ("AUX_ACK", "sk_ack", "K_ACK", False),
] + [(f"AUX_SEC{i + 1}", f"sk_sec_{i + 1}", f"K_S{i + 1}", False) for i in range(pd.MAX_SECTIONS)] + [
    # a régiek után (a már elmentett AUX hozzárendelések azonosítói így nem tolódnak el)
    ("AUX_RATE_RESET", "sk_rate_reset", "K_RATE_RESET", False),
    ("AUX_NOZ_AUTO", "sk_noz_auto", "K_NOZ_AUTO", False),
    ("AUX_LIGHT", "sk_light_on", "K_LIGHT", False),
    ("AUX_DROP_PLUS", "sk_drop_plus", "K_DROP_PLUS", False),
    ("AUX_DROP_MINUS", "sk_drop_minus", "K_DROP_MINUS", False),
] + [  # hidraulika (nyomva tartás): parancs * 2 + irány; a nyitószelepek ikonja általános (1–4)
    (f"AUX_HYD_{n}", ic, f"HYD:{cmd}:{d}", True) for (n, ic, cmd, d) in [
        ("LIFT_UP", "hydro/lift_up", 0, 0), ("LIFT_DOWN", "hydro/lift_down", 0, 1),
        ("TILT_LEFT", "hydro/tilt_left", 1, 0), ("TILT_RIGHT", "hydro/tilt_right", 1, 1),
        ("WINGL_UP", "hydro/wingl_up", 2, 0), ("WINGL_DOWN", "hydro/wingl_down", 2, 1),
        ("WINGR_UP", "hydro/wingr_up", 3, 0), ("WINGR_DOWN", "hydro/wingr_down", 3, 1),
        ("LOCK", "hydro/lock_lock", 4, 0), ("UNLOCK", "hydro/lock_unlock", 4, 1),
        ("DRAWBAR_LEFT", "hydro/drawbar_left", 5, 0), ("DRAWBAR_RIGHT", "hydro/drawbar_right", 5, 1),
        ("AUX1_A", "hydro/aux1_a", 6, 0), ("AUX1_B", "hydro/aux1_b", 6, 1),
        ("AUX2_A", "hydro/aux2_a", 7, 0), ("AUX2_B", "hydro/aux2_b", 7, 1)] +
    [(f"FOLD{v}_{'OPEN' if d == 0 else 'CLOSE'}", f"hydro/foldn_{v}_{'open' if d == 0 else 'close'}", 7 + v, d)
     for v in range(1, 5) for d in (0, 1)] +
    [("FOLD_OPEN", "hydro/fold_all_open", 12, 0), ("FOLD_CLOSE", "hydro/fold_all_close", 12, 1)]
]
AUX_IDS = []
for _i, (_n, _icon, _key, _hold) in enumerate(AUX_FUNCS):
    assert _key in P.names or _key.startswith("HYD:"), _key
    _pic = key_pic(_icon)
    _w = P.objs[_pic].meta["w"]
    AUX_IDS.append(P.aux_function(29000 + _i, AUX_MOMENTARY, [(_pic, (SOFTKEY - _w) // 2, (SOFTKEY - _w) // 2)],
                                  name=_n))

# ================================================================== HIDRAULIKA (1090)
# Fent felülnézet: fejjel lefelé W (a tagok a tartály mellé csukódnak), 5 csempéből – bal külső tag, bal belső
# tag, közép (tartály + középrész), jobb belső, jobb külső; tagonként állapotkép (szürke = áll, fehér =
# kinyitva, zöld = mozog) objektummutatóval cserélve; a mozgás irányát külön zöld nyíl mutatja (kifelé = nyit,
# befelé = csuk) a rajz fölötti / alatti sávban. Alatta hátulnézeti rácsos keret: emelés / billentés / szárny.
# Lent funkciónként egy sor (a nyitószelepeké nem – azok a rajzon látszanak), legalul üzenetsor.
HYD_TILE_X = [(8, 150), (150, 190), (190, 290), (290, 330), (330, 472)]
HYD_TILE_NAMES = ["outer_l", "inner_l", "centre", "inner_r", "outer_r"]
HYD_ARM_STATES = ["idle", "open", "moving"]
HYD_REAR_STATES = ["idle", "lift_up", "lift_down", "tilt_l", "tilt_r", "wingl_up", "wingl_down", "wingr_up",
                   "wingr_down"]
HYD_TILE = []   # [csempe][állapot] → kép
for _i, _n in enumerate(HYD_TILE_NAMES):
    _x0, _x1 = HYD_TILE_X[_i]
    HYD_TILE.append([P.svg_tile(P.new_id(30700), f"hydro/t_{_n}_{_st}", _x1 - _x0, 140, 160, WHITE,
                                f"PIC_HT_{_n.upper()}_{_st.upper()}")
                     for _st in (["idle"] if _n == "centre" else HYD_ARM_STATES)])
OP_HT = [P.obj_ptr(27320 + i, HYD_TILE[i][0], f"OP_HT{i + 1}") for i in range(5)]
HYD_REAR = [P.svg_tile(P.new_id(30700), f"hydro/r_{_st}", 472, 58, 472, WHITE, f"PIC_HR_{_st.upper()}")
            for _st in HYD_REAR_STATES]
OP_HREAR = P.obj_ptr(27330, HYD_REAR[0], "OP_HREAR")
_harrow = {d: P.svg_tile(P.new_id(30700), f"hydro/a_{d}", 40, 18, 40, WHITE, f"PIC_HARROW_{d.upper()}")
           for d in ("left", "right")}
# nyilak helye (maszk-koordináták): [tag][0 = nyit, 1 = csuk]; bal oldalon a nyitás balra, jobb oldalon jobbra
_HARR_POS = {"inner_l": ((112, 46, "left"), (150, 46, "right")), "outer_l": ((60, 164, "left"), (100, 164, "right")),
             "inner_r": ((328, 46, "right"), (290, 46, "left")), "outer_r": ((380, 164, "right"), (340, 164, "left"))}
HYD_ARROW = {}
hyd_kids = title_bar("HIDRAULIKA")
hyd_kids += [(R(472, 202), 4, 42)]
for i, (x0, _x1) in enumerate(HYD_TILE_X):
    hyd_kids.append((OP_HT[i], x0, 42))
hyd_kids.append((OP_HREAR, 4, 184))
for _n, dirs in _HARR_POS.items():
    for _d, (x, y, pic) in enumerate(dirs):
        c = P.container(P.new_id(3190), 40, 18, [(_harrow[pic], 0, 0)], hidden=True,
                        name=f"CONT_HARR_{_n.upper()}_{'OPEN' if _d == 0 else 'CLOSE'}")
        HYD_ARROW[(_n, _d)] = c
        hyd_kids.append((c, x, y))
HYD_ROWS = 9
FL_HROW = [P.fill_attr(P.new_id(25090), SILVER, f"FL_HROW{i + 1}") for i in range(HYD_ROWS)]
CONT_HROW, OS_HNAME, OS_HST = [], [], []
for i in range(HYD_ROWS):
    nm = S(" " * 22, 268, 20, F_LABEL, name=f"OS_HNAME{i + 1}")
    st = S(" " * 16, 184, 20, F_LABEL, name=f"OS_HST{i + 1}")
    c = P.container(P.new_id(3190), 472, 20, [(R(14, 14, FL_HROW[i], L_BLACK), 0, 3), (nm, 20, 0), (st, 288, 0)],
                    hidden=True, name=f"CONT_HROW{i + 1}")
    CONT_HROW.append(c)
    OS_HNAME.append(nm)
    OS_HST.append(st)
    hyd_kids.append((c, 6, 250 + i * 20))
OS_HMSG = S(" " * 38, 464, 22, F_LABEL, name="OS_HMSG")
hyd_kids += [(R(472, 28), 4, 446), (OS_HMSG, 10, 449)]
DM_HYDRO = P.data_mask(1090, SK_HYDRO, hyd_kids, name="DM_HYDRO")

# ================================================================== WORKING SET
P.working_set(0, DM_MAIN, [(key_pic("logo"), 8, 8)])
# automata zsírzó gomb képei (a VtUi rakja az OP_K_GREASE mutatóba) – a legvégén, hogy semmi ne tolódjon
for _ic in ("sk_grease_auto_on", "sk_grease_auto_off", "sk_grease_on", "sk_grease_off"):
    key_pic(_ic)
P.names["WORKING_SET"] = 0


# ------------------------------------------------------------------ C++ fejléc
def pool_version(data: bytes) -> str:
    """7 karakteres verziócímke a pool tartalmából: ha bármi változik, a VT nem a régi tárolt
    poolt tölti be (a korábbi tesztekben ez okozott "régi képernyőt")."""
    import zlib
    return "SP" + format(zlib.crc32(data + SCALER_REV) & 0xFFFFF, "05X")


# ------------------------------------------------------------------ méretezési tábla (saját átméretezés)
# A firmware a feltöltés előtt a terminál valódi méreteihez igazítja a poolt (src/app/pool_scaler.cpp):
#  * maszk-tartalom: pozíció és méret × (VT maszk / 480), fontok a legközelebbi támogatott méretre,
#  * softkey-k és a working set jelölője: a kép a gomb valódi méretéhez (min(szél., mag.) / 80) igazítva,
#    a gomb közepére téve. (Az AgIsoStack saját méretezése a softkey-képeket a maszk arányával méretezné,
#    a pozíciójukat a gomb szélességével – nem négyzetes gomboknál / más arányú terminálon kilóg.)
SCALER_REV = b"scaler-1"
SC_MASK_U16, SC_MASK_I16, SC_FONT, SC_KEY_PIC_W, SC_KEY_CHILD = 0, 1, 2, 3, 4


def scale_map(pool):
    key_pics = set(KPIC.values())
    entries = []   # (abszolút offset, fajta, w, h)
    off = 0
    for ident in sorted(pool.objs):
        o = pool.objs[ident]
        base = off + 3
        t, m = o.type, o.meta

        def kids_at(start, key_like=False):
            for k, (c, _x, _y) in enumerate(m["kids"]):
                pos = base + start + 6 * k + 2
                if key_like:
                    tgt = pool.objs[c]
                    if tgt.type == T_OBJPTR:
                        tgt = pool.objs[tgt.meta["value"]]
                    w, h = (tgt.meta.get("w", 0), tgt.meta.get("h", 0)) if tgt.type == T_PIC else (0, 0)
                    entries.append((pos, SC_KEY_CHILD, w, h))
                else:
                    entries.append((pos, SC_MASK_I16, 0, 0))
                    entries.append((pos + 2, SC_MASK_I16, 0, 0))

        if t == T_WS:
            kids_at(7, key_like=True)
        elif t == T_DATAMASK:
            kids_at(5)
        elif t == T_ALARMMASK:
            kids_at(7)
        elif t == T_CONTAINER:
            entries += [(base, SC_MASK_U16, 0, 0), (base + 2, SC_MASK_U16, 0, 0)]
            kids_at(7)
        elif t == T_KEY:
            kids_at(4, key_like=True)
        elif t == T_AUXFN2:
            kids_at(3, key_like=True)
        elif t == T_BUTTON:
            entries += [(base, SC_MASK_U16, 0, 0), (base + 2, SC_MASK_U16, 0, 0)]
            kids_at(10)
        elif t in (T_OUTSTR, T_OUTNUM, T_INNUM, T_INLIST, T_BAR):
            entries += [(base, SC_MASK_U16, 0, 0), (base + 2, SC_MASK_U16, 0, 0)]
        elif t in (T_RECT, T_LINE):
            entries += [(base + 2, SC_MASK_U16, 0, 0), (base + 4, SC_MASK_U16, 0, 0)]
        elif t == T_PIC:
            if ident in key_pics:
                entries.append((base, SC_KEY_PIC_W, m["w"], m["h"]))
            else:
                entries.append((base, SC_MASK_U16, 0, 0))
        elif t == T_FONT:
            entries.append((base + 1, SC_FONT, 0, 0))
        off += 3 + len(o.body)
    # egy kép vagy softkey-ben, vagy maszkon szerepel – a kettő keveredése hibás méretet adna
    for o in pool.objs.values():
        if o.type in (T_DATAMASK, T_ALARMMASK, T_CONTAINER, T_BUTTON):
            for c, _x, _y in o.meta["kids"]:
                assert c not in key_pics, f"softkey-kép maszkon: {c}"
                if pool.objs[c].type == T_OBJPTR:
                    assert pool.objs[c].meta["value"] not in key_pics, f"softkey-kép maszkon (mutató): {c}"
        if o.type in (T_KEY, T_AUXFN2):
            for c, _x, _y in o.meta["kids"]:
                tgt = pool.objs[c]
                if tgt.type == T_OBJPTR:
                    tgt = pool.objs[tgt.meta["value"]]
                assert tgt.type != T_PIC or tgt.id in key_pics, f"maszk-kép softkey-ben: {o.id}"
    return entries


def scale_header(pool) -> str:
    e = scale_map(pool)
    lines = ["// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/pool/generate_pool.py",
             "// A pool saját átméretezésének táblája (src/app/pool_scaler.cpp).", "#pragma once", "#include <cstdint>",
             "", "namespace vt {",
             "enum ScaleKind : std::uint8_t { SC_MASK_U16 = 0, SC_MASK_I16 = 1, SC_FONT = 2, SC_KEY_PIC_W = 3, SC_KEY_CHILD = 4 };",
             "struct ScaleEntry { std::uint32_t offset; std::uint8_t kind; std::uint8_t w; std::uint8_t h; };",
             f"constexpr std::uint32_t SCALE_DESIGN_MASK_PX = {MASK};",
             f"constexpr std::uint32_t SCALE_DESIGN_KEY_PX = {SOFTKEY};",
             f"constexpr std::uint32_t SCALE_ENTRY_COUNT = {len(e)};",
             "constexpr ScaleEntry SCALE_MAP[SCALE_ENTRY_COUNT] = {"]
    row = []
    for (o, k, w, h) in e:
        assert w < 256 and h < 256
        row.append(f"{{{o},{k},{w},{h}}}")
        if len(row) == 8:
            lines.append("    " + ", ".join(row) + ",")
            row = []
    if row:
        lines.append("    " + ", ".join(row) + ",")
    lines.append("};")
    aux = aux_offsets(pool)
    lines.append("/// AUX-N funkció objektumok (kezdet, hossz) – VT2 terminálnál String Variable-re cserélve")
    lines.append("struct AuxObjectSpan { std::uint32_t offset; std::uint16_t len; };")
    lines.append(f"constexpr std::uint32_t AUX_OBJECT_COUNT = {len(aux)};")
    lines.append(f"constexpr AuxObjectSpan AUX_OBJECTS[{max(1, len(aux))}] = {{" +
                 ", ".join(f"{{{o},{n}}}" for o, n in aux) + "};")
    lines += ["} // namespace vt", ""]
    return "\n".join(lines)


def aux_offsets(pool):
    """Az AUX-N funkció objektumok kezdete és hossza a binárisban (VT2 terminálnak ezeket a firmware
    azonos hosszú String Variable objektumra cseréli – a VT2 nem ismeri a 31-es típust)."""
    out, off = [], 0
    for ident in sorted(pool.objs):
        o = pool.objs[ident]
        if o.type == T_AUXFN2:
            out.append((off, 3 + len(o.body)))
        off += 3 + len(o.body)
    return out


def header_text(pool_bytes: bytes) -> str:
    lines = ["// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/pool/generate_pool.py",
             "#pragma once", "#include <cstdint>", "", "namespace vt {",
             f"constexpr std::uint32_t DESIGN_MASK_PX = {MASK};",
             f"constexpr std::uint32_t DESIGN_SOFTKEY_PX = {SOFTKEY};",
             f"constexpr std::uint32_t POOL_SIZE = {len(pool_bytes)};",
             f'constexpr const char *POOL_VERSION = "{pool_version(pool_bytes)}"; // a VT ez alapján cache-el',
             f"constexpr std::uint16_t VT_INPUT_BASE = {VT_INPUT_BASE};",
             f"constexpr int BOOM_X0 = {BOOM_X0}, BOOM_W = {BOOM_W}, SEC_Y = {SEC_Y}, SEC_H = {SEC_H}, "
             f"DROP_Y = {DROP_Y};",
             f"constexpr int NOZ_X0 = {NOZ_X0}, NOZ_Y0 = {NOZ_Y0}, NOZ_W = {NOZ_W}, NOZ_ROW_H = {NOZ_ROW_H}, NOZ_VMAX = {NOZ_VMAX};", ""]
    for name, ident in sorted(P.names.items(), key=lambda kv: kv[1]):
        lines.append(f"constexpr std::uint16_t {name} = {ident};")
    lines.append("")
    arrays = {
        "CONT_SEC": SEC_CONT, "RECT_SEC": SEC_RECT, "OUT_SECNUM": SEC_NUM, "CONT_DROP": DROP_CONT, "FL_SEC": FL_SEC,
        "CONT_SECROW": SECROW, "CONT_SECW": SECW_ROWS, "CONT_SECX": SECX_ROWS, "K_SEC": K_SEC,
        "SK_SECTIONS": SK_SECTIONS, "FL_OUT": FL_OUT, "K_NOZ": K_NOZ, "STR_COMBO": STR_COMBO,
        "STR_COMBOS": STR_COMBO_S, "CONT_NOZROW": NOZ_ROWS, "RECT_NOZRNG": NOZ_RNG, "RECT_NOZACT": NOZ_ACT,
        "OP_NOZROW": NOZ_NAME, "FL_NOZ": FL_NOZ, "SK_MAIN_PAGES": SK_MAIN_PAGES, "K_SLOT": K_SLOT,
        "OP_K_SLOT": OP_K_SLOT, "FL_NCHIP": FL_NCHIP, "CONT_NCHIP": CONT_NCHIP, "CONT_NCHIP_ON": CONT_NCHIP_ON,
        "PIC_MACHINE": MACH_PIC, "STR_ISO": STR_ISO, "FL_NU": FL_NU, "CONT_NU": CONT_NU, "CONT_NU_DROP": CONT_NU_DROP,
        "CONT_NU_AUTO": CONT_NU_AUTO, "OP_NU_ISO": OP_NU_ISO, "CONT_DIAG_EXTS": CONT_DIAG_EXT,
        "CONT_NCHIP_CP": CONT_NCHIP_CP, "CONT_NU_CP": CONT_NU_CP,
        "STR_ALARM": STR_ALARM, "STR_ALARMBIG": STR_ALARM_BIG, "STR_CAL": CAL_STATE,
        "K_HY": K_HY, "OP_K_HY": OP_K_HY, "FL_HROW": FL_HROW, "CONT_HROW": CONT_HROW,
        "OS_HNAME": OS_HNAME, "OS_HST": OS_HST, "OP_HT": OP_HT,
    }
    for aname, ids in arrays.items():
        lines.append(f"constexpr std::uint16_t {aname}[{len(ids)}] = {{{', '.join(map(str, ids))}}};")
    lines.append("/// A fúvókaválasztó lista színe (VT 256 színű paletta index): ISO színkód, a CP4916 lapkák sötétszürkék")
    lines.append(f"constexpr std::uint8_t ISO_COLOUR[{len(ISO_COLOUR)}] = {{{', '.join(map(str, ISO_COLOUR))}}};")
    lines.append("")
    group_of = {pg: gi for gi, g in enumerate(pd.VT_GROUPS) for pg in g[3]}
    for sub, parent in pd.SUB_PAGES.items():
        group_of[sub] = group_of[parent]
    page_list = [pid for pid, _ in pd.VT_PAGES] + ["io", "noz_unit"]
    lines.append("/// Beállítóoldalak: maszk, érintőgomb és softkey a csoport almenüjében (0 = egyoldalas csoport / aloldal),")
    lines.append("/// csoport, szülő (aloldalnál: PAGE_PARENT_NOZ = a FÚVÓKÁK maszk, PAGE_PARENT_DIAG = a diagram; 255 = nincs)")
    lines.append("constexpr std::uint8_t PAGE_PARENT_NONE = 255, PAGE_PARENT_NOZ = 254, PAGE_PARENT_DIAG = 253;")
    lines.append("struct PageInfo { const char *id; std::uint16_t mask; std::uint16_t button; std::uint16_t key; "
                 "std::uint8_t group; std::uint8_t parent; };")
    lines.append(f"constexpr PageInfo PAGES[{len(page_list)}] = {{")
    for pid in page_list:
        mask = {"io": DM_DIAG, "noz_unit": DM_NOZZLES}.get(pid) or PAGE_MASK[pid]
        gi = group_of[pid]
        sub = pid in pd.SUB_PAGES
        single = len(pd.VT_GROUPS[gi][3]) < 2 or sub
        parent = {"nozzles": "PAGE_PARENT_NOZ", "combos": "PAGE_PARENT_DIAG"}.get(pid, "PAGE_PARENT_NONE")
        lines.append(f'    {{"{pid}", {mask}, {0 if single else PBTN[pid]}, {0 if single else K_PAGE[pid]}, {gi}, '
                     f'{parent}}},')
    lines.append("};")
    lines.append(f"constexpr int PAGE_NOZZLES = {page_list.index('nozzles')}, PAGE_COMBOS = {page_list.index('combos')}, "
                 f"PAGE_NOZ_UNIT = {page_list.index('noz_unit')};")
    lines.append("/// Beállítás-csoportok: almenü maszk (0 = egyoldalas: az első oldal nyílik), menügomb, softkey, első oldal")
    lines.append("struct GroupInfo { const char *id; std::uint16_t mask; std::uint16_t button; std::uint16_t key; "
                 "std::uint8_t first_page; };")
    lines.append(f"constexpr GroupInfo GROUPS[{len(pd.VT_GROUPS)}] = {{")
    for gid, _l, _ic, pages in pd.VT_GROUPS:
        lines.append(f'    {{"{gid}", {GROUP_MASK.get(gid, 0)}, {GBTN[gid]}, {K_GROUP[gid]}, {page_list.index(pages[0])}}},')
    lines.append("};")
    lines.append("")
    lines.append("/// Gépfüggő (rejthető) paramétersorok: paraméter index → konténer")
    lines.append("struct HideRow { std::uint16_t param; std::uint16_t container; };")
    lines.append(f"constexpr HideRow HIDE_ROWS[{len(HIDE_ROWS)}] = {{")
    for k, c in HIDE_ROWS.items():
        lines.append(f"    {{{param_index[k]}, {c}}}, // {k}")
    lines.append("};")
    lines.append("")
    lines.append("/// Hidraulika: softkey-ikonok parancsonként (Func / FOLD_ALL) és irányonként; a nyitószelepeké a nyitási")
    lines.append("/// változat (1–4 szelep) szerint: HYD_FOLD_ICON[szelepszám][szelep][irány]; lapozó: HYD_PAGE_ICON[lapok][lap]")
    lines.append(f"constexpr std::uint16_t HYD_KEY_BASE = {HYD_KEY_BASE};")
    lines.append("constexpr int HYD_ROWS = %d;" % HYD_ROWS)
    fixed = ["lift_up", "lift_down", "tilt_left", "tilt_right", "wingl_up", "wingl_down", "wingr_up", "wingr_down",
             "lock_lock", "lock_unlock", "drawbar_left", "drawbar_right", "aux1_a", "aux1_b", "aux2_a", "aux2_b"]
    fixed += [f"foldn_{v}_{d}" for v in range(1, 5) for d in ("open", "close")] + ["fold_all_open", "fold_all_close"]
    lines.append("constexpr std::uint16_t HYD_ICON[13][2] = {" + ", ".join(
        "{%d, %d}" % (KPIC["hydro/" + fixed[2 * i]], KPIC["hydro/" + fixed[2 * i + 1]]) for i in range(13)) + "};")
    variants = {1: ["whole"], 2: ["inner", "outer"], 3: ["inner", "outer_l", "outer_r"],
                4: ["inner_l", "inner_r", "outer_l", "outer_r"]}
    rows = []
    for n in range(5):
        sets = variants.get(n, [])
        rows.append("{" + ", ".join("{%d, %d}" % ((KPIC[f"hydro/fold_{sets[v]}_open"], KPIC[f"hydro/fold_{sets[v]}_close"])
                                                  if v < len(sets) else (0, 0)) for v in range(4)) + "}")
    lines.append("constexpr std::uint16_t HYD_FOLD_ICON[5][4][2] = {" + ", ".join(rows) + "};")
    prow = []
    for m in range(5):
        prow.append("{" + ", ".join(str(KPIC[f"hydro/page_{n}_{m}"]) if 2 <= m and 1 <= n <= m else "0"
                                    for n in range(5)) + "}")
    lines.append("constexpr std::uint16_t HYD_PAGE_ICON[5][5] = {" + ", ".join(prow) + "};")
    lines.append("/// a Hidraulika maszk rajzának csempéi: [bal külső, bal belső, közép, jobb belső, jobb külső][állapot];")
    lines.append("/// kar: 0 áll, 1 kinyitva, 2 nyílik, 3 csukódik; közép: 0 áll, 1 emel, 2 süllyeszt, 3 balra, 4 jobbra")
    lines.append("constexpr std::uint16_t HYD_TILE[5][3] = {" + ", ".join(
        "{" + ", ".join(str(t[k]) if k < len(t) else "0" for k in range(3)) + "}" for t in HYD_TILE) + "};")
    lines.append("/// hátulnézet: 0 áll, 1 emel, 2 süllyeszt, 3 balra billen, 4 jobbra, 5 bal szárny fel, 6 le, 7 jobb fel, 8 le")
    lines.append("constexpr std::uint16_t HYD_REAR[9] = {" + ", ".join(str(x) for x in HYD_REAR) + "};")
    lines.append("/// mozgásnyilak: [rész (bal külső, bal belső, közép, jobb belső, jobb külső)][0 nyit, 1 csuk]; 0 = nincs")
    lines.append("constexpr std::uint16_t HYD_ARROW[5][2] = {" + ", ".join(
        "{%d, %d}" % ((HYD_ARROW[(n, 0)], HYD_ARROW[(n, 1)]) if (n, 0) in HYD_ARROW else (0, 0))
        for n in HYD_TILE_NAMES) + "};")
    lines.append("")
    lines.append("/// AUX-N funkciók: funkció objektum → az azonos műveletű softkey; hold: lenyomás/tartás/elengedés is")
    lines.append("struct AuxFunction { std::uint16_t id; std::uint16_t softkey; bool hold; };")
    lines.append(f"constexpr AuxFunction AUX_FUNCTIONS[{len(AUX_FUNCS)}] = {{")
    for (n, _icon, k, hold) in AUX_FUNCS:
        if k.startswith("HYD:"):
            _c, _d = (int(v) for v in k.split(":")[1:])
            code = HYD_KEY_BASE + _c * 2 + _d
        else:
            code = P.names[k]
        lines.append(f"    {{{P.names[n]}, {code}, {'true' if hold else 'false'}}}, // {n}")
    lines.append("};")
    lines.append("")
    lines.append("// Egyedi (nem paraméter) beviteli mezők: id, lépés, min, max")
    lines.append("struct CustomInput { std::uint16_t id; float step, min, max; };")
    for name, (ident, step, vmin, vmax, dec) in CUSTOM_INPUTS.items():
        lines.append(f"constexpr CustomInput {name}_DEF = {{{ident}, {float(step)!r}f, {float(vmin)!r}f, {float(vmax)!r}f}};")
    lines += ["} // namespace vt", ""]
    return "\n".join(lines)


def main():
    data = P.binary()
    hdr = header_text(data)
    sc = scale_header(P)
    if "--check" in sys.argv:
        ok = OUT_IOP.exists() and OUT_IOP.read_bytes() == data and OUT_HPP.exists() and \
            OUT_HPP.read_text(encoding="utf-8") == hdr and OUT_SCALE.exists() and \
            OUT_SCALE.read_text(encoding="utf-8") == sc
        print("object pool naprakész" if ok else "object_pool.iop / vt_ids.hpp ELAVULT – futtasd: "
              "python tools/pool/generate_pool.py", file=sys.stdout if ok else sys.stderr)
        return 0 if ok else 1
    OUT_IOP.parent.mkdir(parents=True, exist_ok=True)
    OUT_IOP.write_bytes(data)
    OUT_HPP.write_text(hdr, encoding="utf-8")
    OUT_SCALE.write_text(sc, encoding="utf-8")
    pics = sum(1 for o in P.objs.values() if o.type == T_PIC)
    print(f"Object pool: {len(P.objs)} objektum ({pics} kép), {len(data)} bájt → {OUT_IOP.relative_to(ROOT)}")
    if "--preview" in sys.argv:
        import preview
        preview.render_all(P, PREVIEW_DIR)
    return 0


if __name__ == "__main__":
    sys.exit(main())
