#!/usr/bin/env python3
"""Egyetlen igazságforrás a beállítható paraméterekhez.

Ebből generálódik:
  * include/sprayer/params_gen.hpp  (C++ Settings struktúra + paramétertábla)
  * a VT object pool beállítóoldalai (tools/pool/generate_pool.py)
  * a webes felület űrlapjai (a firmware a /api/schema végponton adja ki)

Szabályok:
  * A kulcs (key) soha ne változzon, ha már kint van firmware: ez az NVS/JSON azonosító.
  * Új paramétert a lista VÉGÉRE vegyünk fel a csoporton belül bárhová lehet, de a
    kulcs legyen új. A tárolás kulcs alapú, így a sorrend szabadon változhat.
  * A `vt_page` adja meg, melyik VT beállítóoldalon jelenjen meg (None = csak web).
"""
from __future__ import annotations

from dataclasses import dataclass, field
from typing import Optional, Sequence

MAX_SECTIONS = 12


@dataclass(frozen=True)
class Param:
    key: str
    group: str
    label: str            # teljes magyar felirat (web)
    vt_label: str         # rövid felirat a VT-re (max ~22 karakter)
    kind: str             # "float" | "int" | "enum" | "bool" | "str"
    default: float | int | str
    min: float = 0
    max: float = 0
    step: float = 1
    decimals: int = 0
    unit: str = ""
    options: Sequence[str] = ()
    vt_page: Optional[str] = None
    help: str = ""
    array_index: int = -1          # szakaszszélességeknél 0..11
    c_name: str = ""               # C++ mezőnév (alapból a key)

    @property
    def cname(self) -> str:
        return self.c_name or self.key


GROUPS = [
    # (azonosító, web felirat, ikon kulcs)
    ("rate", "Kijuttatás", "rate"),
    ("machine", "Gép és szakaszok", "boom"),
    ("regulator", "Szabályzó", "regulator"),
    ("speed", "Sebesség", "speed"),
    ("flow", "Átfolyásmérő", "flow"),
    ("pressure", "Nyomás és fúvóka", "pressure"),
    ("tank", "Tartály", "tank"),
    ("tc", "Task Controller és geometria", "tc"),
    ("outputs", "Kimenetek (panel)", "outputs"),
    ("aog", "AgOpenGPS (Ethernet / UDP)", "aog"),
    ("sim", "Szimuláció / teszt", "sim"),
    ("system", "Rendszer", "system"),
]

YES_NO = ("Nem", "Igen")

P: list[Param] = []


def add(*args, **kw):
    P.append(Param(*args, **kw))


# --------------------------------------------------------------------------- kijuttatás
add("rate1", "rate", "Előírt érték 1", "Előírt érték 1", "float", 200.0, 0, 2000, 1, 0, "l/ha", vt_page="rate")
add("rate2", "rate", "Előírt érték 2", "Előírt érték 2", "float", 150.0, 0, 2000, 1, 0, "l/ha", vt_page="rate")
add("rate3", "rate", "Előírt érték 3", "Előírt érték 3", "float", 250.0, 0, 2000, 1, 0, "l/ha", vt_page="rate")
add("rate_preset", "rate", "Aktív előírt érték", "Aktív előírt érték", "enum", 0,
    options=("1. érték", "2. érték", "3. érték"), vt_page="rate")
add("rate_step_pct", "rate", "Léptetés (+/− gomb)", "Léptetés +/-", "float", 10.0, 1, 50, 1, 0, "%", vt_page="rate")
add("spray_min_speed", "rate", "Permetezés ez alatt ki", "Perm. ez alatt ki", "float", 1.0, 0, 20, 0.1, 1, "km/h",
    vt_page="rate", help="Ennél lassabb haladásnál a főelzáró zár (0 = kikapcsolva).")
add("reg_min_speed", "rate", "Szabályzás ez alatt ki", "Szab. ez alatt ki", "float", 2.0, 0, 20, 0.1, 1, "km/h",
    vt_page="rate", help="Ennél lassabb haladásnál a szabályzó a helyén marad, nem korrigál. "
                         "Legalább akkora legyen, mint a 'Permetezés ez alatt ki'.")

