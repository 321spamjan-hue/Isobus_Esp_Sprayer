# Folyadékkijuttató ISOBUS vezérlő – ESP32-S3

Saját ISOBUS munkagép-vezérlő (ECU) folyadékkijuttatóhoz/permetezőhöz, a vetőgép-monitor
(`Isobus_Esp_Seeder`) alapjaira építve. A Müller (és más ISO 11783 VT3+) terminálon saját
kezelőfelülettel jelenik meg, Task Controllerrel együttműködik, és Wi-Fi-n saját webes
kezelőfelülete is van.

> **Állapot: prototípus (v0.1.0).** A szoftver kész a próbapadi és terminálos tesztre, de a
> **gépkimenetek (főelzáró, szakaszszelepek, szabályzó PWM/DIR) szándékosan nincsenek
> fizikailag vezérelve** – a számított értékek a terminál „Szimuláció / teszt” oldalán és a weben
> látszanak. Átfolyásmérő nélkül a beépített szimulátor állítja elő az impulzusokat.

## Mit tud

| Terület | Funkció |
|---|---|
| Kijuttatás | 3 előírt érték (l/ha), ±% léptetés, AUTO/KÉZI mód, „Permetezés ez alatt ki” és „Szabályzás ez alatt ki” sebességküszöb |
| Szabályzás | **Motoros szabályzószelep (PWM + DIR)** vagy **arányos szelep hidromotoros szivattyúhoz (PWM)**; PWM min/max, felfutás/lefutás, tolerancia, szabályzási állandó, PWM frekvencia, DIR fordítás; opció: *a motoros szabályzó egyben a főelzáró* |
| Szakaszolás | 1–12 szakasz, egyedi szélesség (alapból a munkaszélesség egyenlő osztása cm-re), **bypass-os** vagy **dinamikus** szakaszolás, főkapcsoló, egyenkénti BE/KI |
| Átfolyásmérő | imp/liter kézzel vagy **tartály-mérlegeléses kalibrálással** (sűrűség-korrekcióval), mért l/min, tényleges l/ha |
| Sebesség | kerékszenzor (imp/100 m, **100 m-es kalibrálás**), ISOBUS (föld/radar/GPS, traktor kerék, gép által választott, NMEA GPS), ISOBUS kiesésnél kerék tartalék, szimulált sebesség |
| Tartály | tartályméret, feltöltés (tele / új szint / hozzáadás), fogyásjelzés, maradék riasztás, hátralévő ha és km |
| Számlálók | napi (törölhető) és összesítő: terület, kijuttatott mennyiség, út, munkaidő |
| Task Controller | **TC-BAS** (dokumentáció), **TC-SEC** (automatikus szakaszvezérlés, tehetetlenség BE/KI), **TC-GEO** (kijuttatási térkép előírt értéke); geometria: önjáró első/hátsó keret, függesztett, vontatott |
| Kezelés | VT terminál (softkey + gombos menü + beviteli mezők) és Wi-Fi web (telefon/tablet), OTA frissítés |
| Riasztások | nincs átfolyás, előírt érték nem tartható, nincs sebességjel, tartály alacsony/üres, szakaszszélesség-eltérés, TC kapcsolat megszakadt stb. |

## A terminál képernyői

A képek a generált object poolból készülnek (`docs/vt_preview/`), a jobb oldali oszlop a softkey-ek.

| Főképernyő | Szakaszok | Beállítás menü |
|---|---|---|
| ![](docs/vt_preview/01_fokepernyo.png) | ![](docs/vt_preview/02_szakaszok.png) | ![](docs/vt_preview/04_menu.png) |

**Főképernyő softkey-ek:** Főkapcsoló · AUTO/KÉZI · + · − · Szakaszok · Előírt érték 1/2/3 ·
Számlálók · Beállítások. AUTO módban a +/− az előírt értéket lépteti (alapból ±10%), KÉZI módban
a szabályzót mozgatja (nyomva tartva folyamatosan).

**Szakaszok színei:** kék = permetez (csepp alatta) · szürke = kész, de a főelzáró zárva ·
piros = zárva munka közben · fehér = kikapcsolva.

