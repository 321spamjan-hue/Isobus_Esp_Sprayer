# Folyadékkijuttató ISOBUS vezérlő – ESP32-S3

Saját ISOBUS munkagép-vezérlő (ECU) folyadékkijuttatóhoz/permetezőhöz, a vetőgép- és a
műtrágyaszóró-vezérlő alapjaira építve. A Müller (és más ISO 11783 VT3+) terminálon saját
kezelőfelülettel jelenik meg, Task Controllerrel együttműködik (TC-BAS / SEC / GEO), AUX-N
joystickkal / gombdobozzal kezelhető, **AgOpenGPS-hez** Etherneten (UDP) csatlakozik, Wi-Fi-n
webes felülete és **Windows-programja** is van, OTA frissítéssel.

**Panel:** **ESP32S3 RCv1.7** (AgOpenGPS Rate Controller, Vági F. / Gunics B.) – valódi kimenetekkel
(PCA9685 szelepkimenetek, H-híd + Cytron a szabályzónak, ADS1115 analóg bemenetek, W5500 Ethernet).
Leírás, lábkiosztás, első feltöltés: [docs/HARDVER_RCV17_HU.md](docs/HARDVER_RCV17_HU.md).
Tesztpanel (kimenetek nélkül): AgIsoAuxInputs ESP32-S3R8N8.

> **Állapot: v0.2.0, terepi tesztre kész.** A kimenetek alapból **le vannak tiltva**
> (Beállítások → Kimenetek → „Kimenetek engedélyezése”), bekötés és a Diagnosztika oldalon való
> ellenőrzés után kapcsold be.

## Mit tud

