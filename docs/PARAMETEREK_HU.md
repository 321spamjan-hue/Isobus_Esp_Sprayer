# Paraméterek

_Generált fájl (tools/gen_params.py). Minden paraméter a webes felületen (Beállítások) és – ha van VT oldal megadva – a terminálon is állítható._

## Kijuttatás

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `rate1` | Előírt érték 1 | 200.0 l/ha | 0 – 2000 l/ha | KIJUTTATÁS |  |
| `rate2` | Előírt érték 2 | 150.0 l/ha | 0 – 2000 l/ha | KIJUTTATÁS |  |
| `rate3` | Előírt érték 3 | 250.0 l/ha | 0 – 2000 l/ha | KIJUTTATÁS |  |
| `rate_preset` | Aktív előírt érték | 1. érték | 1. érték / 2. érték / 3. érték | KIJUTTATÁS |  |
| `rate_step_pct` | Léptetés (+/− gomb) | 10.0 % | 1 – 50 % | KIJUTTATÁS |  |
| `spray_min_speed` | Permetezés ez alatt ki | 1.0 km/h | 0 – 20 km/h | KIJUTTATÁS | Ennél lassabb haladásnál a főelzáró zár (0 = kikapcsolva). |
| `reg_min_speed` | Szabályzás ez alatt ki | 2.0 km/h | 0 – 20 km/h | KIJUTTATÁS | Ennél lassabb haladásnál a szabályzó a helyén marad, nem korrigál. Legalább akkora legyen, mint a 'Permetezés ez alatt ki'. |