A tervezési méret 480×480 (softkey 80×80). Más méretű terminálon (Müller BASIC 400×400 / 120×80,
Dammann HD12 / Touch1200 stb.) a firmware **feltöltéskor maga méretezi át a poolt** a terminál
valódi méreteire: a maszk tartalma a maszk szélességével arányos, a fontok a legközelebbi
támogatott méretre váltanak, a softkey-ikonok pedig a gomb kisebbik oldalához igazodnak, középre
zárva – így nem lógnak ki. (Az AgIsoStack++ beépített méretezője a softkey-képeket a maszk
arányában nagyította, ezért négyzetes vagy kisebb softkey-s terminálon kilógtak.) PC-s
szimulációval négy terminálméretre ellenőrizzük. A pool verziócímkéje a tartalomból képződik, így a terminál
nem tölt be régi, tárolt változatot.

## Működési logika röviden

**Cél-átfolyás:** `Q [l/min] = előírt érték [l/ha] × sebesség [km/h] × szélesség [m] / 600`

* **Bypass-os szakaszolás:** a szélesség mindig a teljes munkaszélesség – csak a sebesség
  változtatja a célt, a lekapcsolt szakasz a folyadékot visszavezeti.
* **Dinamikus szakaszolás:** a szélesség a bekapcsolt szakaszok összege; szakasz lekapcsolásakor
  a cél-átfolyás azonnal arányosan csökken.
* **Mennyiség-elszámolás bypass-nál:** az átfolyásmérő a szakaszolók előtt van, ezért a rajta
  átfolyó mennyiségből csak a bekapcsolt szélesség arányos része számít kijuttatottnak
  (számlálók, tartályfogyás); a többi visszamegy a tartályba („Vissza (bypass)” kijelzés).
* **Főelzáró:** nyitva, ha a főkapcsoló BE, van bekapcsolt szakasz, és a sebesség eléri a
  „Permetezés ez alatt ki” értéket. Zárva minden folyadék visszakeringetésre kerül.
* **Szabályzás ez alatt ki:** e sebesség alatt (de a permetezési küszöb felett) a szabályzó a
  helyén marad, nem korrigál.
* **Motoros szelep:** inkrementális impulzus–szünet szabályzás; a lépés nagysága a becsült
  szelepállásból és a hibából adódik, a felfutási rámpát is figyelembe véve.
  *Szabályzó = főelzáró* módban leállításkor végállásba fut (teljes visszakeringetés), indításkor
  visszaáll az előző helyzetébe.
* **Arányos szelep / hidromotor:** PI-jellegű szabályzás, sebességváltozásra előrecsatolással;
  a beállt kitöltést megtanulja, a következő indításkor abból indul.
* Bekapcsoláskor a főkapcsoló **mindig KI** – hiba vagy újraindulás nem indít kijuttatást.
* A TC nem kapcsolhatja be a főkapcsolót; TC-SEC módban a kézi szakaszkapcsolás felülírja a TC-t.

A részletes paraméterlista: [docs/PARAMETEREK_HU.md](docs/PARAMETEREK_HU.md).

Tervezett fejlesztések (feljegyzés): [docs/FEJLESZTESI_LISTA_HU.md](docs/FEJLESZTESI_LISTA_HU.md).

## Kalibrálás

**Átfolyásmérő (tartály mérlegeléssel)** – VT: Beállítások → Átfolyásmérő, vagy web: Kalibrálás.
1. Tartály feltöltése tiszta vízzel, mérlegelés → „Tömeg előtte”.
2. *Start*, főkapcsoló és minden szakasz BE (kalibrálás közben álló helyzetben is kijuttat).
3. Néhány száz liter kijuttatása (ne fogyjon ki), *Stop*.
4. Újramérlegelés → „Tömeg utána” (vagy közvetlenül a liter), *Mentés*.
   `imp/l = impulzus / (tömegkülönbség / sűrűség)` – víznél a sűrűség 1,00.

**Kerékszenzor (100 m)** – VT: Beállítások → Sebesség. *Start* → végighaladás a kimért szakaszon →
*Stop* → (szükség esetén az impulzusszám kézi javítása) → *Mentés*. A mérési távolság állítható.

