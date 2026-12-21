# Fejlesztési lista

Felvétel: 2026-11-02. Megvalósítva a v0.2.0-ban (RCv1.7 panel), lent a részletek és a még nyitott pontok.

| # | Pont | Állapot |
|---|---|---|
| 1 | Nyomásszenzor kezelése / elméleti nyomás ISO fúvókából | ✅ kész |
| 2 | Szakaszok egyszerűbb kezelése | ✅ kész (balról/jobbról sorban; egyenként a Funkciókból) |
| 3 | AUX-N | ✅ kész |
| 4 | Szélszóró fúvóka | ✅ kész |
| 5 | Szakaszonkénti előre/hátra eltolás a geometriában | ✅ kész |
| 6 | Windows-program + UDP (AgOpenGPS) | ✅ kész |
| 7 | Diagnosztika | ✅ kész |
| 8 | Menü optimalizálása | ✅ kész |

## 1. Nyomás
- Beállítások → Nyomás és fúvóka: **Nyomás forrása** = elméleti / nyomásszenzor.
- Elméleti: a kijuttatott mennyiség / bekapcsolt fúvókák száma (bekapcsolt szélesség / fúvókatávolság)
  → `p = 3 bar × (q / q3bar)²`, ISO 01 … 10 (névleges átfolyás 3 baron).
- Szenzor: ADS1115 AIN0–3, feszültség 0 baron és a méréshatáron, méréshatár, nullpont-korrekció
  (Nullázás gomb), szenzorhiba-figyelés (a jel a tartományon kívül).
- Riasztás: min. (permetezés közben, 3 s) és max. (2 s) nyomás.
- Kijelzés: főképernyő (mért / elméleti), Nyomás oldal, Diagnosztika, web, Windows-program.

## 2. Szakaszok
- Főképernyő softkey-ek: **balról zár / balra nyit / jobbra nyit / jobbról zár** (a permetezőknél
  megszokott sorrend), ugyanez AUX-N-en és a weben.
- Egyenként: Funkciók → Szakaszok (vagy a weben a szakaszra koppintva).
- Nyitott kérdés: a szakaszokra koppintás a VT főképernyőjén (Button objektumokkal) – terminálfüggő,
  a tesztek után dönthető el.

## 3. AUX-N
Főkapcsoló (= főelzáró), dózis + / −, balról zár / balra nyit / jobbra nyit / jobbról zár, automata
szakasz, minden szakasz, bal / jobb szélszóró, AUTO/KÉZI, nyugtázás, 1–12. szakasz külön. A
hozzárendelés NVS-ben megmarad (eszközönként). VT2 terminálnál az AUX objektumok kicserélődnek.

**Touch Joystick címkék (v0.8.0; v0.8.1: ikonkészlet-jelzés, a közös funkciók is a permetező ikonjával; web: „Joystick címkék elküldve”):** a vetőgép V2 (2.6.1–2.6.2) mintájára a permetező elküldi a joysticknak
(PGN 0xFFA5, `protocol/aux_label_protocol.h` – hiteles példány a joystick repóban), melyik bemenetén melyik
funkciója van (katalógus: közös 1–9, permetező 150–175, hidraulika 200–225) és a kapcsolók állapotát. A
vetőgépnél kijavított hibák itt is ki vannak zárva (teszt: `tests/host/test_aux.cpp`): átállításkor a sorban
álló régi címke nem megy ki, a (újra)megjelenő joystick azonnal megkapja, egy bemeneten több funkciónál a
legutóbbi látszik, ciklusonként legfeljebb 4 keret.

## 4. Szélszóró fúvóka
Bal és jobb külön: nincs / önálló (gombbal, ha a főelzáró nyitva) / szakasszal együtt (a kiválasztott
szakasszal nyit). Kimenet választható (1–8). Főképernyőn a keret végén látszik, ha működik.

## 5. Szakasz eltolás
Beállítások → Szakasz eltolás: szakaszonként ± m (+ = előre) a keret vonalához képest. A DDOP-ban
szakaszonkénti X eltolásként megy a TC-nek (változáskor a DDOP újratöltődik).

## 6. Windows-program + UDP
- `PERMETEZO_WINDOWS_vXXX.exe`: a terminál felülete (virtuális VT), diagnosztika, napló, felvétel,
  OTA, export/import, lábkiosztás – Etherneten (192.168.5.132) vagy Wi-Fi-n (192.168.4.1).
- AgOpenGPS (UDP 8888/9999): sebesség, szakaszállapot (automata szakaszkapcsolás), festés.

## 7. Diagnosztika
VT: Beállítások → Szerviz → Diagnosztika (I/O) (v0.3.0-tól); web: Rendszer; Windows: Diagnosztika fül.

## 8. Menü
- Főképernyő legfeljebb 10 softkey (Müller BASIC 2 × 5).
- Funkciók oldal a ritkábban használtakhoz (érintőgombok + softkey-ek).
- Beállítások: 3 oszlopos rács, minden oldal egy érintéssel.

## Még nyitott / tesztre vár
- Terepi teszt az RCv1.7 panelen: szelepirány, PWM frekvencia a Cytronhoz, nyomásszenzor jelleggörbe.
- Szélszóró fúvóka mennyiségi korrekciója (jelenleg a szabályzás a szakaszszélességgel számol, a
  szélszóró átfolyását az átfolyásmérő méri).

---

# Következő ütem (feljegyzés: 2026-11-03) – megvalósítva a v0.3.0-ban