| Terület | Funkció |
|---|---|
| Kijuttatás | 3 előírt érték (l/ha), ±% léptetés, AUTO/KÉZI mód, „Permetezés ez alatt ki” és „Szabályzás ez alatt ki” sebességküszöb |
| Szabályzás | **Motoros szabályzószelep (PWM + DIR)** vagy **arányos szelep hidromotoros szivattyúhoz (PWM)**; PWM min/max, felfutás/lefutás, tolerancia, szabályzási állandó, PWM frekvencia, DIR fordítás; opció: *a motoros szabályzó egyben a főelzáró* |
| Szakaszolás | 1–16 szakasz, egyedi szélesség (alapból a munkaszélesség egyenlő osztása cm-re), **bypass-os** vagy **dinamikus** szakaszolás, főkapcsoló, egyenkénti BE/KI, 4 szakaszig a főlapon **1-2-3-4 szakaszgomb**, fölötte a permetezőknél megszokott **balról zár / balra nyit, jobbról zár / jobbra nyit** léptető (választható; AUX-N, web) |
| Cirkuláció, munkakapcsoló | *Cirkulációs kör* = Nincs: a szakaszok nem zárnak a főelzáróval / főkapcsolóval; **munkakapcsoló** a WORK1 bemeneten (NO / NC, a TC / AgOpenGPS automatában választhatóan feltétel); állapota a főképernyőn kapcsolójellel (zárt, zöld = munkában; nyitott = nincs munkában) |
| Szélszóró fúvóka, munkalámpa | bal és jobb szélszóró: **önálló** (gombbal) vagy **egy kiválasztott szakasszal együtt**; a főképernyőn a keret végén körvonallal, ha engedélyezve, kitöltve, ha szór. **Munkalámpa** kapcsolható kimenettel |
| Nyomás | **nyomásszenzor** (ADS1115 analóg bemenet: csatorna, feszültség 0 baron / a méréshatáron, méréshatár, nullázás) vagy szenzor nélkül **elméleti nyomás** a kiválasztott ISO fúvókából (01…10) és a fúvókatávolságból: `p = 3 bar × (q / q3bar)²`; min./max. riasztás |
| Kimenetek (RCv1.7) | 8 szelepkimenet, **további PCA9685-ökkel (0x41–0x43) 16 / 24 / 32** (két- vagy egyvezetékes, irányfordítás); a főelzáró (polaritásváltós vagy csak kivezérlés, inverz), a szélszórók és a fúvókasorok kimenete választható, a szakaszok sorban a többit kapják; a szabályzó H-hídon (motoros: irány szerint IN1/IN2, arányos: IN1), Cytron engedélyezés |
| Átfolyásmérő | imp/liter kézzel vagy **tartály-mérlegeléses kalibrálással** (sűrűség-korrekcióval), mért l/min, tényleges l/ha |
| Sebesség | kerékszenzor (imp/100 m, **100 m-es kalibrálás**), ISOBUS (föld/radar/GPS, traktor kerék, gép által választott, NMEA GPS), ISOBUS kiesésnél kerék tartalék, szimulált sebesség |
| Tartály | tartályméret, feltöltés (tele / új szint / hozzáadás), fogyásjelzés, maradék riasztás, hátralévő ha és km |
| Számlálók | napi (törölhető) és összesítő: terület, kijuttatott mennyiség, út, munkaidő |
| Task Controller | **TC-BAS** (dokumentáció), **TC-SEC** (automatikus szakaszvezérlés, tehetetlenség BE/KI), **TC-GEO** (kijuttatási térkép előírt értéke); geometria: önjáró első/hátsó keret, függesztett, vontatott; **szakaszonkénti előre/hátra eltolás** a keret vonalához képest |
| AgOpenGPS | Etherneten gépmodulként az AgIO-ban: sebesség (PGN 254/239), szakaszállapot (PGN 239) az automata szakaszkapcsoláshoz, festés / munkakapcsoló (PGN 234) küldése – a munkakapcsoló a főkapcsoló (kezelt területen sem áll le az AOG automatikája), a permetezőn kézzel lekapcsolt szakasz az AOG-ban is KI; fix IP (alap 192.168.5.132) vagy DHCP |
| AUX-N | főkapcsoló, dózis + / − (kézi módban a szabályzót mozgatja, amíg nyomva), balról zár / balra nyit / jobbra nyit / jobbról zár, automata szakasz, minden szakasz, bal / jobb szélszóró, AUTO/KÉZI, nyugtázás, dózis 100%, fúvóka automata, munkalámpa, csepp + / −, **mind a 16 szakasz külön**, valamint a **hidraulikafunkciók** (a hidraulikamodullal, nyomva tartós); a hozzárendelés megmarad. **Touch Joystick** (Aix-N_Isobus_-Touch_Joystick, v0.10.0-tól): a permetező elküldi, melyik gombon melyik funkciója van (PGN 0xFFA5, `protocol/aux_label_protocol.h`), a joystick a permetező ikonját és a kapcsolók be/ki állapotát mutatja |
| Diagnosztika | VT-n (Beállítások → Szerviz → Diagnosztika) és weben a nyers be- és kimenetek: 8 (bővítőkkel 32) szelepkimenet, H-híd IN1/IN2, átfolyás és kerék Hz + impulzusszám, AIN0–3 feszültség, mért / elméleti nyomás, áramok, I2C állapot, AgOpenGPS, AUX-N |
| Fúvókaváltás | **tandem / quattro** fúvókatartó (a gép profiljában; szakaszolás **szakaszszelepekkel** vagy **a tartókkal** – kimenet = szakasz × sor, pl. 1A, 1B, 2A, 2B; ISO fúvókák és **TeeJet CP4916 adagolólapkák**, sűrűség-korrekcióval; A–D sor külön kimeneten, mátrix a szakaszszelepekkel): egy helyen a **FÚVÓKÁK egység** – szórótest rajza ISO színekkel, kézi A–D / automata, **csepp −/+ gomb** (1–6), diagram; fúvókánként *részt vesz az automatában*, a tiltott kombinációk és a max. együtt a diagramról; **automata váltás** átfedéssel (előbb az új BE); a főlapon a fúvókaszínek mutatják, melyik dolgozik |
| Hidraulika | **külön modul** (Waveshare ESP32-S3-ETH-8DI-8RO-C): szabadon beállítható séma – keretemelés, billentés, szárnybillentés, ingazár, kézi vonórúd, szabad funkciók, keretnyitás 1–4 szeleppel sorrendben; végállások, reteszelések, őrrelé – [hidraulika/README_HU.md](hidraulika/README_HU.md) (ISOBUS-kapcsolat; kezelés a terminál **Hidraulika** oldalán, AUX-N joystickkal és a webes felületen) |
| Kezelés | VT terminál, Wi-Fi web (telefon/tablet), **Windows-program** (Ethernet vagy Wi-Fi), OTA frissítés |
| Riasztások | nincs átfolyás, előírt érték nem tartható, nincs sebességjel, tartály alacsony/üres, szakaszszélesség-eltérés, nyomás min./max., nyomásszenzor hiba, TC / AgOpenGPS kapcsolat megszakadt, kimenetek letiltva, fúvóka a munkanyomáson kívül stb. |

## A terminál képernyői

A képek a generált object poolból készülnek (`docs/vt_preview/`), a jobb oldali oszlop a softkey-ek.

