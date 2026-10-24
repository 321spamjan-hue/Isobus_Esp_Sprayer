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