| # | Pont | Állapot |
|---|---|---|
| K1 | Főelzáró: polaritásváltós / csak kivezérlés + inverz | ✅ kész (Beállítások → Kimenetek) |
| K2 | Menü strukturálása | ✅ kész (8 csoport → oldalak, minden beállítás egy helyen) |
| K3 | AUX-N: 100%-ra visszaállás | ✅ kész (+ fúvóka automata) |
| K4 | Második I2C bővítő (PCA9685 0x41), 16 kimenet / 16 szakasz | ✅ kész (terepi teszt hátra) |
| K5 | Tandem / quattro fúvókatartó, automata fúvókaváltás | ✅ kész (terepi teszt hátra) |

### Megvalósítás röviden
- **K1:** `Főelzáró működése` = Polaritásváltós (zárásnál fordított polaritás) / Csak kivezérlés (nyitva = táp,
  zárva = nincs táp), `Főelzáró inverz`. A logika változatlan: az első szakasz indulásakor nyit, az utolsó
  leállásakor zár (főkapcsoló KI, nincs szakasz, sebesség a küszöb alatt → zár).
- **K2 – Beállítások menü:** Kijuttatás · Gép (gép, tartály, szakaszszélesség) · Fúvóka és nyomás (fúvóka/tartó,
  kombinációk, nyomás) · Szabályzó · Mérés, kalibrálás (sebesség, átfolyásmérő) · Kimenetek (kimenetek,
  szélszóró) · Szakaszolás, TC (geometria, eltolás, AgOpenGPS) · Szerviz (diagnosztika, szimuláció).
  Egyoldalas csoport rögtön az oldalt nyitja; vissza: oldal → csoport → menü. A **Funkciók** (3×3) a kezelés:
  automata/kézi, előírt érték, 100%, szakaszok egyenként, bal/jobb szélszóró, fúvókaváltás, számlálók, tartály
  töltés. A gépen nem létező funkció gombja és beállítósora rejtve (pl. szélszóró nélkül, egyes tartónál a
  fúvókaváltás, tandemnél a C/D fúvóka). A tartálytöltés csak a Funkciókban, a diagnosztika csak a Szervizben.
- **Ikonok:** a beállítások / TC / AgOpenGPS / szimuláció / diagnosztika / vissza / mentés / indítás stb. a
  vetőgéppel és a szóróval közös ESC piktogramok; a gépspecifikusak (szakaszok, mennyiség, szórókeret,
  szélszóró, fúvókatartó, gép, szabályzó) saját rajzok azonos stílusban.
- **K4:** `I2C bővítő` = PCA9685 a 0x41 címen → kimenet 9–16 (ugyanaz a kétcsatornás H-híd kiosztás). A
  kimenetválasztók 1–16-ig, a szakaszszám 16-ig, a diagnosztika 16 kimenetet mutat. Ha a bővítő nem válaszol:
  „I/O bővítők: HIBA”.
- **K5:** `Fúvókatartó` = Egyes / Tandem / Quattro; fúvóka A–D ISO; `Fúvókasor A–D kimenet` (mátrix: a sor
  kimenete a teljes keretre közös, a szakaszszelepek változatlanok); kombinációk egyenként tilthatók,
  `Max. együtt`; munkanyomás min./max.; `Csepp / fedés 1–6`; `Váltási átfedés` (ms, előbb az új BE, utána a
  régi KI); automata / kézi (kézi: A–D softkey-ek, Funkciók → Fúvókaváltás). Az elméleti nyomás a bekapcsolt
  fúvókák összegzett névleges átfolyásából számol. Riasztás, ha a szükséges nyomás 3 s-nál tovább a
  munkatartományon kívül esik. Diagram (VT, web): sebesség szerint melyik kombináció dolgozik az aktuális
  l/ha-nál.


## K1. Főelzáró kimenet működése
- Választható üzemmód: **polaritásváltós** (kétirányú: nyit / zár fordított polaritással) vagy
  **csak kivezérlés** (egyvezetékes: nyitva = táp, zárva = nincs táp) – a szakaszkimenetektől
  függetlenül állítható.
- **Inverz** beállítás (fordított működés).
- Logika: az **első szakasz indulásakor nyit**, az **utolsó szakasz leállásakor zár** (a mostani
  logikával egyezően, de ellenőrizni és dokumentálni).

## K2. Menü strukturálása
- A beállítások jelenleg egy lapos, 13 elemes rácsban vannak – átláthatatlan.
- Témakörök szerinti csoportosítás kell (pl. Kijuttatás · Gép és keret · Szabályzás és nyomás ·
  Sebesség és kalibrálás · Kimenetek és kiegészítők · Kapcsolatok (TC, AgOpenGPS) · Rendszer),
  csoporton belül aloldalakkal.

## K3. AUX-N: 100%-ra visszaállás
- Hiányzik az AUX funkciók közül a dózis-eltolás visszaállítása 100%-ra (rate_reset).

## K4. Második I2C bővítő (+8 szakasz)
- Második PCA9685 (pl. 0x41 cím, az eredeti RC firmware „PCAExt” mintájára) további 8 kimenetre,
  a meglévővel azonos kétcsatornás (H-híd) kiosztással.
- A jelenlegi RCv1.7 nyák: **8 kétvezetékes kimenet** (PCA9685 16 csatorna, kimenetenként 2 csatorna
  egy H-hídra). A bővítő saját 8 H-híddal kell.
- Ezzel 16 kimenet: a szakaszszám 12-ről 16-ra emelhető (a TC „condensed work state 1–16”
  közvetlenül kezeli). Kérdés: meddig érdemes I2C-vel bővíteni (lásd megjegyzés a válaszban).

## K5. Tandem / quattro fúvókatartós gép (fúvókatartós szakaszolás és fúvókaváltás)
- Szakaszolás a fúvókatartókkal (pneumatikus vagy elektromos), nem szakaszszelep-motorokkal.
- Kimenet-kiosztási változatok, pl. 8 kimenetnél:
  - tandem, soronként külön kimenet: 4 szakasz × 2 sor (+ főelzáró külön kimenet esetén kevesebb);
  - tandem, **sorváltó kimenettel**: főelzáró + 1 sorváltó (behúzva = B sor, elengedve = A sor) +
    6 szakasz; a szakaszok a sorváltó szerint az A vagy a B fúvókán permeteznek.
  - quattro: ugyanez 4 fúvókával (A, B, C, D és ezek kombinációi).