# --------------------------------------------------------------------------- gép, szakaszok
add("width_m", "machine", "Munkaszélesség", "Munkaszélesség", "float", 4.0, 0.5, 60, 0.01, 2, "m", vt_page="machine")
add("section_count", "machine", "Szakaszok száma", "Szakaszok száma", "int", 3, 1, MAX_SECTIONS, 1, 0, "db",
    vt_page="machine")
add("section_mode", "machine", "Szakaszolás típusa", "Szakaszolás", "enum", 0,
    options=("Bypass-os", "Dinamikus"), vt_page="machine",
    help="Bypass: a lekapcsolt szakasz a folyadékot visszavezeti, a szabályzás mindig a teljes "
         "munkaszélességre megy. Dinamikus: a szabályzás csak a bekapcsolt szakaszok szélességére megy.")
add("sec_equal", "machine", "Szakaszszélesség automatikus (egyenlő osztás)", "Egyenlő osztás", "bool", 1,
    options=YES_NO, vt_page="machine",
    help="Igen esetén a szakaszszélesség = munkaszélesség / szakaszok száma. Egyedi szélesség "
         "beírásakor automatikusan Nem-re vált.")
for i in range(MAX_SECTIONS):
    add(f"sec_w{i + 1}", "machine", f"{i + 1}. szakasz szélessége", f"{i + 1}. szakasz", "float",
        round(4.0 / 3, 2) if i < 3 else 1.0, 0.05, 30, 0.01, 2, "m", vt_page="sections_w",
        array_index=i, c_name="sec_w")

# --------------------------------------------------------------------------- szabályzó
add("reg_type", "regulator", "Szabályzó típusa", "Szabályzó típusa", "enum", 0,
    options=("Motoros szelep (PWM+DIR)", "Arányos szelep / hidromotor (PWM)"), vt_page="regulator")
add("reg_is_main", "regulator", "Szabályzó egyben főelzáró (csak motoros)", "Szabályzó=főelzáró", "bool", 0,
    options=YES_NO, vt_page="regulator",
    help="Igen esetén leállításkor a motoros szabályzó végállásba fut (teljes visszakeringetés), "
         "indításkor visszaáll az utolsó helyzetébe.")
add("pwm_min_pct", "regulator", "PWM minimum", "PWM minimum", "float", 15.0, 0, 100, 1, 0, "%", vt_page="regulator")
add("pwm_max_pct", "regulator", "PWM maximum", "PWM maximum", "float", 100.0, 1, 100, 1, 0, "%", vt_page="regulator")
add("ramp_up_pct_s", "regulator", "Felfutás", "Felfutás", "float", 50.0, 1, 1000, 1, 0, "%/s", vt_page="regulator")
add("ramp_down_pct_s", "regulator", "Lefutás", "Lefutás", "float", 80.0, 1, 1000, 1, 0, "%/s", vt_page="regulator")
add("tolerance_pct", "regulator", "Tolerancia", "Tolerancia", "float", 3.0, 0.5, 30, 0.5, 1, "%", vt_page="regulator")
add("reg_gain", "regulator", "Szabályzási állandó (1 lassú – 10 gyors)", "Szab. állandó", "int", 5, 1, 10, 1, 0, "",
    vt_page="regulator")
add("pwm_freq_hz", "regulator", "PWM frekvencia", "PWM frekvencia", "int", 200, 20, 5000, 10, 0, "Hz",
    vt_page="regulator")
add("dir_invert", "regulator", "DIR irány megfordítása (motoros)", "DIR fordítva", "bool", 0, options=YES_NO,
    vt_page="regulator")
add("motor_travel_s", "regulator", "Motoros szelep teljes út ideje", "Szelep út ideje", "float", 8.0, 1, 60, 0.5, 1,
    "s", vt_page="regulator", help="A végálláshelyzet becsléséhez (főelzáró mód).")
add("prop_start_pct", "regulator", "Kezdő PWM (arányos szelep)", "Kezdő PWM", "float", 35.0, 0, 100, 1, 0, "%",
    vt_page="regulator", help="Első indításkor ebből indul, utána a legutóbbi jó értékből.")

# --------------------------------------------------------------------------- sebesség
add("speed_src", "speed", "Sebesség forrása", "Sebesség forrása", "enum", 1,
    options=("Kerékszenzor", "ISOBUS (GPS/radar/traktor)", "ISOBUS, kiesésnél kerék", "Szimulált", "AgOpenGPS (Ethernet)"),
    vt_page="speed")