## Gép és szakaszok

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `width_m` | Munkaszélesség | 4.0 m | 0.5 – 60 m | GÉP ÉS SZAKASZOK |  |
| `section_count` | Szakaszok száma | 3 db | 1 – 12 db | GÉP ÉS SZAKASZOK |  |
| `section_mode` | Szakaszolás típusa | Bypass-os | Bypass-os / Dinamikus | GÉP ÉS SZAKASZOK | Bypass: a lekapcsolt szakasz a folyadékot visszavezeti, a szabályzás mindig a teljes munkaszélességre megy. Dinamikus: a szabályzás csak a bekapcsolt szakaszok szélességére megy. |
| `sec_equal` | Szakaszszélesség automatikus (egyenlő osztás) | Igen | Nem / Igen | GÉP ÉS SZAKASZOK | Igen esetén a szakaszszélesség = munkaszélesség / szakaszok száma. Egyedi szélesség beírásakor automatikusan Nem-re vált. |
| `sec_w1` | 1. szakasz szélessége | 1.33 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w2` | 2. szakasz szélessége | 1.33 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w3` | 3. szakasz szélessége | 1.33 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w4` | 4. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w5` | 5. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w6` | 6. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w7` | 7. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w8` | 8. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w9` | 9. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w10` | 10. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w11` | 11. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w12` | 12. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |

## Szabályzó

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `reg_type` | Szabályzó típusa | Motoros szelep (PWM+DIR) | Motoros szelep (PWM+DIR) / Arányos szelep / hidromotor (PWM) | SZABÁLYZÓ |  |
| `reg_is_main` | Szabályzó egyben főelzáró (csak motoros) | Nem | Nem / Igen | SZABÁLYZÓ | Igen esetén leállításkor a motoros szabályzó végállásba fut (teljes visszakeringetés), indításkor visszaáll az utolsó helyzetébe. |
| `pwm_min_pct` | PWM minimum | 15.0 % | 0 – 100 % | SZABÁLYZÓ |  |
| `pwm_max_pct` | PWM maximum | 100.0 % | 1 – 100 % | SZABÁLYZÓ |  |
| `ramp_up_pct_s` | Felfutás | 50.0 %/s | 1 – 1000 %/s | SZABÁLYZÓ |  |
| `ramp_down_pct_s` | Lefutás | 80.0 %/s | 1 – 1000 %/s | SZABÁLYZÓ |  |
| `tolerance_pct` | Tolerancia | 3.0 % | 0.5 – 30 % | SZABÁLYZÓ |  |
| `reg_gain` | Szabályzási állandó (1 lassú – 10 gyors) | 5 | 1 – 10 | SZABÁLYZÓ |  |
| `pwm_freq_hz` | PWM frekvencia | 200 Hz | 20 – 5000 Hz | SZABÁLYZÓ |  |
| `dir_invert` | DIR irány megfordítása (motoros) | Nem | Nem / Igen | SZABÁLYZÓ |  |
| `motor_travel_s` | Motoros szelep teljes út ideje | 8.0 s | 1 – 60 s | SZABÁLYZÓ | A végálláshelyzet becsléséhez (főelzáró mód). |
| `prop_start_pct` | Kezdő PWM (arányos szelep) | 35.0 % | 0 – 100 % | SZABÁLYZÓ | Első indításkor ebből indul, utána a legutóbbi jó értékből. |

## Sebesség

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `speed_src` | Sebesség forrása | ISOBUS (GPS/radar/traktor) | Kerékszenzor / ISOBUS (GPS/radar/traktor) / ISOBUS, kiesésnél kerék / Szimulált | SEBESSÉG |  |
| `isobus_speed_pref` | ISOBUS sebességüzenet | Automatikus | Automatikus / Földsebesség (radar/GPS) / Traktor kerék / Gép által választott / NMEA GPS (SOG) | SEBESSÉG | Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék. |
| `wheel_ppm` | Kerékszenzor impulzus / 100 m | 1000.0 imp | 1 – 100000 imp | SEBESSÉG |  |
| `sim_speed` | Szimulált sebesség | 8.0 km/h | 0 – 40 km/h | SEBESSÉG |  |
| `speed_timeout_ms` | Sebességjel időtúllépés | 1500 ms | 200 – 10000 ms | – |  |

## Átfolyásmérő

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `flow_ppl` | Átfolyásmérő impulzus / liter | 600.0 imp/l | 1 – 100000 imp/l | ÁTFOLYÁSMÉRŐ |  |
| `calib_density` | Sűrűség (kalibráláshoz, kg → l) | 1.0 kg/l | 0.5 – 2 kg/l | ÁTFOLYÁSMÉRŐ | Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00. |
| `no_flow_timeout_s` | 'Nincs átfolyás' riasztás késleltetése | 5.0 s | 1 – 60 s | – |  |

## Tartály

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `tank_size` | Tartályméret | 1000.0 l | 10 – 20000 l | TARTÁLY |  |
| `tank_warn` | Jelzés maradéknál | 100.0 l | 0 – 20000 l | TARTÁLY |  |

## Task Controller és geometria

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `tc_enable` | Task Controller kliens | Igen | Nem / Igen | TC ÉS GEOMETRIA |  |
| `tc_sec` | Automatikus szakaszvezérlés (TC-SEC) | Igen | Nem / Igen | TC ÉS GEOMETRIA |  |
| `tc_geo` | Kijuttatási térkép (TC-GEO) | Igen | Nem / Igen | TC ÉS GEOMETRIA |  |
| `machine_type` | Géptípus | Függesztett | Önjáró, első keret / Önjáró, hátsó keret / Függesztett / Vontatott | TC ÉS GEOMETRIA |  |
| `boom_x_m` | Referenciapont → keret (fúvókák) távolság | 1.0 m | 0 – 30 m | TC ÉS GEOMETRIA | Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. Vontatott: a tengelytől a keretig. |
| `hitch_axle_m` | Vonópont → tengely (csak vontatott) | 3.0 m | 0 – 30 m | TC ÉS GEOMETRIA |  |
| `boom_y_m` | Keret oldaleltolása (+ jobbra) | 0.0 m | -10 – 10 m | TC ÉS GEOMETRIA |  |
| `delay_on_ms` | Tehetetlenség BE | 600 ms | 0 – 5000 ms | TC ÉS GEOMETRIA |  |
| `delay_off_ms` | Tehetetlenség KI | 300 ms | 0 – 5000 ms | TC ÉS GEOMETRIA |  |

## Kimenetek (panel)

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `out_enable` | Kimenetek engedélyezése (valódi szelepek, szabályzó) | Nem | Nem / Igen | – | Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat. |
| `main_out` | Főelzáró kimenete | 8. kimenet | Nincs külön kimenet / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet | – | Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják (1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'. |
| `valve_wiring` | Szelepek bekötése | Kétvezetékes (irányváltós nyit/zár) | Kétvezetékes (irányváltós nyit/zár) / Egyvezetékes (csak nyitáskor táp) | – | Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp. |
| `valve_invert` | Szelepirány megfordítása | Nem | Nem / Igen | – | Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe. |

## Szimuláció / teszt

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `sim_flow` | Átfolyásmérő szimuláció (nincs valódi szenzor) | Igen | Nem / Igen | SZIMULÁCIÓ / TESZT | A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből egy egyszerű modellel állít elő impulzusokat. |
| `sim_max_lpm` | Szimulált max. átfolyás | 60.0 l/min | 1 – 1000 l/min | SZIMULÁCIÓ / TESZT |  |
| `sim_wheel` | Kerékimpulzus szimuláció a szimulált sebességből | Nem | Nem / Igen | SZIMULÁCIÓ / TESZT |  |

## Rendszer

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `wifi_pass` | Wi-Fi jelszó (8–32 karakter) | `12345678` | 8–32 karakter | – |  |
| `ecu_instance` | ECU példány (több gép egy buszon) | 0 | 0 – 7 | – |  |