- **Fúvókatábla:** soronként ISO méret / típus, megengedett nyomástartomány.
- **Automatikus fúvókaváltás** a nyomástartomány szerint: így az l/ha mellett a **nyomás**
  (és vele a cseppméret / fedés) is garantált, és a munkasebesség-tartomány kitolódik.
  Tandemnél 3 állapot (A, B, A+B), quattrónál **15 aktív állapot** (+ a „semmi nem megy”):

  | # | A-B-C-D | # | A-B-C-D | # | A-B-C-D |
  |---|---|---|---|---|---|
  | 1 | 1-0-0-0 | 6 | 1-1-1-0 | 11 | 0-0-1-1 |
  | 2 | 0-1-0-0 | 7 | 1-1-1-1 | 12 | 1-0-1-0 |
  | 3 | 0-0-1-0 | 8 | 0-1-1-1 | 13 | 1-0-0-1 |
  | 4 | 0-0-0-1 | 9 | 0-1-1-0 | 14 | 1-1-0-1 |
  | 5 | 1-1-0-0 | 10 | 0-1-0-1 | 15 | 1-0-1-1 |

  A rendszer ezeket az összegzett átfolyás szerint sorba rendezi, és a nyomástartomány alapján lép
  közöttük. **Személyre szabható:** az egyes kombinációk egyenként tilthatók, és megadható, hogy
  legfeljebb hány fúvóka dolgozhat együtt (pl. csak 3).
- **Diagram:** sebesség függvényében melyik fúvóka(kombináció) aktív, és mekkora l/ha
  tartomány tartozik hozzá.
- **Váltási pont a kezelő döntése – „csepméret” csúszka (1–6):** a két szomszédos fúvóka
  közös (átfedő) sebesség-/nyomástartományát 6 részre osztjuk; a váltási határ ebben léptethető:
  - nagy fedés / nagy nyomás a cél → a lehető legkésőbbi váltás (a kisebb fúvóka kitartása);
  - nagy cseppméret a cél → a lehető leghamarabbi váltás (a nagyobb fúvóka korai belépése);
  - 1–6 között a kettő „keverhető”.
- **Váltáskor mindig átfedés:** először az új fúvóka kapcsol BE, utána a régi KI – ne maradjon
  permetezetlen rész.

### K5 – bekötési javaslat (tandem / quattro)
**A) Mátrix – javasolt:** szakaszonként hagyományos szakaszszelep (motoros, kétvezetékes) + a teljes
keretre soronként közös sorválasztó (A / B / C / D: pneumatikus tartónál soronként egy légszelep, vagy
soronként külön ellátóvezeték). Egy fúvóka akkor permetez, ha a szakasza ÉS a sora is BE.
- Tandem, 8 kimenet (jelenlegi nyák): **főelzáró + A sor + B sor + 5 szakasz**.
- Quattro, 8 kimenet: főelzáró + 4 sor + 3 szakasz – kevés; **16 kimenettel (második bővítő):
  főelzáró + 4 sor + 11 szakasz**.

**B) Tisztán fúvókatartós szakaszolás (nincs szakaszszelep):** minden szakasz minden sorának
tartócsoportja külön kimenet → szakasz × sor kimenet kell (tandem 8 kimeneten 4 szakasz, quattro 2).
Csak 16 kimenettel, nagyobb felbontásnál a CAN-es irány.

**Fontos:**
- Tandemnél **két külön sorkimenet (A és B)**, ne egy sorváltó (behúzva B / elengedve A): egy váltóval
  nincs A+B állapot, és nem valósítható meg a váltáskori átfedés (előbb az új BE, utána a régi KI).
- **Egy kimenet = egy terhelés:** a H-híd (DRV8870) két lába nem osztható szét két független
  egyvezetékes terhelésre (mindkét bemenet magas = fékezés, mindkét kimenet alacsony). Egyvezetékes
  eszközökkel (légszelep, elektromos tartó) is 8 független kimenet marad.
- **Áram:** légszelepek közvetlenül mehetnek; elektromos tartók jellemzően 0,5–1 A/db – egy kimenetre
  egy egész sor párhuzamosan túllépheti a DRV8870 tartós terhelhetőségét (kb. 2 A) → relé vagy
  MOSFET-es fokozat a kimenet után.
- Összegezve: ezen a nyákon tandemhez mátrix (főelzáró + A + B + 5 szakasz); quattróhoz mátrix a
  második bővítővel (főelzáró + 4 sor + 11 szakasz); egyedi fúvókánkénti vezérléshez CAN-es modulok.

---

# Következő ütem – v0.4 (feljegyzés: 2026-11-03 este) – megvalósítva a v0.4.0-ban (2026-11-12)

Állapot: L1–L12, a softkey lapok, a 4 × PCA9685 és a memória-takarékosítás kész (PC-s tesztek és ISOBUS
szimuláció zöld); terepi teszt hátra (AgOpenGPS festés, 3–4 PCA9685, munkalámpa, fúvóka-előnézet).

**Megvalósítás röviden**
- **AgOpenGPS:** a munkakapcsoló (PGN 234 főkapcsoló-bit) a kezelő főkapcsolója, nem a főelzáró – kezelt
  területen (minden szakasz KI) az AOG automatikája nem áll le. Automata módban a permetezőn kézzel lekapcsolt
  szakasz kézi KI-ként megy az AOG-nak (az se fessen), visszakapcsolva újra automata.