add("isobus_speed_pref", "speed", "ISOBUS sebességüzenet", "ISOBUS üzenet", "enum", 0,
    options=("Automatikus", "Földsebesség (radar/GPS)", "Traktor kerék", "Gép által választott", "NMEA GPS (SOG)"),
    vt_page="speed", help="Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék.")
add("wheel_ppm", "speed", "Kerékszenzor impulzus / 100 m", "Imp/100 m", "float", 1000.0, 1, 100000, 0.1, 1, "imp",
    vt_page="speed")
add("sim_speed", "speed", "Szimulált sebesség", "Szimulált sebesség", "float", 8.0, 0, 40, 0.1, 1, "km/h",
    vt_page="speed")
add("speed_timeout_ms", "speed", "Sebességjel időtúllépés", "Jel időtúllépés", "int", 1500, 200, 10000, 100, 0, "ms")

# --------------------------------------------------------------------------- átfolyás
add("flow_ppl", "flow", "Átfolyásmérő impulzus / liter", "Imp/liter", "float", 600.0, 1, 100000, 0.01, 2, "imp/l",
    vt_page="flow_cal")
add("calib_density", "flow", "Sűrűség (kalibráláshoz, kg → l)", "Sűrűség", "float", 1.00, 0.5, 2.0, 0.01, 2, "kg/l",
    vt_page="flow_cal", help="Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00.")
add("no_flow_timeout_s", "flow", "'Nincs átfolyás' riasztás késleltetése", "Nincs átf. késl.", "float", 5.0, 1, 60,
    0.5, 1, "s")

# --------------------------------------------------------------------------- nyomás, fúvóka
add("press_src", "pressure", "Nyomás forrása", "Nyomás forrása", "enum", 0,
    options=("Elméleti (fúvókából számolva)", "Nyomásszenzor (analóg bemenet)"), vt_page="pressure",
    help="Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja "
         "(q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek.")
add("nozzle_iso", "pressure", "Fúvóka ISO mérete (színe)", "Fúvóka ISO méret", "enum", 4,
    options=("01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék"), vt_page="pressure",
    help="Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · "
         "04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc.")
add("nozzle_spacing", "pressure", "Fúvókatávolság", "Fúvókatávolság", "float", 0.50, 0.10, 2.00, 0.01, 2, "m",
    vt_page="pressure", help="A fúvókák száma = munkaszélesség / fúvókatávolság.")
add("press_ch", "pressure", "Szenzor bemenete", "Szenzor bemenet", "enum", 0, options=("AIN0", "AIN1", "AIN2", "AIN3"),
    vt_page="pressure", help="RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs).")
add("press_v0", "pressure", "Szenzorfeszültség 0 baron", "Feszültség 0 bar", "float", 0.50, 0, 5.5, 0.01, 2, "V",
    vt_page="pressure", help="0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél "
                             "(a Diagnosztika oldalon nyomás nélkül leolvasható).")
add("press_v1", "pressure", "Szenzorfeszültség a méréshatáron", "Feszültség max.", "float", 4.50, 0.1, 5.5, 0.01, 2,
    "V", vt_page="pressure")
add("press_range", "pressure", "Szenzor méréshatára", "Méréshatár", "float", 10.0, 1, 100, 0.5, 1, "bar",
    vt_page="pressure")
add("press_offset", "pressure", "Nullpont-korrekció", "Nullpont korr.", "float", 0.0, -5, 5, 0.01, 2, "bar",
    vt_page="pressure", help="Nyomásmentes állapotban a 'Nullázás' gomb állítja be.")
add("press_min", "pressure", "Riasztás nyomás ez alatt (0 = ki)", "Min. nyomás", "float", 1.0, 0, 50, 0.1, 1, "bar",
    vt_page="pressure")
add("press_max", "pressure", "Riasztás nyomás e fölött (0 = ki)", "Max. nyomás", "float", 8.0, 0, 100, 0.1, 1, "bar",
    vt_page="pressure")

# --------------------------------------------------------------------------- tartály
add("tank_size", "tank", "Tartályméret", "Tartályméret", "float", 1000.0, 10, 20000, 1, 0, "l", vt_page="tank")
add("tank_warn", "tank", "Jelzés maradéknál", "Jelzés maradéknál", "float", 100.0, 0, 20000, 1, 0, "l",
    vt_page="tank")

