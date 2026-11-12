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

MAX_SECTIONS = 16
MAX_OUTPUTS = 32      # 4 × PCA9685 (kimenetenként 2 csatorna)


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
    # (azonosító, web felirat, ikon kulcs) – ugyanaz a csoportosítás, mint a VT Beállítások menüjében
    ("rate", "Kijuttatás", "rate"),
    ("machine", "Gép", "machine"),
    ("nozzle", "Fúvóka és nyomás", "nozzle"),
    ("regulator", "Szabályzó", "regulator"),
    ("calib", "Mérés és kalibrálás", "calib"),
    ("outputs", "Kimenetek és szélszóró", "outputs"),
    ("tc", "Szakaszolás, TC, AgOpenGPS", "tc"),
    ("service", "Szerviz", "service"),
]

YES_NO = ("Nem", "Igen")
# ISO 10625 fúvókaméretek (névleges átfolyás 3 baron: src/core/sprayer.cpp nozzle_q3bar) – a sorrend kötött
ISO_SIZES = ("01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna",
             "06 szürke", "08 fehér", "10 világoskék")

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
add("machine_type", "tc", "Géptípus", "Géptípus", "enum", 2,
    options=("Önjáró, első keret", "Önjáró, hátsó keret", "Függesztett", "Vontatott"), vt_page="machine",
    help="A gép profilja: a főlap rajza és a TC geometria is ehhez igazodik.")
add("holder_type", "machine", "Fúvókatartó", "Fúvókatartó", "enum", 0,
    options=("Egyes (normál)", "Tandem (2 fúvóka)", "Quattro (4 fúvóka)"), vt_page="machine",
    help="Tandem / quattro: a fúvókák (sorok) a Kimenetek oldalon megadott kimeneteken kapcsolnak; a "
         "szakaszolást a szakaszszelepek végzik (mátrix: a fúvóka akkor permetez, ha a szakasza ÉS a sora BE). "
         "A fúvókák mérete: Fúvóka és nyomás.")
add("width_m", "machine", "Munkaszélesség", "Munkaszélesség", "float", 4.0, 0.5, 60, 0.01, 2, "m", vt_page="machine")
add("section_count", "machine", "Szakaszok száma", "Szakaszok száma", "int", 3, 1, MAX_SECTIONS, 1, 0, "db",
    vt_page="machine")
add("sec_keys", "machine", "Szakaszgombok a főlapon", "Szakaszgombok", "enum", 0,
    options=("Automatikus (4-ig egyenként)", "Egyenként (1-4. szakasz)", "Léptető (balról / jobbról)"),
    vt_page="machine",
    help="Automatikus: 4 szakaszig 1-2-3-4 gomb, fölötte léptető (balról zár / nyit, jobbról nyit / zár).")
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
add("speed_src", "calib", "Sebesség forrása", "Sebesség forrása", "enum", 1,
    options=("Kerékszenzor", "ISOBUS (GPS/radar/traktor)", "ISOBUS, kiesésnél kerék", "Szimulált", "AgOpenGPS (Ethernet)"),
    vt_page="speed")
add("isobus_speed_pref", "calib", "ISOBUS sebességüzenet", "ISOBUS üzenet", "enum", 0,
    options=("Automatikus", "Földsebesség (radar/GPS)", "Traktor kerék", "Gép által választott", "NMEA GPS (SOG)"),
    vt_page="speed", help="Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék.")
add("wheel_ppm", "calib", "Kerékszenzor impulzus / 100 m", "Imp/100 m", "float", 1000.0, 1, 100000, 0.1, 1, "imp",
    vt_page="speed")
add("sim_speed", "calib", "Szimulált sebesség", "Szimulált sebesség", "float", 8.0, 0, 40, 0.1, 1, "km/h",
    vt_page="speed")
add("speed_timeout_ms", "calib", "Sebességjel időtúllépés", "Jel időtúllépés", "int", 1500, 200, 10000, 100, 0, "ms")

# --------------------------------------------------------------------------- átfolyás
add("flow_ppl", "calib", "Átfolyásmérő impulzus / liter", "Imp/liter", "float", 600.0, 1, 100000, 0.01, 2, "imp/l",
    vt_page="flow_cal")
add("calib_density", "calib", "Sűrűség (kalibráláshoz, kg → l)", "Sűrűség", "float", 1.00, 0.5, 2.0, 0.01, 2, "kg/l",
    vt_page="flow_cal", help="Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00.")