- **Gép profil:** Géptípus és Fúvókatartó a Gép oldalon; *Szakaszgombok a főlapon* = Automatikus / Egyenként /
  Léptető.
- **FÚVÓKÁK egység** (Beállítások → Fúvóka és nyomás → Fúvókák, vagy a főlap 2. lapjáról): szórótest rajza
  (ISO színek, méret, csepp a dolgozó alatt, AUTO jel); softkey: A–D, Automata, Csepp −/+, Diagram, Beállítás.
  A diagramról Csepp −/+ és a Kombinációk menü (tiltott kombinációk + max. együtt). Fúvókánként *részt vesz
  az automatában* (Igen / Nem).
- **Főlap:** fúvókaszínek a gép rajza mellett (automata váltásnál követi, nem permetezve az előnézetet mutatja);
  géprajz a géptípus szerint; szélszóró körvonal / kitöltött; a főkapcsoló képe kikerült; alsó sor: nyomás,
  szabályzás, eltérés.
- **Softkey lapok:** 3 lap a végleges kiosztás szerint, lapváltó a bal oszlop alján (körbe), 15 s után vissza az
  1. lapra; a gépen nem létező funkció helye üres. A Funkciók maszk megszűnt.
- **Munkalámpa:** kimenet a Kimenetek → Szélszóró, munkalámpa oldalon; gomb a 2. lapon, AUX-N.
- **Kimenetek:** *Kimeneti bővítő* = 0–3 db PCA9685 (0x41–0x43) → 8 / 16 / 24 / 32 kimenet, diagnosztika 32-ig.
- **AUX-N:** új funkciók a lista végén – Munkalámpa, Csepp +, Csepp −.
- **Memória:** a VT-gyorsítótár rendezett vektorban (~8 bájt / bejegyzés), a virtuális képernyő (Windows-program)
  15 s tétlenség után eldobja az állapotát; a beállítási JSON a nagyobb paraméterszámhoz is elfér.



| # | Pont | Értékelés |
|---|---|---|
| L1 | AgOpenGPS szakaszolás / festés hiba | **Hiba, javítandó.** Ok: a munkakapcsolót (PGN 234 főkapcsoló) a *főelzáró* állapotából küldjük. Ha az AOG minden szakaszt lekapcsol (kezelt terület), a főelzáró zár → „főkapcsoló KI” megy az AOG-nak → az AOG kikapcsolja az automata szakaszolást, kiérve nem indul újra. Javítás: a munkakapcsoló csak a kezelő főkapcsolójától függjön. Továbbá automata módban a permetezőn kézzel kapcsolt szakasz menjen át az AOG-ba (kézi KI / BE bit az adott szakaszra), hogy az AOG is aszerint fessen. |
| L2 | Fúvókatartó típusa a gép profiljában | Áthelyezés: *Fúvókatartó* (egyes / tandem / quattro) a **Gép** oldalra; a fúvókák (ISO) maradnak a Fúvóka és nyomás részben. |
| L3 | Fúvóka egység (egy helyen) | Egy „FÚVÓKÁK” maszk: sematikus szórótest (tandem / quattro), fúvókánként ISO szín, csepp a működő alatt, „A” jel automata módban; oldalt gombok: A, B, C, D (kézi), Automata, Csepp −/+, Diagram, Beállítás (fúvókánként ISO, részvétel az automatában, nyomástartomány, max. együtt). A diagram maszkon is Csepp −/+. A Funkciók és a Beállítások ugyanerre a maszkra visz (nincs két külön oldal). |
| L4 | Fúvókaszínek a főlapon | A gép rajza mellett kicsiben a fúvókák ISO színnel; a választott (dolgozó) kiemelve, automata váltásnál követi. Akkor is mutatja, amit a gép választana, ha nem szór (az aktuális sebességből és l/ha-ból). |
| L5 | Főlap: 100% és AUTO / KÉZI | Softkey a főlapra (a gombszám kérdés, lásd lent). |
| L6 | ≤ 4 szakasz: 1-2-3-4 gomb a főlapon | 4 szakaszig egyenkénti szakaszgombok a léptetők helyett, 4 fölött a léptető (balról zár / nyit …). Gép beállításnál választható (automatikus / egyenként / léptető). |
| L7 | Kiegészítők = csak softkey-ek a főlap fölött | A Funkciók nem külön maszk: a főlap marad, csak a softkey-sor cserélődik (Change Soft Key Mask). Itt is Csepp −/+. Ha nem fér ki: 2. oldal (a terminál lapoz). |
| L8 | Főlap alsó sor | A munkaszélesség és a fúvóka kikerül (rajz mutatja); marad: szabályzás %, nyomás (mért / elméleti), eltérés. |
| L9 | Munkalámpa | 1 kapcsolható kimenet (kimenet választható, mint a szélszóróknál), gomb a kiegészítők között (+ AUX-N). |
| L10 | Szélszóró jelzés | Engedélyezve, de nem szór: csak a legyező körvonala; szóráskor kitöltött kép. |
| L11 | Főkapcsoló kép és felirat | Kikerül a permetező rajza mellől (a softkey és az állapotsor mutatja). |
| L12 | Géprajz a geometria szerint | Önjáró (elöl / hátul keret), függesztett, vontatott – a gép típusa szerinti rajz a főlapon. |

### v0.4 – egyeztetett döntések (2026-11-04)
- Terminál: **10 softkey**. Az *Automata szakasz* gomb a főlapról a kiegészítők közé kerül (AUX-N-en megmarad).
- ≤ 4 szakasz: Gép beállítás → *Szakaszgombok a főlapon* = Automatikus (4-ig egyenként, fölötte léptető) /
  mindig egyenként / mindig léptető; alap: Automatikus.