| Főképernyő (1. lap) | 2. softkey lap | Beállítás menü |
|---|---|---|
| ![](docs/vt_preview/01_fokepernyo.png) | ![](docs/vt_preview/01b_fokepernyo_2lap.png) | ![](docs/vt_preview/04_menu.png) |

| FÚVÓKÁK egység | Fúvókaváltás (diagram) | Diagnosztika (I/O) |
|---|---|---|
| ![](docs/vt_preview/08_fuvokak.png) | ![](docs/vt_preview/08b_fuvokavaltas_diagram.png) | ![](docs/vt_preview/06_diagnosztika_io.png) |

**Főképernyő softkey-lapok** (10 gombos terminál, 2 × 5; a lapváltó mindig a bal oszlop alján, körbe
lapoz, 15 s után vissza az 1. lapra; a gépen nem létező funkció helye üres marad):

| Lap | Jobb oszlop | Bal oszlop |
|---|---|---|
| 1. Munka | Főkapcsoló · + · − · 100% · AUTO/KÉZI | Szakasz 1–4 (vagy balról zár / balra nyit / jobbra nyit / jobbról zár) · Lapváltó |
| 2. Fúvóka, kiegészítők | Automata szakasz · Csepp + · Csepp − · Fúvókák · Előírt érték 1-2-3 | Bal szélszóró · Jobb szélszóró · Munkalámpa · – · Lapváltó |
| 3. Egyéb | Szakaszok egyenként · Számlálók · Tartály töltés · Beállítások | Lapváltó |

AUTO módban a +/− az előírt értéket lépteti (alapból ±10%), KÉZI módban a szabályzót mozgatja (nyomva
tartva folyamatosan).
**Beállítások:** 8 csoport – Kijuttatás · Gép · Fúvóka és nyomás · Szabályzó · Mérés, kalibrálás ·
Kimenetek · Szakaszolás, TC · Szerviz. Egyoldalas csoport rögtön az oldalt nyitja, a többi almenüt;
minden beállítás pontosan egy helyen van. Az általános gombok (beállítások, TC, AgOpenGPS, szimuláció,
diagnosztika, vissza, mentés…) ugyanazok a piktogramok, mint a vetőgépen és a szórón.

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
  Ugyanígy az AgOpenGPS szakaszai: csak a kézzel előválasztott szakaszokon belül kapcsolhatnak.
* **Balról zár:** a bal szélső nyitott szakasz zár (befelé haladva); **balra nyit:** a legbelső zárt
  szakasz nyit vissza kifelé. Jobbról ugyanígy.

A részletes paraméterlista: [docs/PARAMETEREK_HU.md](docs/PARAMETEREK_HU.md).

Fejlesztési lista és állapota: [docs/FEJLESZTESI_LISTA_HU.md](docs/FEJLESZTESI_LISTA_HU.md).

## Kalibrálás

**Átfolyásmérő (tartály mérlegeléssel)** – VT: Beállítások → Mérés, kalibrálás → Átfolyásmérő, vagy web: Kalibrálás.
1. Tartály feltöltése tiszta vízzel, mérlegelés → „Tömeg előtte”.
2. *Start*, főkapcsoló és minden szakasz BE (kalibrálás közben álló helyzetben is kijuttat).
3. Néhány száz liter kijuttatása (ne fogyjon ki), *Stop*.
4. Újramérlegelés → „Tömeg utána” (vagy közvetlenül a liter), *Mentés*.
   `imp/l = impulzus / (tömegkülönbség / sűrűség)` – víznél a sűrűség 1,00.

**Kerékszenzor (100 m)** – VT: Beállítások → Mérés, kalibrálás → Sebesség. *Start* → végighaladás a kimért szakaszon →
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

| Panel | Környezet / fájl | Kimenetek | Ethernet |
|---|---|---|---|
| **ESP32S3 RCv1.7** (WROOM-1U, 16 MB, PSRAM nélkül) | `rcv17_16mb` → `PERMETEZO_RCV17_16MB_…` | PCA9685 8 szelep, H-híd + Cytron | W5500 |
| AgIsoAuxInputs ESP32-S3R8N8 (8 MB) | `agisoaux_8mb` → `PERMETEZO_AGISOAUX_8MB_…` | nincs (számolt értékek) | nincs |

RCv1.7 lábkiosztás és bekötés: [docs/HARDVER_RCV17_HU.md](docs/HARDVER_RCV17_HU.md).
**Az RCv1.7 első feltöltése előtt a flash VDD_SPI eFuse-t 3,3 V-ra kell égetni** (GPIO45 → W5500 INT).
Új, nyers panelhez kész Windows-szkript: a kiadásban `RCV17_ELSO_FELTOLTES.zip` (eFuse ellenőrzés / égetés +
FULL firmware feltöltés), leírás: [docs/HARDVER_RCV17_HU.md](docs/HARDVER_RCV17_HU.md).