# --------------------------------------------------------------------------- TC + geometria
add("tc_enable", "tc", "Task Controller kliens", "TC kliens", "bool", 1, options=YES_NO, vt_page="geometry")
add("tc_sec", "tc", "Automatikus szakaszvezérlés (TC-SEC)", "TC-SEC", "bool", 1, options=YES_NO, vt_page="geometry")
add("tc_geo", "tc", "Kijuttatási térkép (TC-GEO)", "TC-GEO", "bool", 1, options=YES_NO, vt_page="geometry")
add("machine_type", "tc", "Géptípus", "Géptípus", "enum", 2,
    options=("Önjáró, első keret", "Önjáró, hátsó keret", "Függesztett", "Vontatott"), vt_page="geometry")
add("boom_x_m", "tc", "Referenciapont → keret (fúvókák) távolság", "Ref. → keret", "float", 1.0, 0, 30, 0.01, 2, "m",
    vt_page="geometry",
    help="Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. "
         "Vontatott: a tengelytől a keretig.")
add("hitch_axle_m", "tc", "Vonópont → tengely (csak vontatott)", "Vonópont → tengely", "float", 3.0, 0, 30, 0.01, 2,
    "m", vt_page="geometry")
add("boom_y_m", "tc", "Keret oldaleltolása (+ jobbra)", "Oldaleltolás", "float", 0.0, -10, 10, 0.01, 2, "m",
    vt_page="geometry")
add("delay_on_ms", "tc", "Tehetetlenség BE", "Tehetetlenség BE", "int", 600, 0, 5000, 10, 0, "ms", vt_page="geometry")
add("delay_off_ms", "tc", "Tehetetlenség KI", "Tehetetlenség KI", "int", 300, 0, 5000, 10, 0, "ms", vt_page="geometry")
for i in range(MAX_SECTIONS):
    add(f"sec_x{i + 1}", "tc", f"{i + 1}. szakasz előre/hátra eltolása (+ előre)", f"{i + 1}. szakasz", "float", 0.0,
        -10, 10, 0.01, 2, "m", vt_page="sections_x", array_index=i, c_name="sec_x",
        help="Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), "
             "a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.")

# --------------------------------------------------------------------------- kimenetek (csak valódi kimenetes panelen, pl. RCv1.7)
add("out_enable", "outputs", "Kimenetek engedélyezése (valódi szelepek, szabályzó)", "Kimenetek engedély.", "bool", 0, options=YES_NO, vt_page="outputs",
    help="Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), "
         "a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat.")
add("main_out", "outputs", "Főelzáró kimenete", "Főelzáró kimenet", "enum", 8,
    options=("Nincs külön kimenet",) + tuple(f"{k}. kimenet" for k in range(1, 9)), vt_page="outputs",
    help="Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják "
         "(1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'.")
add("valve_wiring", "outputs", "Szelepek bekötése", "Szelep bekötés", "enum", 0, vt_page="outputs",
    options=("Kétvezetékes (irányváltós nyit/zár)", "Egyvezetékes (csak nyitáskor táp)"),
    help="Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp.")
add("valve_invert", "outputs", "Szelepirány megfordítása", "Szelepirány fordít", "bool", 0, options=YES_NO,
    vt_page="outputs",
    help="Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe.")

SIDE_MODES = ("Nincs", "Önálló (gombbal)", "Szakasszal együtt")
OUT_CHOICES = ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, 9))
add("edge_l_mode", "outputs", "Bal szélszóró fúvóka", "Bal szélszóró", "enum", 0, options=SIDE_MODES,
    vt_page="outputs", help="Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor "
                            "nyit, ha a kiválasztott szakasz is permetez.")
add("edge_l_sec", "outputs", "Bal szélszóró ezzel a szakasszal", "Bal: szakasz", "int", 1, 1, MAX_SECTIONS, 1, 0,
    "", vt_page="outputs")
add("edge_l_out", "outputs", "Bal szélszóró kimenete", "Bal: kimenet", "enum", 0, options=OUT_CHOICES,
    vt_page="outputs")