- Fúvókák – **két külön dolog**:
  1. fúvókánként *Részt vesz az automatában* (Igen / Nem) – pl. 3 légbeszívásos + 1 folyékony műtrágyás
     fúvóka: ez utóbbi az automatában soha nem dolgozik, kézi módban választható;
  2. a nem engedett kombinációk (a mostani 15-ös lista + max. együtt) külön menüben, a diagram maszkról
     elérve.
- Csepp / fedés (1–6): **−/+ softkey** (±1 lépés) a fúvóka maszkon, a diagramon és a kiegészítők között.
- Fúvókaszín a főlapon egyes tartónál is (a sofőr lássa, mi van beállítva).
- **Softkey lapok a főlapon – VÉGLEGES (2026-11-12):** a Kiegészítők külön oldala megszűnik, a főlap maszkja
  marad, csak a softkey-sor lapoz. 10 gombos terminál, sorrend: jobb oszlop fentről le, bal oszlop fentről le;
  a **lapváltó mindig a bal oszlop alján**, „1/3” jelöléssel, **körbe lapoz** (1 → 2 → 3 → 1).

  | Lap | Bal oszlop (fentről le) | Jobb oszlop (fentről le) |
  |---|---|---|
  | 1. Munka | Szakasz 1 / balról zár · Szakasz 2 / balra nyit · Szakasz 3 / jobbra nyit · Szakasz 4 / jobbról zár · **Lapváltó** | Főkapcsoló · Mennyiség + · Mennyiség − · 100% · AUTO/KÉZI |
  | 2. Fúvóka, kiegészítők | Bal szélszóró · Jobb szélszóró · Munkalámpa · *(tartalék)* · **Lapváltó** | Automata szakasz · Csepp + · Csepp − · Fúvókák (rajz, diagram) · Előírt érték 1-2-3 |
  | 3. Egyéb | – · – · – · – · **Lapváltó** | Szakaszok egyenként · Számlálók · Tartály töltés · Beállítások · – |

  - Az 1. lap bal 4 gombja a Gép beállítás szerint szakaszgomb (≤ 4 szakasz) vagy léptető.
  - A gépen nem létező funkció helye **üres marad** (nem csúsznak a gombok) – a sofőr megszokja a helyeket.
  - **Visszaugrás:** a 2. / 3. lapról kb. 15 s tétlenség után a gombsor magától visszaáll az 1. lapra.
- **4 × PCA9685 (0x40–0x43) = 32 kimenet:** quattro + 12 szakasz már önmagában 17 kimenet (főelzáró + 4 sor
  + 12 szakasz), szélszórókkal, lámpával több. A szakaszok legfeljebb 16-ig maradnak (TC, AgOpenGPS).

- **Memória-takarékosítás** (a RAM a szűk keresztmetszet: ~300 kB belső, PSRAM ezen a panelen nem lehet,
  mert a GPIO35–37 a W5500-é): tömörebb VT-gyorsítótár (a VtUi cache), a virtuális képernyő (Windows-program)
  csak használatkor fusson, a nagyobb webes válaszok darabokban (mint a /api/schema javításnál).

---

# Elmélet – további gépfunkciók (nem része a v0.4-nek, 2026-11-05)

Cél: quattro tartós, 12 szakaszos gép teljes kezelése. Becsült kimenetigény: **28** (4 PCA9685-tel elfér).

| Funkció | Kimenet / bemenet |
|---|---|
| Főelzáró + 4 fúvókasor + 12 szakasz | 17 |
| Szélszóró bal / jobb, munkalámpa | 3 |
| Nyomószűrő-tisztítás (pneumatikus vagy elektromos szelep), keverőkör lekapcsolás | 2 |
| Keret emelés / süllyesztés | 1 (kétirányú) |
| Nyitás / csukás: nagy szárnyak együtt, bal kisszárny, jobb kisszárny (alap: az egész gép egyszerre, egyes szárnytagok tilthatók) | 3 (kétirányú) |
| Keret billentés jobbra / balra | 1 (kétirányú) |
| Vonórúd jobbra / balra | 1 (kétirányú) |
| Ventilátor fordulat: PWM arányos szelep vagy motoros szelep | a panel szabad F2 H-hídja (GPIO4/5) |
| Ventilátor fordulatszám-jel (szinte minden típuson van; impulzus/fordulat beállítható) | FLOW2 impulzusbemenet (GPIO47) |
| Vonórúd szög (potenciométer) | ADS1115 AIN1–3 |
| Keret biztosan nyitva / biztosan csukva végálláskapcsoló | 2 digitális bemenet (szabad GPIO vagy PCF8574, 12 V-hoz optó / osztó) |

- Hidraulika: csak az adott funkció szelepe nyit / zár (nincs külön rendszernyomás-szelep). Irányonként külön
  tekercsnél diódás bekötéssel egy H-híd kimenet kezeli a párt. Tekercsáram 1,5–2,5 A → relé / MOSFET fokozat.
- Biztonság: mozgás csak nyomva tartott gombra (VT, AUX-N), reteszelések (nyitás csak álló gépnél és emelt
  keretnél, végálláson leállás, permetezés csak „biztosan nyitva” jelnél).
- **Automata vonórúd (jövő):** a gyári (Müller) megoldásban a traktoron giroszkópos érzékelő van, a vonórúd
  szögét potenciométer adja. Nálunk a traktor elfordulási sebessége jöhet az AgOpenGPS-ből (GNSS / IMU irány),
  vagy saját giroszkóp modulból; ebből, a sebességből és a geometriából (vonópont – tengely távolság) számolható
  a kívánt vonórúdszög, és a szelep ezt szabályozza.

## Elmélet – külön hidraulika-modul (slave), 2026-11-05

A hidraulika és az automata vonórúd ne a fő panelt terhelje (RAM), és a biztonsági funkciók a fő
vezérlő hibájától függetlenül működjenek.