## Task Controller és geometria

A DDOP a beállításokból automatikusan készül (eszköz → csatlakozó → szórókeret → tartály +
szakaszok), és szakaszszám, szélesség, geometria vagy TC-opció változásakor magától újratöltődik.

| Géptípus | Referenciapont (DRP) | Keret helye |
|---|---|---|
| Önjáró, első keret | a terminálban megadott referenciapont | előtte (+X) |
| Önjáró, hátsó keret | a terminálban megadott referenciapont | mögötte (−X) |
| Függesztett | hárompont-felfüggesztés | mögötte |
| Vontatott | a gép tengelye; a vonópont előtte („Vonópont → tengely”) | a tengely mögött |

A „Tehetetlenség BE/KI” (ms) a TC-SEC kapcsolási késleltetése: ha túl későn kapcsol, növeld.

## Hardver

Jelenlegi tesztpanel: **AgIsoAuxInputs ESP32-S3R8N8** (8 MB flash, 8 MB PSRAM, beépített CAN
transceiver) – ugyanaz, amin az ESC monitor prototípusa fut.

| Jel | GPIO | Megjegyzés |
|---|---|---|
| CAN TX / RX | 10 / 11 | 250 kbit/s ISOBUS, Müller A csatlakozó: 1/2 CAN_L, 4/7 CAN_H, 3 CAN_GND |
| Átfolyásmérő, kerékszenzor | – | ezen a panelen nincs kijelölve → szimuláció |
| Kimenetek | – | **nincsenek definiálva** |

A Waveshare ESP32-S3-ETH-8DI-8RO-C profil (CAN 17/18, DI1/DI2 impulzusbemenetek) a kódban
megvan, leírása: [docs/HARDVER_WAVESHARE_HU.md](docs/HARDVER_WAVESHARE_HU.md).

## Telepítés

### 1. A .bin fájlok letöltése
Minden `main` ágra küldés után a GitHub lefordítja a firmware-t, és a repó jobb oldalán a
**Releases → „Legújabb firmware”** alatt közvetlenül letölthető .bin fájlként teszi közzé:
**Panel: AgIsoAuxInputs ESP32-S3R8N8** (amin az ESC monitor is fut) – 8 MB flash, beépített CAN
(GPIO10/11). Fájlok: `PERMETEZO_AGISOAUX_8MB_v012_…`

* `…_FULL_0x0.bin` – USB-s telepítés, **0x0 címre**
* `…_OTA.bin` – frissítés Wi-Fi-n, a vezérlő saját weboldalán

Ezen a panelen nincs kijelölt impulzusbemenet, ezért szimulált átfolyással és sebességgel tesztelünk.
(A Waveshare ESP32-S3-ETH-8DI-8RO-C profil a kódban megvan – `waveshare_8di8ro` környezet –, de
jelenleg nem készül hozzá kiadás.)
* `MANIFEST.json` – méretek, SHA256

(Ugyanezek ZIP-ben az Actions futás „Artifacts” részében is megvannak.)

### 2. Telepítés USB-n az Espressif oldalán (első alkalommal és bármikor később)
1. Chrome vagy Edge böngészőben: <https://espressif.github.io/esptool-js/>
2. A panel USB-C csatlakozóját kösd a géphez → **Connect** → válaszd a soros portot
   (ha nem csatlakozik: BOOT gombot nyomva tartva nyomd meg a RESET-et, majd engedd el a BOOT-ot).
3. **Flash Address: `0x0`**, fájl: a **`…_FULL_0x0.bin`** → **Program**.
4. Kész után RESET (vagy táp ki/be).

A FULL kép tartalmazza a bootloadert és a partíciós táblát is, ezért USB-n mindig ezt használd
(a korábbi, pl. vetőgépes firmware-t is lecseréli). **Figyelem:** a FULL kép a beállításokat és a
számlálókat is alapra állítja – előtte érdemes a weben exportálni a beállításokat (Rendszer →
Exportálás), utána visszaimportálni. Az OTA frissítés megtartja őket.

