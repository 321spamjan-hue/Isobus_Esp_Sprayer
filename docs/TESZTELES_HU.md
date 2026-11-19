# Első teszt a terminálon

Gépkimenet nincs bekötve; a teszt álló traktornál, leválasztott munkagéppel végezhető.

## 1. USB-s telepítés, Wi-Fi
1. `…_FULL_0x0.bin` feltöltése 0x0 címre (esptool-js).
2. Telefonnal a `PERMETEZO-XXXX` hálózatra (jelszó `12345678`), <http://192.168.4.1>.
3. *Rendszer* fül: a CAN állapot `RUNNING` legyen (busz nélkül `BUS_OFF` is lehet – ez normális).

## 2. ISOBUS / VT
1. Panel a buszra (Müller terminál + ECU, a lezárás ellenőrzése).
2. *Rendszer → ISOBUS*: Címfoglalás → VT felismerve → VT kapcsolat / pool: igen.
3. A terminál programlistájában megjelenik a permetező ikon; nyisd meg.
4. Jegyezd fel a *VT méret* és *softkey* értékeket (ezek alapján finomítható az elrendezés).

**Ellenőrizd a terminálon:**
* Kitölti-e a főképernyő a terület egészét, élesek-e az ikonok, olvashatók-e a feliratok?
* Főkapcsoló softkey: az ikon zöldre vált, a szórókeret szakaszai kékek, cseppek megjelennek.
* AUTO/KÉZI, +/−, Előírt érték (E1/E2/E3) váltás.
* Szakaszok oldal: egyenkénti BE/KI, „minden szakasz”, a szakaszszám-változtatás után a
  softkey-ek és a keret-rajz frissül.
* Beállítások menü (gombok és softkey-ek): egy érték átírása a terminálon → a weben is megjelenik
  (és fordítva).
* Riasztás: pl. tartály ürítése a weben (Tartály → Üres) főkapcsoló BE mellett → felugró
  riasztás, nyugtázás a pipa softkey-jel.

## 3. Task Controller
1. *Beállítások → TC és geometria*: géptípus és távolságok megadása.
2. A terminál TC-jében új eszköz jelenik meg (Folyadekkijuttato ESP32), szakaszokkal.
3. Feladat indítása, TC-SEC bekapcsolása: a szakaszok a terminál szerint kapcsolnak
   (főképernyőn „SC” ikon zöld). Térkép esetén az előírt érték forrása „TC”.

## 4. Szimulált kijuttatás
Alapból: szimulált sebesség 8 km/h és szimulált átfolyásmérő. Főkapcsoló BE után kb. 10–30 s
alatt a mért átfolyás beáll a célra; a *Szimuláció / teszt* oldalon követhető a PWM, irány és a
becsült szelephelyzet. Próbáld: sebességváltoztatás (Szimulált sebesség), szakasz lekapcsolása
bypass és dinamikus módban, motoros/arányos szabályzó váltás.

## Ha valami nem megy
Küldd el: a web *Rendszer* fülének képét, a letöltött eseménynaplót (`permetezo-naplo.txt`) és a
terminál képernyőfotóját. Ha a pool feltöltése sikertelen, a naplóban az objektum azonosítója is
szerepel.

## 5. RCv1.7 panel – kimenetek, nyomás, AgOpenGPS (v0.2.0)
1. **eFuse** (új panelen, egyszer): `RCV17_ELSO_FELTOLTES.zip` → `ELSO_FELTOLTES_RCV17.bat` (eFuse + feltöltés
   egyben), vagy kézzel `espefuse.py --port COMx set_flash_voltage 3.3V`, majd a
   `PERMETEZO_RCV17_16MB_…_FULL_0x0.bin` 0x0-ra (esptool-js, natív USB).
2. Indulás után a webes **Rendszer → Panel be- és kimenetei**: „I/O bővítők: rendben” (PCA9685 megvan).
   Napló: `I2C: OK · PCA9685: megvan · ADS1115: …`.
3. Beállítások → **Kimenetek**: főelzáró kimenete, szelep bekötés (két-/egyvezetékes), szélszórók.
   Ellenőrizd a Diagnosztikán a kiosztást (F = főelzáró), majd **Kimenetek engedélyezése = Igen**.
4. Főkapcsoló BE, szakaszok BE → a szelepek nyitnak; főkapcsoló KI → zárnak. Ha fordítva: *Szelepirány fordítva*.
5. Szabályzó: KÉZI módban a +/− nyomva tartva mozgatja (Diagnosztika: IN1 / IN2 %). Ha a motor
   rossz irányba megy: Szabályzó → *DIR fordítva*. PWM frekvencia a Cytronhoz: Szabályzó → PWM frekvencia.
6. Átfolyásmérő (GPIO21): Szimuláció = Nem (RCv1.7-en alapból Nem), a Diagnosztikán nő az impulzusszám.
7. Nyomásszenzor: Nyomás forrása = Szenzor, bemenet (AIN0…3), a Diagnosztikán nyomás nélkül
   leolvasott feszültség → *Feszültség 0 bar*, majd *Nullázás*.