- **Panel:** Waveshare ESP32-S3-ETH-8DI-8RO-C (izolált CAN 120 Ω jumperrel, 7–36 V, 8 leválasztott bemenet,
  8 relé 10 A / 30 V DC, DIN-sínes doboz, GPIO tüskesor + I2C). Mellé kiegészítő panel:
  - további relék / MOSFET-kimenetek (a kétirányú funkciók irányonként 1-1 relét kérnek: 5 funkció = 10 relé;
    gyakori kapcsoláshoz – pl. automata billentés – MOSFET jobb; minden tekercsre szabadonfutó dióda);
  - PWM-es motorvezérlő (pl. Cytron) az arányos vonórúdszelephez;
  - ADS1115 a vonórúd-potenciométerhez.
- **Kommunikáció:** a meglévő ISOBUS buszon, saját ISOBUS-címmel, gyártói (proprietary) üzenetekkel (egy
  Working Set több tagja). Külön CAN busz nem kell (az ESP32-S3-ban egy CAN-vezérlő van).
- **Master – slave:**
  - master (fő panel): VT, gombok, AUX-N, web; a beállítások (geometria, kalibrálás) itt tárolódnak, induláskor
    és változáskor átmennek a modulra (a modul másolatot tart);
  - slave (modul): végrehajt; a vonórúd-szabályzás helyben fut (a giroszkóp adata közvetlenül hozzá jön CAN-en);
    állapot 10–20 Hz-en (szög, végálláskapcsolók, hibák).
- **Biztonság (a modulon):** mozgás csak nyomva tartott gombra (a master 100 ms-onként „még nyomva”, ha elmarad
  → stop); életjel ~300 ms – kiesésnél minden hidraulika le, a vonórúd tart / középre, hiba; reteszelések
  (végállások, nyitás csak álló gépnél) a modul saját döntése.
- **Frissítés:** a master frissíti CAN-en – webes Rendszer → „Modulok”: verzió + feltöltés; darabolva,
  ellenőrzőösszeggel, a modul tartalék partíciójára, sikertelen indulásnál visszaáll (mint az OTA). ~1 MB kb.
  1–2 perc 250 kbit/s-on. Indításkor verzió / protokoll egyeztetés: eltérésnél a master nem engedi a hidraulikát.
  A kiadásban mindkét .bin; első feltöltés USB-n.

## Hidraulikamodul – döntések (2026-12-15), 1. lépés kész (hidraulika/, v0.1.0)

- **Felosztás:** az RCv1.7 a permetezést, a **Waveshare ESP32-S3-ETH-8DI-8RO-C** a hidraulikát végzi (8 relé
  10 A, 8 optós bemenet a végállásoknak, izolált CAN). Az automata keretvezérlés és az automata vonórúd is erre
  a modulra kerül (kiegészítő panellel: arányos szelep PWM, analóg bemenetek) – a kézi hidraulika azért van itt,
  mert ugyanazokat a szelepeket mozgatják; egy modul, egy biztonsági lánc.
- **Szabadon beállítható séma** (nem egy géphez): van-e hidraulika; funkciónként vezérlés (nincs / irányonként
  tekercs / választószelep – irány a traktor karjáról), kimenetek, végállások, max. mozgásidő; közös
  nyomásszelep; nyitás 1–4 szeleppel (egész keret / belső+külső / belső+bal+jobb külső / mind külön),
  fokozatos sorrend; reteszelések (álló gép, emelt keret, egyszerre egy funkció).
- **A beállítás a modul saját webes felületén** (a séma ott tárolódik, ahol végrehajtódik – nincs
  szinkronizálás); a terminálon csak a kezelés és az állapot jelenik meg. A modul induláskor elküldi a
  funkciólistát a permetezővezérlőnek (2. lépés).
- **AUX-N:** minden hidraulikafunkció AUX-N funkció is lesz (irányonként nyomva tartós). Korlát: a pool
  AUX-listája rögzített, ezért a kiosztáskor az összes lehetséges hidraulikafunkció látszik.
- **Biztonság:** nyomva tartás (300 ms-on belül ismételt parancs), STOP-retesz, hibahatár végállással,
  **őrrelé** a tekercsek közös tápjában (a TCA9554 lefagyáskor megtartaná az állapotot), feladat-őrkutya.
- **2. lépés kész (modul v0.2.0, permetező v0.6.0):** saját ISOBUS-cím (Machine Control), Proprietary B
  üzenetek (PGN 0xFF5B parancs / életjel 100 ms, 0xFF5A állapot 100 ms + funkciólista kérésre), azonnali
  felengedés, link-vesztésnél elengedés; a permetező weboldalán Hidraulika fül. Virtuális CAN-es szimuláció
  (hydro_link_sim) a CI-ben.
- **3. lépés kész (permetező v0.7.0):** VT Hidraulika oldal (Müller-jelölések: hátulnézet, mozgó rész zöld,
  funkciósorok, üzenetsor), lapozható softkey-k a beállított funkciókból (4 funkció × 2 irány / lap), 1 s-os
  nyomva-tartás figyelés, AUX-N hidraulikafunkciók (26 db, nyomva tartós); a főlap 3. lapján belépés.
- **Később:** automata keretvezérlés, automata vonórúd (a modulon, kiegészítő panellel), modulfrissítés a
  permetezővezérlőn át.
- **Nyitott:** a GPIO47 (őrrelé életjel) hozzáférhetősége a panel tüskesorán; relébővítő típusa (most:
  TCA9554 / PCA9554, 0x21).

## Elmélet – automata vonórúd, 2026-11-05

