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

## Gép

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `holder_type` | Fúvókatartó | Egyes (normál) | Egyes (normál) / Tandem (2 fúvóka) / Quattro (4 fúvóka) | GÉP | Tandem / quattro: a fúvókák (sorok) a Kimenetek oldalon megadott kimeneteken kapcsolnak; a szakaszolást a szakaszszelepek végzik (mátrix: a fúvóka akkor permetez, ha a szakasza ÉS a sora BE). A fúvókák mérete: Fúvóka és nyomás. |
| `width_m` | Munkaszélesség | 4.0 m | 0.5 – 60 m | GÉP |  |
| `section_count` | Szakaszok száma | 3 db | 1 – 16 db | GÉP |  |
| `sec_keys` | Szakaszgombok a főlapon | Automatikus (4-ig egyenként) | Automatikus (4-ig egyenként) / Egyenként (1-4. szakasz) / Léptető (balról / jobbról) | GÉP | Automatikus: 4 szakaszig 1-2-3-4 gomb, fölötte léptető (balról zár / nyit, jobbról nyit / zár). |
| `section_ctrl` | Szakaszolás módja (tandem / quattro tartónál) | Szakaszszelepekkel | Szakaszszelepekkel / A tartókkal (szakasz × sor) | GÉP | Szakaszszelepekkel: szakaszonként szelep + soronként közös fúvókasor-kimenet (mátrix). A tartókkal: nincs szakaszszelep, minden kimenet egy szakasz egy fúvókasorát kapcsolja (1A, 1B, 2A, 2B …); a kimenetek a főelzáró / szélszóró / lámpa után sorban osztódnak ki (Diagnosztika: kimenetnevek). |
| `circulation` | Cirkulációs kör | Van (a szakaszok is zárnak) | Van (a szakaszok is zárnak) / Nincs | GÉP | Van: a főelzáró zárásakor a szakaszok (és a fúvókasorok, szélszórók) is zárnak, mert a keringő víz különben kijutna. Nincs: a szakaszok csak a saját kiválasztásuk szerint mozognak – a főelzáró és a főkapcsoló nem zárja őket (oda úgysem jut víz; kevesebb szelepmozgás). |
| `work_sw` | Munkakapcsoló (WORK1 bemenet) | Nincs | Nincs / Van – NO (munkában zár) / Van – NC (munkában bont) | GÉP | Mint a vetőgépen: ha van, a kijuttatás (főelzáró nyitás) és a számlálók feltétele. RCv1.7: WORK1 (GPIO40, optós). |
| `work_sw_tc` | Munkakapcsoló az automata szakaszolásnál (TC / AgOpenGPS) is feltétel | Igen | Nem / Igen | GÉP |  |
| `section_mode` | Szakaszolás típusa | Bypass-os | Bypass-os / Dinamikus | GÉP | Bypass: a lekapcsolt szakasz a folyadékot visszavezeti, a szabályzás mindig a teljes munkaszélességre megy. Dinamikus: a szabályzás csak a bekapcsolt szakaszok szélességére megy. |
| `sec_equal` | Szakaszszélesség automatikus (egyenlő osztás) | Igen | Nem / Igen | GÉP | Igen esetén a szakaszszélesség = munkaszélesség / szakaszok száma. Egyedi szélesség beírásakor automatikusan Nem-re vált. |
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
| `sec_w13` | 13. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w14` | 14. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w15` | 15. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `sec_w16` | 16. szakasz szélessége | 1.0 m | 0.05 – 30 m | SZAKASZSZÉLESSÉGEK |  |
| `tank_size` | Tartályméret | 1000.0 l | 10 – 20000 l | GÉP |  |
| `tank_warn` | Jelzés maradéknál | 100.0 l | 0 – 20000 l | GÉP |  |