add("no_flow_timeout_s", "calib", "'Nincs átfolyás' riasztás késleltetése", "Nincs átf. késl.", "float", 5.0, 1, 60,
    0.5, 1, "s")

# --------------------------------------------------------------------------- nyomás, fúvóka
add("press_src", "nozzle", "Nyomás forrása", "Nyomás forrása", "enum", 0,
    options=("Elméleti (fúvókából számolva)", "Nyomásszenzor (analóg bemenet)"), vt_page="pressure",
    help="Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja "
         "(q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek.")
add("nozzle_iso", "nozzle", "Fúvóka ISO mérete – egyes tartó / tandem, quattro: A fúvóka", "Fúvóka (A) ISO", "enum", 4,
    options=ISO_SIZES, vt_page="nozzles",
    help="Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · "
         "04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc.")
add("nozzle_spacing", "nozzle", "Fúvókatávolság", "Fúvókatávolság", "float", 0.50, 0.10, 2.00, 0.01, 2, "m",
    vt_page="nozzles", help="A fúvókák száma = munkaszélesség / fúvókatávolság.")
add("press_ch", "nozzle", "Szenzor bemenete", "Szenzor bemenet", "enum", 0, options=("AIN0", "AIN1", "AIN2", "AIN3"),
    vt_page="pressure", help="RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs).")
add("press_v0", "nozzle", "Szenzorfeszültség 0 baron", "Feszültség 0 bar", "float", 0.50, 0, 5.5, 0.01, 2, "V",
    vt_page="pressure", help="0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél "
                             "(a Diagnosztika oldalon nyomás nélkül leolvasható).")
add("press_v1", "nozzle", "Szenzorfeszültség a méréshatáron", "Feszültség max.", "float", 4.50, 0.1, 5.5, 0.01, 2,
    "V", vt_page="pressure")
add("press_range", "nozzle", "Szenzor méréshatára", "Méréshatár", "float", 10.0, 1, 100, 0.5, 1, "bar",
    vt_page="pressure")
add("press_offset", "nozzle", "Nullpont-korrekció", "Nullpont korr.", "float", 0.0, -5, 5, 0.01, 2, "bar",
    vt_page="pressure", help="Nyomásmentes állapotban a 'Nullázás' gomb állítja be.")
add("press_min", "nozzle", "Riasztás nyomás ez alatt (0 = ki)", "Min. nyomás", "float", 1.0, 0, 50, 0.1, 1, "bar",
    vt_page="pressure")
add("press_max", "nozzle", "Riasztás nyomás e fölött (0 = ki)", "Max. nyomás", "float", 8.0, 0, 100, 0.1, 1, "bar",
    vt_page="pressure")

# --------------------------------------------------------------------------- tartály
add("tank_size", "machine", "Tartályméret", "Tartályméret", "float", 1000.0, 10, 20000, 1, 0, "l", vt_page="machine")
add("tank_warn", "machine", "Jelzés maradéknál", "Jelzés maradéknál", "float", 100.0, 0, 20000, 1, 0, "l",
    vt_page="machine")

# --------------------------------------------------------------------------- TC + geometria
add("tc_enable", "tc", "Task Controller kliens", "TC kliens", "bool", 1, options=YES_NO, vt_page="geometry")
add("tc_sec", "tc", "Automatikus szakaszvezérlés (TC-SEC)", "TC-SEC", "bool", 1, options=YES_NO, vt_page="geometry")
add("tc_geo", "tc", "Kijuttatási térkép (TC-GEO)", "TC-GEO", "bool", 1, options=YES_NO, vt_page="geometry")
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

# --------------------------------------------------------------------------- több fúvókás tartó (tandem / quattro)
for _row in "BCD":
    add(f"noz_iso_{_row.lower()}", "nozzle", f"{_row} fúvóka ISO mérete", f"Fúvóka ({_row}) ISO", "enum", 4,
        options=ISO_SIZES, vt_page="nozzles")
for _row in "ABCD":
    add(f"noz_auto_{_row.lower()}", "nozzle", f"{_row} fúvóka részt vesz az automata váltásban",
        f"{_row} az automatában", "bool", 1, options=YES_NO, vt_page="nozzles",
        help="Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban "
             "választható.")
# a kezelés (automata / kézi) a FÚVÓKÁK oldal gombjairól megy, beállítóoldalon nincs
add("noz_mode", "nozzle", "Fúvókaváltás", "Fúvókaváltás", "enum", 0, options=("Automata", "Kézi"),
    help="Automata: a munkanyomás-tartomány szerint vált fúvóka(kombinációt). Kézi: a FÚVÓKÁK oldal A-D gombjaival.")