- **Elfordulási sebesség forrása:** saját giroszkóp a traktoron (fő forrás) – BNO085 / BNO086 soros (RVC) módban,
  vagy SYD Dynamics TransducerM TM171 (kész doboz, gyári kalibrálás, UART, 5 V); a BNO055 nem ajánlott. Iránytű
  kikapcsolva (a traktor vasa miatt), nullázás álló gépnél, merev rögzítés a fülkében, eredeti modul, szűrt táp.
  Egy kis ESP32 küldi CAN-en (az ISOBUS kábelen). Igényesebb változat: autóipari ASM330LHH. A firmware többféle
  érzékelőt kezeljen.
- Az **AgOpenGPS** iránya / fordulása csak második, ellenőrző forrás (hosszú függőségi lánc: GNSS → PC → AgIO →
  hálózat; lassú, éles fordulásnál, álló helyzetben és tolatáskor gyenge). A két forrás tartós eltérése = hiba.
  Ha a GNSS vevő ISOBUS-on (NMEA 2000) küld „Rate of Turn”-t, az is használható.
- **Szabályzás:** a kívánt vonórúdszöget az ESP számolja a traktor fordulási sugarából (sebesség / elfordulási
  sebesség) és a geometriából (hátsó tengely → vonópont, vonópont → vonórúd csukló, csukló → permetező tengely),
  ezt zárt körben (potenciométer) tartja. Beállítás: követés erőssége, sebességhatár (fölötte középre zár),
  tolatás (középre zár), csak munkahelyzetben / automata módban.
- **Szelep:** arányos irányváltó, két tekercs (1,5–3 A), 100–200 Hz PWM + dither, H-híddal (polaritás + diódák
  választják a tekercset). A tekercs melegedését a zárt kör kiegyenlíti; árammérés opcionális.
- **Kalibrálás:** helyzet 3 ponton (bal végállás, közép, jobb végállás feszültsége + mechanikus szög), szoftveres
  végállás az ütköző előtt, lassítás a végállás közelében; mozgás: irányonkénti holtsáv (félautomata: a kitöltés
  lassú emelése, amíg a szög változik), max. kitöltés, felfutás, a mért sebességből a szabályzó alapértékei.
- **Hibafigyelés:** a potenciométer jele a kalibrált tartományon kívül, vagy vezérlésre nincs mozgás (szakadás,
  beragadás) → riasztás, megállás, kézi mód.

---

# Következő javítások (feljegyzés: 2026-11-13) – megvalósítva a v0.5.0-ban (2026-11-19)

Állapot: M1, M2, M3, M4, M6 kész (PC-s tesztek és ISOBUS szimuláció zöld), terepi teszt hátra. M5 (a saját
gép, tandem, 2 szakasz) = M6 beállítása: Gép → Fúvókatartó = Tandem, Szakaszok száma = 2, Szakaszolás módja =
A tartókkal → kimenetek: főelzáró (Kimenetek oldal), utána sorban 1A, 1B, 2A, 2B (Diagnosztika / web).

**Megvalósítás röviden**
- **M1:** Gép → *Cirkulációs kör* = Van / Nincs. Nincs: a szakaszok, fúvókasorok és szélszórók a főelzáró és
  a főkapcsoló állásától függetlenül a saját kiválasztásuk szerint állnak.
- **M2:** a főelzáró képén a kar nyitva a csővel párhuzamos, zárva keresztben (színek maradtak).
- **M3:** Gép → *Munkakapcsoló* = Nincs / NO / NC (WORK1, GPIO40, 300 ms pergésszűrés) és *Munkakapcs. → TC*.
  Munkán kívül a főelzáró zárva, főlap üzenet: „MUNKAKAPCSOLÓ: NINCS MUNKÁBAN”; AgOpenGPS munkakapcsoló-bit =
  főkapcsoló ÉS munkakapcsoló; web Rendszer: állapot.
- **M4:** a fúvókaválasztó listában az ISO méretek után a 81 TeeJet CP4916 lapka (CP4916-008 … -250, a gyári
  táblázat 3 bar oszlopa, √p szerint); a régi beállítások indexe változatlan. Lapka nyomás min. / max. (alap
  0,5–4 bar) – a kombinációk tartománya a típusok metszete; *Folyadék sűrűsége* (Nyomás oldal) az elméleti
  nyomásban és a fúvókaváltásban. A rajzokon a lapka sötétszürke „CP” felirattal, méret „CP 47”.
- **M6:** Gép → *Szakaszolás módja* = Szakaszszelepekkel / A tartókkal. Tartókkal: kimenet = szakasz ÉS sor,
  automatikus kiosztás a főelzáró / szélszóró / lámpa után (csak teljes szakasz), átfedéses váltás; web
  Rendszer: kimenetenként a funkció neve („Főelzáró”, „2B”, „3. szakasz”, „Lámpa”).