### 2/b. Frissítés Wi-Fi-n (OTA), USB nélkül
Az esptool-js csak USB-n működik; vezeték nélkül a vezérlő saját weboldala frissít:
<http://192.168.4.1> → **Rendszer → Firmware frissítés (OTA)** → a **`…_OTA.bin`** kiválasztása →
Feltöltés (főkapcsoló KI). Az eszköz újraindul; ha az új firmware nem indul el rendben,
automatikusan visszaáll az előzőre. **A FULL fájlt ide ne töltsd fel** (a firmware elutasítja).

### 3. Wi-Fi és web
Hálózat: `PERMETEZO-XXXX`, jelszó: `12345678` (a webes Beállítások → Rendszer alatt
módosítható, újraindítás után él). Böngésző: **http://192.168.4.1**

| Munka | Beállítások | Kalibrálás |
|---|---|---|
| Élő értékek, szórókeret (érintéssel kapcsolható szakaszok), főkapcsoló, AUTO/KÉZI, ±, tartály | Témakörönként csoportosítva, minden paraméter, azonnali mentés | Lépésenkénti varázsló mindkét kalibráláshoz |

A *Tartály* fülön a feltöltés és a számlálók, a *Rendszer* fülön az ISOBUS-diagnosztika
(VT mérete, TC állapot), a szimulált kimenetek, beállítás-export/import, **OTA frissítés**,
eseménynapló található. OTA-t csak kikapcsolt főkapcsolóval enged.

### 4. Első terminálteszt
Lásd: [docs/TESZTELES_HU.md](docs/TESZTELES_HU.md).

## Fejlesztés

```
tools/params_def.py        ← minden paraméter egy helyen (C++ tábla, VT oldalak, web, doksi ebből)
tools/gen_params.py        → include/sprayer/params_gen.hpp, docs/PARAMETEREK_HU.md
tools/pool/icons.py        → assets/icons/*.png  (cserélhetők saját rajzra, azonos méretben)
tools/pool/generate_pool.py → generated/object_pool.iop, include/sprayer/vt_ids.hpp, docs/vt_preview/
src/core/                  vezérlőmag (hordozható C++, hardver és ISOBUS nélkül)
src/app/                   ISOBUS réteg (VT, TC/DDOP, sebesség) + web API – AgIsoStack++
src/esp/                   ESP32 platform (CAN, impulzusbemenetek, NVS, Wi-Fi/web/OTA)
web/index.html             webes felület (a firmware-be ágyazva)
host/                      PC-s fordítás: unit tesztek, pool ellenőrzés, ISOBUS szimuláció, web demó
```

Paraméter vagy képernyő módosítása után: `python tools/gen_params.py` és
`python tools/pool/generate_pool.py --preview` (pillow + numpy kell). A CI ellenőrzi, hogy a
generált fájlok naprakészek.

**PC-s tesztek** (Linux/macOS/WSL):
```
cmake -S host -B build-host && cmake --build build-host -j
ctest --test-dir build-host --output-on-failure
```
* `test_core` – a vezérlőmag unit tesztjei (szabályzás szimulált gépen, szakaszolás, kalibrálás…)
* `iop_check` – az object pool ellenőrzése az AgIsoStack++ VT-szerver parserével
* `isobus_sim` – teljes ISOBUS-szimuláció virtuális CAN-en: saját ECU + VT-szerver + TC-szerver
  (pool feltöltés, értékfrissítés, softkey/beviteli események, DDOP, TC-SEC, TC-GEO, DDOP újratöltés)

**Webes demó PC-n:** `cmake -S host -B build-host -DSPRAYER_WEB_DEMO=ON && cmake --build build-host`
majd `./build-host/web_demo` → <http://localhost:8080> (szimulált géppel).

## Biztonság és korlátok
* Fejlesztői prototípus, nem tanúsított ISOBUS ECU (gyártókód 0 = kísérleti). AEF-tanúsítvány nincs.
* A Wi-Fi jelszó az egyetlen védelem a beállítások és az OTA előtt – üzemszerű használat előtt
  erősebb hitelesítés kell.
* Kimenetek bekötése csak megfelelő teljesítményfokozattal, védelemmel és vészleállítással.