## Telepítés

### 1. A .bin fájlok letöltése
Minden `main` ágra küldés után a GitHub lefordítja a firmware-t, és a repó jobb oldalán a
**Releases → „Legújabb firmware”** alatt közvetlenül letölthető fájlként teszi közzé:

* `PERMETEZO_RCV17_16MB_v020_FULL_0x0.bin` / `…_OTA.bin` – RCv1.7 panel
* `PERMETEZO_AGISOAUX_8MB_v020_FULL_0x0.bin` / `…_OTA.bin` – AgIsoAuxInputs tesztpanel
* `PERMETEZO_WINDOWS_v020.exe` – Windows-program (telepítés nélkül fut)
* `…_FULL_0x0.bin` – USB-s telepítés, **0x0 címre**; `…_OTA.bin` – frissítés Wi-Fi-n
* `MANIFEST_*.json` – méretek, SHA256

(Ugyanezek ZIP-ben az Actions futás „Artifacts” részében is megvannak.)

### 2. Telepítés USB-n az Espressif oldalán (első alkalommal és bármikor később)
1. Chrome vagy Edge böngészőben: <https://espressif.github.io/esptool-js/>
2. A panel USB csatlakozóját (RCv1.7: natív micro-USB) kösd a géphez → **Connect** → válaszd a soros portot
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

A *Munka* fülön a szakaszok balról/jobbról, a szélszórók és a nyomás is, a *Tartály* fülön a
feltöltés és a számlálók, a *Rendszer* fülön az ISOBUS-diagnosztika, a panel nyers be- és kimenetei,
AgOpenGPS, AUX-N, lábkiosztás, beállítás-export/import, **OTA frissítés** és az eseménynapló.

### 3/b. Windows-program
`PERMETEZO_WINDOWS_vXXX.exe` (telepítés nélkül fut). Kapcsolódás Etherneten (AgIO hálózat, alap
**192.168.5.132**) vagy a vezérlő Wi-Fi-jén (**192.168.4.1**). A *Terminál* fül ugyanazt a
VT felületet mutatja, mint a terminál (egérrel, F1–F12 a softkey-ek), mellette *Diagnosztika*
(teljes állapot + AUX-N próbagombok), *Napló*, *Felvétel* (görbék, CSV, riasztáskori pillanatkép)
és *Rendszer* (OTA, export/import, lábkiosztás). A terminállal egyszerre is használható.

### 3/c. AgOpenGPS
Beállítások → Szakaszolás, TC → AgOpenGPS: *AgOpenGPS* = Igen, IP-cím (fix, alap 192.168.5.132, vagy DHCP).
Sebesség az AgOpenGPS-ből: Beállítások → Mérés, kalibrálás → Sebesség → *AgOpenGPS (Ethernet)*. Automata szakaszok az
AgOpenGPS-ből: *Auto szakasz forrás* = AgOpenGPS, és a főképernyőn az *Automata szakasz* gomb BE.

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
src/esp/                   ESP32 platform (CAN, impulzusbemenetek, kimenetek, NVS, Wi-Fi/web/OTA, Ethernet/AgOpenGPS)
windows/PermetezoVT/       Windows-program (C#, .NET 8): a virtuális VT (/api/vt, /api/pool) kirajzolása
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
  (pool feltöltés, értékfrissítés, softkey/gomb/beviteli események, szakaszok balról/jobbról, softkey lapok,
  menü- és FÚVÓKÁK navigáció, DDOP, TC-SEC, TC-GEO, DDOP újratöltés, szakaszonkénti X eltolás a DDOP-ban)
* `test_scaler` – a pool feltöltéskori méretezése (darabonként is, VT2 AUX-csere)

**Webes demó PC-n:** `cmake -S host -B build-host -DSPRAYER_WEB_DEMO=ON && cmake --build build-host`
majd `./build-host/web_demo` → <http://localhost:8080> (szimulált géppel). A Windows-program is
csatlakoztatható rá (`localhost:8080`).

## Biztonság és korlátok
* Fejlesztői prototípus, nem tanúsított ISOBUS ECU (gyártókód 0 = kísérleti). AEF-tanúsítvány nincs.
* A Wi-Fi jelszó az egyetlen védelem a beállítások és az OTA előtt – üzemszerű használat előtt
  erősebb hitelesítés kell.
* Kimenetek bekötése csak megfelelő teljesítményfokozattal, védelemmel és vészleállítással.