| # | Pont | Értékelés |
|---|---|---|
| M1 | Cirkulációs kör nélküli gépen a főelzáró zárásakor a szakaszok ne záródjanak | Most a szakaszkimenetek a főelzáróval együtt mindig zárnak (`section_mask = main_open ? on : 0`). Új beállítás a Gép oldalon: **Cirkulációs kör** = Van / Nincs. *Nincs:* a főelzáró zárásakor a szakaszszelepek a kiválasztott állapotukban maradnak (oda úgysem jut víz; kevesebb szelepmozgás, nincs nyomáslökés nyitáskor). *Van:* marad a mostani működés (a keringő víz miatt a szakaszokat is zárni kell). Ugyanez a fúvókasorokra (tandem / quattro) és a szélszórókra is. A főlapi színek (szürke = kész, de a főelzáró zárva) maradnak. **Egyeztetve (2026-11-15):** cirkuláció nélkül a főkapcsoló KI-nél sem kell zárniuk – a szakaszok csak a saját kiválasztásuk szerint mozognak. |
| M2 | Főlap: a főelzáró csap ikonja fordítva mutatja az állást | A logika jó (nyitva = zöld, zárva = piros), de a rajzon a karok fordítva állnak: a zöld (nyitott) képen a kar keresztben áll a csövön (ez a zárt golyóscsap jele), a piros (zárt) képen hosszában. Javítás: a két kép karállását felcserélni (nyitva: kar a csővel párhuzamos, zárva: keresztben); színek maradnak. |
| M3 | **Munkakapcsoló** (mint a vetőgépen) | Bemenet: **WORK1 – GPIO40** (optós, az RCv1.7-en; a vetőgép kiosztása szerint). Beállítás (Gép vagy Kimenetek → Bemenetek): *Munkakapcsoló* = Nincs / Van – NO (munkában zár) / Van – NC (munkában bont), és *a munkakapcsoló az automata szakaszolásnál (TC / AgOpenGPS) is feltétel* (Igen / Nem). Ha van: a permetezés (főelzáró nyitás), a terület- és mennyiségszámlálás feltétele; a főlapon és a diagnosztikán látszik az állapota; az AgOpenGPS-nek a munkakapcsoló-bit = főkapcsoló ÉS munkakapcsoló (fizikai jel, nem a szakaszokból számolt – így nem tér vissza a v0.4-ben javított hiba). |
| M4 | **TeeJet CP4916 adagolólapkák** a választható fúvókák közé | Fúvókánként (A–D) *Típus* = ISO laposszórású / CP4916 adagolólapka, és a méret: ISO 01–10 vagy CP4916-008 … -250 (81 méret, a táblázat: `docs/ref/teejet_cp4916_tablazat.png`, 0,5–4 bar, víz). A táblázat a négyzetgyökös törvényt követi (pl. -47: 1 bar 0,63, 4 bar 1,26 l/perc), így az elméleti nyomás és az automata váltás ugyanúgy számol, mint az ISO fúvókáknál. Megkülönböztetés: a rajzokon nem ISO szín, hanem szürke korong a méret számával (pl. „CP 47”). Mivel a lapka nyomástartománya más (0,5–4 bar), a munkanyomás-tartomány **fúvókánként** (vagy típusonként) kell. Folyékony műtrágyánál sűrűség-korrekció a nyomás- és átfolyás-számításban (pl. UAN 1,28 kg/l → ×0,88 átfolyás ugyanazon a nyomáson). |
| M5 | **Saját gép: tandem tartó, 2 szakasz** (javítva: nem 52) | Belefér a mostani panel 8 kimenetébe, bővítő és külön sorváltó panel nélkül. Két bekötés lehet: **(a) mátrix** (a mostani firmware ezt tudja): főelzáró + A sor + B sor + 2 szakaszszelep = 5 kimenet; **(b) tisztán tartós szakaszolás** (nincs szakaszszelep, a tartók kapcsolnak): főelzáró + 1A, 1B, 2A, 2B = 5 kimenet – ehhez új üzemmód kell: *Szakaszolás a tartókkal* = szakaszonként és soronként külön kimenet (kimenet = szakasz ÉS sor), átfedéses váltással. Mindkettő mellett marad hely szélszóróra és munkalámpára. Nyitott: melyik bekötés van a gépen. |
| M6 | **Szakaszolás a tartókkal** (új üzemmód – a saját gépen szakaszonként ÉS soronként külön vezérelhetők a tartók) | Gép → *Szakaszolás módja* = Szakaszszelepekkel (mátrix, mostani) / **A tartókkal (szakasz × sor kimenet)**. Utóbbinál kimenet = szakasz ÉS fúvókasor (pl. 2 szakasz tandem: 1A, 1B, 2A, 2B), a főelzáró külön. A kimenetek kiosztása automatikus (szakaszonként sorban A, B, C, D) vagy kézzel; a váltás átfedéssel (előbb az új sor BE az adott szakaszon), a szakasz KI = minden sora KI; cirkuláció nélkül a főelzáró zárásakor a tartók maradhatnak (M1). Kapacitás: 8 kimeneten tandem 3 / quattro 1 szakasz, 32 kimeneten tandem 15 / quattro 7 szakasz (főelzáróval). Diagnosztika és a főlap szakasz-színei változatlanok, a diagnosztikán a kimenet neve „2B” formában. |

**v0.8.2 – elveszett CAN keret a pool feltöltéskor (hidraulikamodul: v0.2.1):** a VT másodpercenkénti
Working Set Maintenance üzenete néha felülírt egy ETP adatcsomagot a küldősorban (az AgIsoStack
LockFreeQueue-ja csak egy író szálra biztonságos), a VT „bad sequence number” miatt bontotta a feltöltést.
Javítás fordításkor: `tools/patch_agisostack.py` + `host/CMakeLists.txt`, teszt: `test_lockfree_queue`
(CLAUDE.md). Közben: az RCv1.7 és az AgIsoAux környezet eddig 0.5.1-et jelzett a weben – most a valós verziót.

**v0.8.4 – automata zsírzó:** új kimenet (Beállítások → Kimenetek → Szélszóró, lámpa, zsírzó → Zsírzó kimenet).
Automata módban jár, ha legalább egy szakasz nyitva van (`outputs.section_mask`, a főelzárótól függetlenül: cirkulációs
körrel a szakaszok a főelzáróval zárnak, így a zsírzó is; anélkül a szakaszok szerint), mind zárva → áll. Gomb a 2.
softkey-lap korábban üres helyén (Automata → Kézi BE → Kézi KI, nem mentjük), weben a Munka fülön. A lámpa és a zsírzó
kimenete polaritásváltás nélkül hajt (1. láb +12 V, 2. láb GND) – kétvezetékes szelepbeállításnál eddig a lámpa KI
állapotban fordított polaritást kapott. Pool: a gomb az üres gomb helyét kapta, a képek a generátor végén → az AUX és
a softkey ID-k nem tolódtak.