add("p_work_min", "nozzle", "Munkanyomás minimum (fúvókaváltáshoz)", "Munkanyomás min.", "float", 1.5, 0.5, 20, 0.1, 1,
    "bar", vt_page="nozzles")
add("p_work_max", "nozzle", "Munkanyomás maximum (fúvókaváltáshoz)", "Munkanyomás max.", "float", 5.0, 1, 30, 0.1, 1,
    "bar", vt_page="nozzles")
add("droplet", "nozzle", "Váltási pont: 1 = nagy csepp (korai váltás) … 6 = nagy fedés (késői váltás)",
    "Csepp / fedés 1-6", "int", 3, 1, 6, 1, 0, "",
    help="A két szomszédos fúvóka(kombináció) közös tartományát 6 részre osztja: 1 = a nagyobb fúvóka minél "
         "hamarabb belép (nagyobb csepp, kisebb nyomás), 6 = a kisebb fúvóka minél tovább kitart (nagyobb "
         "nyomás, jobb fedés).")
add("noz_max", "nozzle", "Egyszerre dolgozó fúvókák legfeljebb", "Max. együtt", "int", 4, 1, 4, 1, 0, "db",
    vt_page="combos")
add("noz_overlap_ms", "nozzle", "Átfedés váltáskor (előbb az új BE, utána a régi KI)", "Váltási átfedés", "int", 400,
    0, 3000, 50, 0, "ms", vt_page="nozzles")
COMBOS = [(1, 0, 0, 0), (0, 1, 0, 0), (0, 0, 1, 0), (0, 0, 0, 1), (1, 1, 0, 0), (1, 1, 1, 0), (1, 1, 1, 1),
          (0, 1, 1, 1), (0, 1, 1, 0), (0, 1, 0, 1), (0, 0, 1, 1), (1, 0, 1, 0), (1, 0, 0, 1), (1, 1, 0, 1),
          (1, 0, 1, 1)]


def combo_name(c) -> str:
    return "+".join(r for r, on in zip("ABCD", c) if on)


for _i, _c in enumerate(COMBOS):
    add(f"comb{_i + 1}", "nozzle", f"{_i + 1}. kombináció ({combo_name(_c)}) használható", f"{_i + 1}. {combo_name(_c)}",
        "bool", 1, options=YES_NO, vt_page="combos")

# --------------------------------------------------------------------------- kimenetek (csak valódi kimenetes panelen, pl. RCv1.7)
add("out_enable", "outputs", "Kimenetek engedélyezése (valódi szelepek, szabályzó)", "Kimenetek engedély.", "bool", 0, options=YES_NO, vt_page="outputs",
    help="Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), "
         "a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat.")
add("main_out", "outputs", "Főelzáró kimenete", "Főelzáró kimenet", "enum", 8,
    options=("Nincs külön kimenet",) + tuple(f"{k}. kimenet" for k in range(1, MAX_OUTPUTS + 1)), vt_page="outputs",
    help="Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják "
         "(1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'.")
add("valve_wiring", "outputs", "Szakaszszelepek bekötése", "Szelep bekötés", "enum", 0, vt_page="outputs",
    options=("Kétvezetékes (irányváltós nyit/zár)", "Egyvezetékes (csak nyitáskor táp)"),
    help="Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp.")
add("main_mode", "outputs", "Főelzáró működése", "Főelzáró működés", "enum", 0,
    options=("Polaritásváltós (nyit / zár)", "Csak kivezérlés (táp = nyitva)"), vt_page="outputs",
    help="Polaritásváltós: zárásnál fordított polaritást kap. Csak kivezérlés: nyitva táp, zárva nincs táp. "
         "Az első szakasz indulásakor nyit, az utolsó leállásakor zár.")
add("main_invert", "outputs", "Főelzáró fordított működés (inverz)", "Főelzáró inverz", "bool", 0, options=YES_NO,
    vt_page="outputs", help="Igen: a főelzáró kimenete fordítva működik (pl. nyitásra tápot elvevő szelephez).")
add("io_ext", "outputs", "Kimeneti bővítők (PCA9685)", "Kimeneti bővítő", "enum", 0,
    options=("Nincs (8 kimenet)", "1 db: 0x41 (16 kimenet)", "2 db: 0x41-0x42 (24 kimenet)",
             "3 db: 0x41-0x43 (32 kimenet)"), vt_page="outputs",
    help="További PCA9685 panelek a meglévővel azonos kiosztással (kimenetenként két csatorna, H-híddal), "
         "egymás utáni címeken (A0/A1 címláb): 9–16., 17–24., 25–32. kimenet.")