## Fúvóka és nyomás

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `press_src` | Nyomás forrása | Elméleti (fúvókából számolva) | Elméleti (fúvókából számolva) / Nyomásszenzor (analóg bemenet) | NYOMÁS | Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja (q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek. |
| `nozzle_iso` | Fúvóka – egyes tartó / tandem, quattro: A fúvóka (ISO vagy CP4916 lapka) | 03 kék | 01 narancs / 015 zöld / 02 sárga / 025 lila / 03 kék / 035 barna-piros / 04 piros / 05 barna / 06 szürke / 08 fehér / 10 világoskék / CP4916-008 / CP4916-10 / CP4916-12 / CP4916-14 / CP4916-15 / CP4916-16 / CP4916-18 / CP4916-20 / CP4916-22 / CP4916-24 / CP4916-25 / CP4916-26 / CP4916-27 / CP4916-28 / CP4916-29 / CP4916-30 / CP4916-31 / CP4916-32 / CP4916-34 / CP4916-35 / CP4916-37 / CP4916-39 / CP4916-40 / CP4916-41 / CP4916-43 / CP4916-45 / CP4916-46 / CP4916-47 / CP4916-48 / CP4916-49 / CP4916-51 / CP4916-52 / CP4916-54 / CP4916-55 / CP4916-57 / CP4916-59 / CP4916-61 / CP4916-63 / CP4916-65 / CP4916-67 / CP4916-68 / CP4916-70 / CP4916-72 / CP4916-73 / CP4916-75 / CP4916-78 / CP4916-80 / CP4916-81 / CP4916-83 / CP4916-86 / CP4916-89 / CP4916-91 / CP4916-93 / CP4916-95 / CP4916-98 / CP4916-103 / CP4916-107 / CP4916-110 / CP4916-115 / CP4916-120 / CP4916-125 / CP4916-128 / CP4916-132 / CP4916-136 / CP4916-140 / CP4916-144 / CP4916-147 / CP4916-151 / CP4916-156 / CP4916-161 / CP4916-166 / CP4916-170 / CP4916-172 / CP4916-177 / CP4916-182 / CP4916-187 / CP4916-196 / CP4916-205 / CP4916-218 / CP4916-234 / CP4916-250 | FÚVÓKÁK – BEÁLLÍTÁS | Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · 04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc. |
| `nozzle_spacing` | Fúvókatávolság | 0.5 m | 0.1 – 2 m | FÚVÓKÁK – BEÁLLÍTÁS | A fúvókák száma = munkaszélesség / fúvókatávolság. |
| `press_ch` | Szenzor bemenete | AIN0 | AIN0 / AIN1 / AIN2 / AIN3 | NYOMÁS | RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs). |
| `press_v0` | Szenzorfeszültség 0 baron | 0.5 V | 0 – 5.5 V | NYOMÁS | 0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél (a Diagnosztika oldalon nyomás nélkül leolvasható). |
| `press_v1` | Szenzorfeszültség a méréshatáron | 4.5 V | 0.1 – 5.5 V | NYOMÁS |  |
| `press_range` | Szenzor méréshatára | 10.0 bar | 1 – 100 bar | NYOMÁS |  |
| `press_offset` | Nullpont-korrekció | 0.0 bar | -5 – 5 bar | NYOMÁS | Nyomásmentes állapotban a 'Nullázás' gomb állítja be. |
| `press_min` | Riasztás nyomás ez alatt (0 = ki) | 1.0 bar | 0 – 50 bar | NYOMÁS |  |
| `press_max` | Riasztás nyomás e fölött (0 = ki) | 8.0 bar | 0 – 100 bar | NYOMÁS |  |
| `noz_iso_b` | B fúvóka (ISO vagy CP4916 lapka) | 03 kék | 01 narancs / 015 zöld / 02 sárga / 025 lila / 03 kék / 035 barna-piros / 04 piros / 05 barna / 06 szürke / 08 fehér / 10 világoskék / CP4916-008 / CP4916-10 / CP4916-12 / CP4916-14 / CP4916-15 / CP4916-16 / CP4916-18 / CP4916-20 / CP4916-22 / CP4916-24 / CP4916-25 / CP4916-26 / CP4916-27 / CP4916-28 / CP4916-29 / CP4916-30 / CP4916-31 / CP4916-32 / CP4916-34 / CP4916-35 / CP4916-37 / CP4916-39 / CP4916-40 / CP4916-41 / CP4916-43 / CP4916-45 / CP4916-46 / CP4916-47 / CP4916-48 / CP4916-49 / CP4916-51 / CP4916-52 / CP4916-54 / CP4916-55 / CP4916-57 / CP4916-59 / CP4916-61 / CP4916-63 / CP4916-65 / CP4916-67 / CP4916-68 / CP4916-70 / CP4916-72 / CP4916-73 / CP4916-75 / CP4916-78 / CP4916-80 / CP4916-81 / CP4916-83 / CP4916-86 / CP4916-89 / CP4916-91 / CP4916-93 / CP4916-95 / CP4916-98 / CP4916-103 / CP4916-107 / CP4916-110 / CP4916-115 / CP4916-120 / CP4916-125 / CP4916-128 / CP4916-132 / CP4916-136 / CP4916-140 / CP4916-144 / CP4916-147 / CP4916-151 / CP4916-156 / CP4916-161 / CP4916-166 / CP4916-170 / CP4916-172 / CP4916-177 / CP4916-182 / CP4916-187 / CP4916-196 / CP4916-205 / CP4916-218 / CP4916-234 / CP4916-250 | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `noz_iso_c` | C fúvóka (ISO vagy CP4916 lapka) | 03 kék | 01 narancs / 015 zöld / 02 sárga / 025 lila / 03 kék / 035 barna-piros / 04 piros / 05 barna / 06 szürke / 08 fehér / 10 világoskék / CP4916-008 / CP4916-10 / CP4916-12 / CP4916-14 / CP4916-15 / CP4916-16 / CP4916-18 / CP4916-20 / CP4916-22 / CP4916-24 / CP4916-25 / CP4916-26 / CP4916-27 / CP4916-28 / CP4916-29 / CP4916-30 / CP4916-31 / CP4916-32 / CP4916-34 / CP4916-35 / CP4916-37 / CP4916-39 / CP4916-40 / CP4916-41 / CP4916-43 / CP4916-45 / CP4916-46 / CP4916-47 / CP4916-48 / CP4916-49 / CP4916-51 / CP4916-52 / CP4916-54 / CP4916-55 / CP4916-57 / CP4916-59 / CP4916-61 / CP4916-63 / CP4916-65 / CP4916-67 / CP4916-68 / CP4916-70 / CP4916-72 / CP4916-73 / CP4916-75 / CP4916-78 / CP4916-80 / CP4916-81 / CP4916-83 / CP4916-86 / CP4916-89 / CP4916-91 / CP4916-93 / CP4916-95 / CP4916-98 / CP4916-103 / CP4916-107 / CP4916-110 / CP4916-115 / CP4916-120 / CP4916-125 / CP4916-128 / CP4916-132 / CP4916-136 / CP4916-140 / CP4916-144 / CP4916-147 / CP4916-151 / CP4916-156 / CP4916-161 / CP4916-166 / CP4916-170 / CP4916-172 / CP4916-177 / CP4916-182 / CP4916-187 / CP4916-196 / CP4916-205 / CP4916-218 / CP4916-234 / CP4916-250 | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `noz_iso_d` | D fúvóka (ISO vagy CP4916 lapka) | 03 kék | 01 narancs / 015 zöld / 02 sárga / 025 lila / 03 kék / 035 barna-piros / 04 piros / 05 barna / 06 szürke / 08 fehér / 10 világoskék / CP4916-008 / CP4916-10 / CP4916-12 / CP4916-14 / CP4916-15 / CP4916-16 / CP4916-18 / CP4916-20 / CP4916-22 / CP4916-24 / CP4916-25 / CP4916-26 / CP4916-27 / CP4916-28 / CP4916-29 / CP4916-30 / CP4916-31 / CP4916-32 / CP4916-34 / CP4916-35 / CP4916-37 / CP4916-39 / CP4916-40 / CP4916-41 / CP4916-43 / CP4916-45 / CP4916-46 / CP4916-47 / CP4916-48 / CP4916-49 / CP4916-51 / CP4916-52 / CP4916-54 / CP4916-55 / CP4916-57 / CP4916-59 / CP4916-61 / CP4916-63 / CP4916-65 / CP4916-67 / CP4916-68 / CP4916-70 / CP4916-72 / CP4916-73 / CP4916-75 / CP4916-78 / CP4916-80 / CP4916-81 / CP4916-83 / CP4916-86 / CP4916-89 / CP4916-91 / CP4916-93 / CP4916-95 / CP4916-98 / CP4916-103 / CP4916-107 / CP4916-110 / CP4916-115 / CP4916-120 / CP4916-125 / CP4916-128 / CP4916-132 / CP4916-136 / CP4916-140 / CP4916-144 / CP4916-147 / CP4916-151 / CP4916-156 / CP4916-161 / CP4916-166 / CP4916-170 / CP4916-172 / CP4916-177 / CP4916-182 / CP4916-187 / CP4916-196 / CP4916-205 / CP4916-218 / CP4916-234 / CP4916-250 | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `noz_auto_a` | A fúvóka részt vesz az automata váltásban | Igen | Nem / Igen | FÚVÓKÁK – BEÁLLÍTÁS | Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható. |
| `noz_auto_b` | B fúvóka részt vesz az automata váltásban | Igen | Nem / Igen | FÚVÓKÁK – BEÁLLÍTÁS | Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható. |
| `noz_auto_c` | C fúvóka részt vesz az automata váltásban | Igen | Nem / Igen | FÚVÓKÁK – BEÁLLÍTÁS | Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható. |
| `noz_auto_d` | D fúvóka részt vesz az automata váltásban | Igen | Nem / Igen | FÚVÓKÁK – BEÁLLÍTÁS | Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható. |
| `noz_mode` | Fúvókaváltás | Automata | Automata / Kézi | – | Automata: a munkanyomás-tartomány szerint vált fúvóka(kombinációt). Kézi: a FÚVÓKÁK oldal A-D gombjaival. |
| `p_work_min` | Munkanyomás minimum (fúvókaváltáshoz) | 1.5 bar | 0.5 – 20 bar | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `p_work_max` | Munkanyomás maximum (fúvókaváltáshoz) | 5.0 bar | 1 – 30 bar | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `cp_p_min` | CP4916 lapka munkanyomás minimum | 0.5 bar | 0.2 – 20 bar | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `cp_p_max` | CP4916 lapka munkanyomás maximum | 4.0 bar | 0.5 – 30 bar | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `liquid_density` | Folyadék sűrűsége (elméleti nyomás, fúvókaváltás) | 1.0 kg/l | 0.5 – 2 kg/l | NYOMÁS | A fúvóka- és lapkatáblázatok vízre vonatkoznak: sűrűbb folyadékból ugyanazon a nyomáson kevesebb folyik (q ~ 1/√ρ). Pl. UAN oldat 1,28 kg/l → 0,88-szoros átfolyás. |
| `droplet` | Váltási pont: 1 = nagy csepp (korai váltás) … 6 = nagy fedés (késői váltás) | 3 | 1 – 6 | – | A két szomszédos fúvóka(kombináció) közös tartományát 6 részre osztja: 1 = a nagyobb fúvóka minél hamarabb belép (nagyobb csepp, kisebb nyomás), 6 = a kisebb fúvóka minél tovább kitart (nagyobb nyomás, jobb fedés). |
| `noz_max` | Egyszerre dolgozó fúvókák legfeljebb | 4 db | 1 – 4 db | FÚVÓKAKOMBINÁCIÓK |  |
| `noz_overlap_ms` | Átfedés váltáskor (előbb az új BE, utána a régi KI) | 400 ms | 0 – 3000 ms | FÚVÓKÁK – BEÁLLÍTÁS |  |
| `comb1` | 1. kombináció (A) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb2` | 2. kombináció (B) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb3` | 3. kombináció (C) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb4` | 4. kombináció (D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb5` | 5. kombináció (A+B) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb6` | 6. kombináció (A+B+C) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb7` | 7. kombináció (A+B+C+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb8` | 8. kombináció (B+C+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb9` | 9. kombináció (B+C) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb10` | 10. kombináció (B+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb11` | 11. kombináció (C+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb12` | 12. kombináció (A+C) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb13` | 13. kombináció (A+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb14` | 14. kombináció (A+B+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |
| `comb15` | 15. kombináció (A+C+D) használható | Igen | Nem / Igen | FÚVÓKAKOMBINÁCIÓK |  |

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

## Mérés és kalibrálás

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `speed_src` | Sebesség forrása | ISOBUS (GPS/radar/traktor) | Kerékszenzor / ISOBUS (GPS/radar/traktor) / ISOBUS, kiesésnél kerék / Szimulált / AgOpenGPS (Ethernet) | SEBESSÉG |  |
| `isobus_speed_pref` | ISOBUS sebességüzenet | Automatikus | Automatikus / Földsebesség (radar/GPS) / Traktor kerék / Gép által választott / NMEA GPS (SOG) | SEBESSÉG | Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék. |
| `wheel_ppm` | Kerékszenzor impulzus / 100 m | 1000.0 imp | 1 – 100000 imp | SEBESSÉG |  |
| `sim_speed` | Szimulált sebesség | 8.0 km/h | 0 – 40 km/h | SEBESSÉG |  |
| `speed_timeout_ms` | Sebességjel időtúllépés | 1500 ms | 200 – 10000 ms | – |  |
| `flow_ppl` | Átfolyásmérő impulzus / liter | 600.0 imp/l | 1 – 100000 imp/l | ÁTFOLYÁSMÉRÕ |  |
| `calib_density` | Sűrűség (kalibráláshoz, kg → l) | 1.0 kg/l | 0.5 – 2 kg/l | ÁTFOLYÁSMÉRÕ | Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00. |
| `no_flow_timeout_s` | 'Nincs átfolyás' riasztás késleltetése | 5.0 s | 1 – 60 s | – |  |

## Kimenetek és szélszóró

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `out_enable` | Kimenetek engedélyezése (valódi szelepek, szabályzó) | Nem | Nem / Igen | KIMENETEK | Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat. |
| `main_out` | Főelzáró kimenete | 8. kimenet | Nincs külön kimenet / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | KIMENETEK | Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják (1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'. |
| `valve_wiring` | Szakaszszelepek bekötése | Kétvezetékes (irányváltós nyit/zár) | Kétvezetékes (irányváltós nyit/zár) / Egyvezetékes (csak nyitáskor táp) / Háromvezetékes (állandó táp + vezérlőjel) | KIMENETEK | Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp. Háromvezetékes: a szelep + és − szála közvetlenül a tápra (saját biztosítékkal), a vezérlőszál a kimenet 1. lábára: nyitva = +12 V, zárva = GND (mindig határozott jel). Fordított működésnél: szelepirány megfordítása. |
| `main_mode` | Főelzáró működése | Polaritásváltós (nyit / zár) | Polaritásváltós (nyit / zár) / Csak kivezérlés (táp = nyitva) | KIMENETEK | Polaritásváltós: zárásnál fordított polaritást kap. Csak kivezérlés: nyitva táp, zárva nincs táp. Az első szakasz indulásakor nyit, az utolsó leállásakor zár. |
| `main_invert` | Főelzáró fordított működés (inverz) | Nem | Nem / Igen | KIMENETEK | Igen: a főelzáró kimenete fordítva működik (pl. nyitásra tápot elvevő szelephez). |
| `io_ext` | Kimeneti bővítők (PCA9685) | Nincs (8 kimenet) | Nincs (8 kimenet) / 1 db: 0x41 (16 kimenet) / 2 db: 0x41-0x42 (24 kimenet) / 3 db: 0x41-0x43 (32 kimenet) | KIMENETEK | További PCA9685 panelek a meglévővel azonos kiosztással (kimenetenként két csatorna, H-híddal), egymás utáni címeken (A0/A1 címláb): 9–16., 17–24., 25–32. kimenet. |
| `valve_invert` | Szelepirány megfordítása (szakaszok) | Nem | Nem / Igen | KIMENETEK | Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe. |
| `noz_out_a` | A fúvókasor kimenete (tandem / quattro) | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | KIMENETEK |  |
| `noz_out_b` | B fúvókasor kimenete (tandem / quattro) | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | KIMENETEK |  |
| `noz_out_c` | C fúvókasor kimenete (tandem / quattro) | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | KIMENETEK |  |
| `noz_out_d` | D fúvókasor kimenete (tandem / quattro) | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | KIMENETEK |  |
| `edge_l_mode` | Bal szélszóró fúvóka | Nincs | Nincs / Önálló (gombbal) / Szakasszal együtt | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ | Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor nyit, ha a kiválasztott szakasz is permetez. |
| `edge_l_sec` | Bal szélszóró ezzel a szakasszal | 1 | 1 – 16 | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ |  |
| `edge_l_out` | Bal szélszóró kimenete | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ |  |
| `edge_r_mode` | Jobb szélszóró fúvóka | Nincs | Nincs / Önálló (gombbal) / Szakasszal együtt | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ |  |
| `edge_r_sec` | Jobb szélszóró ezzel a szakasszal | 3 | 1 – 16 | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ |  |
| `edge_r_out` | Jobb szélszóró kimenete | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ |  |
| `light_out` | Munkalámpa kimenete | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ | Nincs: a munkalámpa gomb nem jelenik meg. A lámpa a főkapcsolótól függetlenül kapcsol. |
| `grease_out` | Automata zsírzó kimenete | Nincs | Nincs / 1. kimenet / 2. kimenet / 3. kimenet / 4. kimenet / 5. kimenet / 6. kimenet / 7. kimenet / 8. kimenet / 9. kimenet / 10. kimenet / 11. kimenet / 12. kimenet / 13. kimenet / 14. kimenet / 15. kimenet / 16. kimenet / 17. kimenet / 18. kimenet / 19. kimenet / 20. kimenet / 21. kimenet / 22. kimenet / 23. kimenet / 24. kimenet / 25. kimenet / 26. kimenet / 27. kimenet / 28. kimenet / 29. kimenet / 30. kimenet / 31. kimenet / 32. kimenet | SZÉLSZÓRÓ, LÁMPA, ZSÍRZÓ | Nincs: nincs zsírzó, a gomb nem jelenik meg. Automata módban a zsírzó akkor jár, ha legalább egy szakasz nyitva van (a főelzárótól függetlenül, a szakaszokra épül), és megáll, ha mind zárva. A Zsírzó gomb (2. lap): Automata → Kézi BE → Kézi KI → Automata; bekapcsoláskor mindig Automata. A kimenet egy gépjármű-relé tekercsét kapcsolja (1. láb: +12 V, 2. láb: GND – polaritásváltás nélkül). |

## Szakaszolás, TC, AgOpenGPS

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `machine_type` | Géptípus | Függesztett | Önjáró, első keret / Önjáró, hátsó keret / Függesztett / Vontatott | GÉP | A gép profilja: a főlap rajza és a TC geometria is ehhez igazodik. |
| `tc_enable` | Task Controller kliens | Igen | Nem / Igen | TASK CONTROLLER, GEOMETRIA |  |
| `tc_sec` | Automatikus szakaszvezérlés (TC-SEC) | Igen | Nem / Igen | TASK CONTROLLER, GEOMETRIA |  |
| `tc_geo` | Kijuttatási térkép (TC-GEO) | Igen | Nem / Igen | TASK CONTROLLER, GEOMETRIA |  |
| `boom_x_m` | Referenciapont → keret (fúvókák) távolság | 1.0 m | 0 – 30 m | TASK CONTROLLER, GEOMETRIA | Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. Vontatott: a tengelytől a keretig. |
| `hitch_axle_m` | Vonópont → tengely (csak vontatott) | 3.0 m | 0 – 30 m | TASK CONTROLLER, GEOMETRIA |  |
| `boom_y_m` | Keret oldaleltolása (+ jobbra) | 0.0 m | -10 – 10 m | TASK CONTROLLER, GEOMETRIA |  |
| `delay_on_ms` | Tehetetlenség BE | 600 ms | 0 – 5000 ms | TASK CONTROLLER, GEOMETRIA |  |
| `delay_off_ms` | Tehetetlenség KI | 300 ms | 0 – 5000 ms | TASK CONTROLLER, GEOMETRIA |  |
| `sec_x1` | 1. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x2` | 2. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x3` | 3. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x4` | 4. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x5` | 5. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x6` | 6. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x7` | 7. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x8` | 8. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x9` | 9. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x10` | 10. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x11` | 11. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x12` | 12. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x13` | 13. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x14` | 14. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x15` | 15. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `sec_x16` | 16. szakasz előre/hátra eltolása (+ előre) | 0.0 m | -10 – 10 m | SZAKASZ ELTOLÁS (ELÕRE/HÁTRA) | Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol. |
| `aog_enable` | AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999) | Nem | Nem / Igen | AGOPENGPS (ETHERNET) | A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot (PGN 239) kap, festést / munkakapcsolót (PGN 234) küld. |
| `aog_ip_mode` | IP-cím | Fix IP | Fix IP / DHCP | AGOPENGPS (ETHERNET) |  |
| `aog_ip` | Fix IP-cím (az AgIO hálózatán) | `192.168.5.132` | 7–15 karakter | – |  |
| `sec_src` | Automatikus szakaszvezérlés forrása | ISOBUS Task Controller | ISOBUS Task Controller / AgOpenGPS | AGOPENGPS (ETHERNET) | Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön. |
| `aog_paint` | Festés / munkakapcsoló küldése az AgOpenGPS-nek | Igen | Nem / Igen | AGOPENGPS (ETHERNET) | Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest. |

## Szerviz

| Kulcs | Megnevezés | Alapérték | Tartomány | VT oldal | Megjegyzés |
|---|---|---|---|---|---|
| `sim_flow` | Átfolyásmérő szimuláció (nincs valódi szenzor) | Igen | Nem / Igen | SZIMULÁCIÓ / TESZT | A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből egy egyszerű modellel állít elő impulzusokat. |
| `sim_max_lpm` | Szimulált max. átfolyás | 60.0 l/min | 1 – 1000 l/min | SZIMULÁCIÓ / TESZT |  |
| `sim_wheel` | Kerékimpulzus szimuláció a szimulált sebességből | Nem | Nem / Igen | SZIMULÁCIÓ / TESZT |  |
| `wifi_pass` | Wi-Fi jelszó (8–32 karakter) | `12345678` | 8–32 karakter | – |  |
| `ecu_instance` | ECU példány (több gép egy buszon) | 0 | 0 – 7 | – |  |