add("edge_r_mode", "outputs", "Jobb szélszóró fúvóka", "Jobb szélszóró", "enum", 0, options=SIDE_MODES,
    vt_page="outputs")
add("edge_r_sec", "outputs", "Jobb szélszóró ezzel a szakasszal", "Jobb: szakasz", "int", 3, 1, MAX_SECTIONS, 1, 0,
    "", vt_page="outputs")
add("edge_r_out", "outputs", "Jobb szélszóró kimenete", "Jobb: kimenet", "enum", 0, options=OUT_CHOICES,
    vt_page="outputs")

# --------------------------------------------------------------------------- AgOpenGPS (csak Ethernetes panelen, pl. RCv1.7)
add("aog_enable", "aog", "AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999)", "AgOpenGPS", "bool", 0, options=YES_NO,
    vt_page="aog", help="A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot "
                        "(PGN 239) kap, festést / munkakapcsolót (PGN 234) küld.")
add("aog_ip_mode", "aog", "IP-cím", "IP-cím", "enum", 0, options=("Fix IP", "DHCP"), vt_page="aog")
add("aog_ip", "aog", "Fix IP-cím (az AgIO hálózatán)", "", "str", "192.168.5.132", 7, 15)
add("sec_src", "aog", "Automatikus szakaszvezérlés forrása", "Auto szakasz forrás", "enum", 0,
    options=("ISOBUS Task Controller", "AgOpenGPS"), vt_page="aog",
    help="Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön.")
add("aog_paint", "aog", "Festés / munkakapcsoló küldése az AgOpenGPS-nek", "Festés küldése", "bool", 1,
    options=YES_NO, vt_page="aog", help="Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest.")

# --------------------------------------------------------------------------- szimuláció
add("sim_flow", "sim", "Átfolyásmérő szimuláció (nincs valódi szenzor)", "Átfolyás szimuláció", "bool", 1,
    options=YES_NO, vt_page="diag",
    help="A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből "
         "egy egyszerű modellel állít elő impulzusokat.")
add("sim_max_lpm", "sim", "Szimulált max. átfolyás", "Szim. max. átfolyás", "float", 60.0, 1, 1000, 1, 0, "l/min",
    vt_page="diag")
add("sim_wheel", "sim", "Kerékimpulzus szimuláció a szimulált sebességből", "Kerék szimuláció", "bool", 0,
    options=YES_NO, vt_page="diag")

# --------------------------------------------------------------------------- rendszer
add("wifi_pass", "system", "Wi-Fi jelszó (8–32 karakter)", "", "str", "12345678", 8, 32)
add("ecu_instance", "system", "ECU példány (több gép egy buszon)", "", "int", 0, 0, 7, 1, 0, "")


# --------------------------------------------------------------------------- VT oldalak
VT_PAGES = [
    # (azonosító, cím a VT-n)
    ("rate", "KIJUTTATÁS"),
    ("machine", "GÉP ÉS SZAKASZOK"),
    ("sections_w", "SZAKASZSZÉLESSÉGEK"),
    ("regulator", "SZABÁLYZÓ"),
    ("speed", "SEBESSÉG"),
    ("flow_cal", "ÁTFOLYÁSMÉRŐ"),
    ("pressure", "NYOMÁS ÉS FÚVÓKA"),
    ("tank", "TARTÁLY"),
    ("geometry", "TC ÉS GEOMETRIA"),
    ("sections_x", "SZAKASZ ELTOLÁS (ELÕRE/HÁTRA)"),
    ("outputs", "KIMENETEK, SZÉLSZÓRÓ"),
    ("aog", "AGOPENGPS (ETHERNET)"),
    ("diag", "SZIMULÁCIÓ / TESZT"),
]


def by_key():
    return {p.key: p for p in P}


def validate():
    keys = set()
    for p in P:
        assert p.key not in keys, p.key
        keys.add(p.key)
        assert p.group in {g[0] for g in GROUPS}, p
        if p.kind in ("float", "int"):
            assert p.min <= float(p.default) <= p.max, p
        if p.kind in ("enum", "bool"):
            assert 0 <= int(p.default) < len(p.options), p
        if p.vt_page:
            assert p.vt_page in {x[0] for x in VT_PAGES}, p
            assert len(p.vt_label) <= 20, p.vt_label
    return True


validate()