add("valve_invert", "outputs", "Szelepirány megfordítása (szakaszok)", "Szelepirány fordít", "bool", 0, options=YES_NO,
    vt_page="outputs",
    help="Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe.")

SIDE_MODES = ("Nincs", "Önálló (gombbal)", "Szakasszal együtt")
OUT_CHOICES = ("Nincs",) + tuple(f"{k}. kimenet" for k in range(1, MAX_OUTPUTS + 1))
for _row in "ABCD":
    add(f"noz_out_{_row.lower()}", "outputs", f"{_row} fúvókasor kimenete (tandem / quattro)", f"{_row} sor kimenet",
        "enum", 0, options=OUT_CHOICES, vt_page="outputs")
add("edge_l_mode", "outputs", "Bal szélszóró fúvóka", "Bal szélszóró", "enum", 0, options=SIDE_MODES,
    vt_page="edge", help="Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor "
                            "nyit, ha a kiválasztott szakasz is permetez.")
add("edge_l_sec", "outputs", "Bal szélszóró ezzel a szakasszal", "Bal: szakasz", "int", 1, 1, MAX_SECTIONS, 1, 0,
    "", vt_page="edge")
add("edge_l_out", "outputs", "Bal szélszóró kimenete", "Bal: kimenet", "enum", 0, options=OUT_CHOICES,
    vt_page="edge")
add("edge_r_mode", "outputs", "Jobb szélszóró fúvóka", "Jobb szélszóró", "enum", 0, options=SIDE_MODES,
    vt_page="edge")
add("edge_r_sec", "outputs", "Jobb szélszóró ezzel a szakasszal", "Jobb: szakasz", "int", 3, 1, MAX_SECTIONS, 1, 0,
    "", vt_page="edge")
add("edge_r_out", "outputs", "Jobb szélszóró kimenete", "Jobb: kimenet", "enum", 0, options=OUT_CHOICES,
    vt_page="edge")
add("light_out", "outputs", "Munkalámpa kimenete", "Munkalámpa kimenet", "enum", 0, options=OUT_CHOICES,
    vt_page="edge", help="Nincs: a munkalámpa gomb nem jelenik meg. A lámpa a főkapcsolótól függetlenül kapcsol.")

# --------------------------------------------------------------------------- AgOpenGPS (csak Ethernetes panelen, pl. RCv1.7)
add("aog_enable", "tc", "AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999)", "AgOpenGPS", "bool", 0, options=YES_NO,
    vt_page="aog", help="A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot "
                        "(PGN 239) kap, festést / munkakapcsolót (PGN 234) küld.")
add("aog_ip_mode", "tc", "IP-cím", "IP-cím", "enum", 0, options=("Fix IP", "DHCP"), vt_page="aog")
add("aog_ip", "tc", "Fix IP-cím (az AgIO hálózatán)", "", "str", "192.168.5.132", 7, 15)
add("sec_src", "tc", "Automatikus szakaszvezérlés forrása", "Auto szakasz forrás", "enum", 0,
    options=("ISOBUS Task Controller", "AgOpenGPS"), vt_page="aog",
    help="Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön.")
add("aog_paint", "tc", "Festés / munkakapcsoló küldése az AgOpenGPS-nek", "Festés küldése", "bool", 1,
    options=YES_NO, vt_page="aog", help="Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest.")

# --------------------------------------------------------------------------- szimuláció
add("sim_flow", "service", "Átfolyásmérő szimuláció (nincs valódi szenzor)", "Átfolyás szimuláció", "bool", 1,
    options=YES_NO, vt_page="sim",
    help="A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből "
         "egy egyszerű modellel állít elő impulzusokat.")
add("sim_max_lpm", "service", "Szimulált max. átfolyás", "Szim. max. átfolyás", "float", 60.0, 1, 1000, 1, 0, "l/min",
    vt_page="sim")
add("sim_wheel", "service", "Kerékimpulzus szimuláció a szimulált sebességből", "Kerék szimuláció", "bool", 0,
    options=YES_NO, vt_page="sim")

# --------------------------------------------------------------------------- rendszer
add("wifi_pass", "service", "Wi-Fi jelszó (8–32 karakter)", "", "str", "12345678", 8, 32)
add("ecu_instance", "service", "ECU példány (több gép egy buszon)", "", "int", 0, 0, 7, 1, 0, "")