8. AgOpenGPS: Ethernet kábel az AgIO hálózatra, Beállítások → AgOpenGPS = Igen (192.168.5.132);
   az AgIO-ban megjelenik a gépmodul; a webes Rendszer → AgOpenGPS mutatja a forgalmat.
9. Windows-program: `PERMETEZO_WINDOWS_…exe` → cím: 192.168.5.132 (vagy Wi-Fi-n 192.168.4.1).
10. AUX-N: a terminál AUX hozzárendelés menüjében a gombdoboz gombjai → a permetező funkciói
    (főkapcsoló, dózis ±, balról/jobbról zár/nyit, szakaszok 1–12 …).

## 6. v0.3.0 – menü, főelzáró, bővítő, fúvókaváltás
1. Beállítások: 8 csoport; egyoldalas (Kijuttatás, Szabályzó) rögtön az oldal, a többi almenü. Vissza:
   oldal → csoport → menü. A Funkciókban nincs szélszóró / fúvókaváltás gomb, ha a gépen nincs ilyen.
2. Főelzáró: Kimenetek → *Főelzáró működése* = Csak kivezérlés → zárva a kimenet táp nélkül; *Inverz* = Igen
   → fordított. Az első szakasz indulásakor nyit, az utolsó leállásakor zár.
3. Bővítő: *I2C bővítő* = PCA9685 a 0x41 címen → a Diagnosztikán a 9–16. kimenet is látszik; ha nincs
   bekötve: „I/O bővítők: HIBA”. Szakaszszám 16-ig.
4. Fúvókaváltás (szimulációval is): Fúvóka és nyomás → *Fúvókatartó* = Tandem, A = 02, B = 04, sorkimenetek;
   Funkciók → Fúvókaváltás: a sebességet (Mérés → Sebesség → szimulált) emelve A → B → A+B vált; váltáskor
   a Diagnosztikán rövid ideig mindkét sor kimenete BE (átfedés). A „Csepp / fedés” 1-nél korábban, 6-nál
   később vált. Kézi mód: A–D softkey, Automata gomb vissza.
5. AUX-N: új funkciók a lista végén – Dózis 100%, Fúvóka automata, 13–16. szakasz.


## 7. v0.4.0 – AgOpenGPS festés, főlap lapok, fúvóka egység, 32 kimenet
1. AgOpenGPS automata szakaszolás: kezelt területre érve minden szakasz KI, a főelzáró zár – kiérve az
   automatika magától újraindul (az AgOpenGPS-ben a szakaszgomb nem vált kézire / KI-re). Automata módban a
   permetezőn kézzel lekapcsolt szakasz az AgOpenGPS-ben is KI (nem fest), visszakapcsolva újra automata.
2. Főlap: lapváltó (bal oszlop alja) 1 → 2 → 3 → 1; a 2. / 3. lapon 15 s gombnyomás nélkül vissza az 1. lapra.
   Gép → Szakaszgombok: 4 szakaszig 1-2-3-4 gomb, fölötte léptető (vagy kézzel választva).
3. Fúvókatartó tandem / quattro (Gép oldal): a főlapon a fúvókaszínek, sebesség emelésekor (permetezés nélkül is)
   a kiemelés követi a választást. FÚVÓKÁK: A–D kézi, Automata, Csepp −/+ (a diagramon is), Diagram →
   Kombinációk. Egy fúvóka *az automatában* = Nem → automata módban sosem kapcsol, kézzel igen.
4. Szélszóró: engedélyezve (önálló BE vagy a szakasza kiválasztva) körvonal, szóráskor kitöltött.
5. Munkalámpa: kimenet megadása után gomb a 2. lapon, a kimenet kapcsol (Diagnosztika).
6. Kimeneti bővítő 2–3 db (0x42 / 0x43): a Diagnosztikán a 17–32. kimenet; nem válaszoló bővítő → „I/O bővítők: HIBA”.

## 8. v0.5.0 – cirkuláció, munkakapcsoló, CP4916 lapkák, szakaszolás a tartókkal
1. Gép → Cirkulációs kör = Nincs: főkapcsoló KI / főelzáró zárva mellett a kiválasztott szakaszkimenetek BE
   maradnak (Diagnosztika); Van: a főelzáróval együtt zárnak.
2. Főelzáró kép: nyitva (zöld) a kar a csővel párhuzamos, zárva (piros) keresztben.
3. Munkakapcsoló a WORK1-re: NO beállítással zárt érintkezőnél munkában; nyitott érintkezőnél a főelzáró zár,
   a főlapon „MUNKAKAPCSOLÓ: NINCS MUNKÁBAN”. NC fordítva. Munkakapcs. → TC = Nem: TC / AgOpenGPS automatában
   nem feltétel.
4. Fúvóka (B) = CP4916-47: a FÚVÓKÁK oldalon sötétszürke „CP”, alatta „CP 47”; 1 baron kb. 0,63 l/perc /
   fúvókahely jön ki az elméleti nyomásra. Lapka nyomás min. / max. csak lapkánál látszik.
5. Saját gép: Tandem, 2 szakasz, Szakaszolás módja = A tartókkal, főelzáró = 1. kimenet → web Rendszer:
   2–5. kimenet 1A, 1B, 2A, 2B; A → B váltáskor rövid ideig mindkét sor BE az adott szakaszon.