# --------------------------------------------------------------------------- VT oldalak
VT_PAGES = [
    # (azonosító, cím a VT-n)
    ("rate", "KIJUTTATÁS"),
    ("machine", "GÉP"),
    ("sections_w", "SZAKASZSZÉLESSÉGEK"),
    ("nozzles", "FÚVÓKÁK – BEÁLLÍTÁS"),
    ("combos", "FÚVÓKAKOMBINÁCIÓK"),
    ("pressure", "NYOMÁS"),
    ("regulator", "SZABÁLYZÓ"),
    ("speed", "SEBESSÉG"),
    ("flow_cal", "ÁTFOLYÁSMÉRÕ"),
    ("outputs", "KIMENETEK"),
    ("edge", "SZÉLSZÓRÓ, MUNKALÁMPA"),
    ("geometry", "TASK CONTROLLER, GEOMETRIA"),
    ("sections_x", "SZAKASZ ELTOLÁS (ELÕRE/HÁTRA)"),
    ("aog", "AGOPENGPS (ETHERNET)"),
    ("sim", "SZIMULÁCIÓ / TESZT"),
]

# A VT Beállítások menüje: csoportok → oldalak. Álnév-oldalak (nem paraméteroldalak): "io" = nyers I/O
# diagnosztika, "noz_unit" = a FÚVÓKÁK egység (sematikus rajz, kezelés); ennek aloldalai SUB_PAGES szerint.
PSEUDO_PAGES = {"io", "noz_unit"}
SUB_PAGES = {"nozzles": "noz_unit", "combos": "noz_unit"}   # oldal → amelyik egységből nyílik
VT_GROUPS = [
    # (azonosító, felirat, ikon, oldalak)
    ("rate", "Kijuttatás", "menu/menu_rate", ["rate"]),
    ("machine", "Gép", "menu/menu_machine", ["machine", "sections_w"]),
    ("nozzle", "Fúvóka és nyomás", "menu/menu_nozzles", ["noz_unit", "pressure"]),
    ("regulator", "Szabályzó", "menu/menu_regulator", ["regulator"]),
    ("calib", "Mérés, kalibrálás", "softkeys/softkey_calib", ["speed", "flow_cal"]),
    ("outputs", "Kimenetek", "softkeys/softkey_switch", ["outputs", "edge"]),
    ("tc", "Szakaszolás, TC", "softkeys/softkey_tc", ["geometry", "sections_x", "aog"]),
    ("service", "Szerviz", "menu/menu_diagnose", ["io", "sim"]),
]
PAGE_ICON = {"rate": "menu/menu_rate", "machine": "menu/menu_machine", "sections_w": "menu/menu_widths",
             "nozzles": "menu/menu_nozzles", "combos": "menu/menu_combos", "pressure": "main/main_pressure",
             "regulator": "menu/menu_regulator", "speed": "main/main_speed", "flow_cal": "menu/menu_flow",
             "outputs": "softkeys/softkey_switch", "edge": "menu/menu_edge", "geometry": "softkeys/softkey_geom",
             "sections_x": "menu/menu_offsets", "aog": "menu/menu_aog", "sim": "menu/menu_diag",
             "io": "menu/menu_diagnose", "noz_unit": "menu/menu_nozzles"}
PAGE_LABEL = {"rate": "Kijuttatás", "machine": "Gép, tartály", "sections_w": "Szakaszszélesség",
              "nozzles": "Fúvóka beállítás", "noz_unit": "Fúvókák", "combos": "Kombinációk", "pressure": "Nyomás, szenzor",
              "regulator": "Szabályzó", "speed": "Sebesség", "flow_cal": "Átfolyásmérõ", "outputs": "Kimenetek",
              "edge": "Szélszóró, lámpa", "geometry": "TC, geometria", "sections_x": "Szakasz eltolás", "aog": "AgOpenGPS",
              "sim": "Szimuláció", "io": "Diagnosztika (I/O)"}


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
    pages = [x[0] for x in VT_PAGES]
    grouped = [pg for g in VT_GROUPS for pg in g[3]]
    assert sorted((set(grouped) - PSEUDO_PAGES) | set(SUB_PAGES)) == sorted(pages), \
        "minden VT oldal pontosan egy helyen (csoportban vagy egy egység aloldalaként)"
    assert len(grouped) == len(set(grouped))
    return True


validate()
