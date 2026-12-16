# Hidraulikamodul (Waveshare ESP32-S3-ETH-8DI-8RO-C)

A permetezővezérlő (RCv1.7) mellett a gép **hidraulikáját** hajtja végre: keretemelés, keretbillentés,
bal / jobb szárny billentés, ingazár, kézi vonórúd, két szabad funkció és a **keretnyitás** (1–4 szelep,
sorrendben). Szabadon beállítható séma: nem egy adott géphez készül.

**Felosztás:** az RCv1.7 a permetezést végzi, ez a modul a hidraulikát. Később ugyanide kerül az automata
keretvezérlés és az automata vonórúd (kiegészítő panellel).

| Lépés | Tartalom | Állapot |
|---|---|---|
| 1. | Modul firmware: séma beállítás a weben, kezelés nyomva tartással, végállások, reteszelések, őrrelé, relépróba | **kész (v0.1.0)** |
| 2. | Kommunikáció a permetezővezérlővel az ISOBUS-on (életjel, parancsok, állapot, funkciólista); a permetezővezérlő webes felületén **Hidraulika** fül | **kész (v0.2.0, permetező v0.6.0)** |
| 3. | Permetezővezérlő: VT Hidraulika oldal + AUX-N funkciók | **kész (permetező v0.7.0)** |
| később | Automata keretvezérlés, automata vonórúd, modulfrissítés a permetezővezérlőn át | terv |

## Használat

* Wi-Fi: **HIDRAULIKA-xxxx**, jelszó alapból `12345678` (a Rendszer oldalon módosítható), cím:
  **http://192.168.4.1**. (A permetezővezérlő Wi-Fi-je a 6-os, a modulé a 11-es csatornán van.)
* **Beállítás:** van-e hidraulika; funkciónként a vezérlés (*Nincs* / *Irányonként tekercs* /
  *Választószelep*), a kimenetek, a végálláskapcsolók és a max. mozgásidő; a nyitószelepek száma; a
  reteszelések; NO / NC bemenetek. A *Kimenetkiosztás* mutatja, melyik relé mit kapcsol (ütközésnél piros).
  Hibás beállítást a modul nem ment el – a hibák listáját kiírja.
* **Kezelés:** csak a beállított funkciók gombjai látszanak; minden mozgás csak **nyomva tartásig** tart.
  **STOP**: mindent leállít; utána minden gombot fel kell engedni.
* **Diagnosztika:** bemenetek (feszültség / működtetve), relék, CAN és sebesség, relépanel állapota.
  *Szerviz – relépróba*: egy relé addig húz be, amíg a gombot nyomod (csak ha semmi sem mozog).
* **Rendszer:** verzió, firmware frissítés (`HIDRAULIKA_WAVESHARE_16MB_vXXX_OTA.bin`), Wi-Fi jelszó, napló.

Első telepítés USB-n: Chrome / Edge → https://espressif.github.io/esptool-js/ →
`HIDRAULIKA_WAVESHARE_16MB_vXXX_FULL_0x0.bin` a **0x0** címre.

## A séma

| Funkció | Irány 1 / 2 | Megjegyzés |
|---|---|---|
| Keretemelés | Fel / Le | a „Fel” végállás = „keret felemelve” (a nyitás reteszeléséhez) |
| Keretbillentés | Balra / Jobbra | |
| Bal / jobb szárny billentés | Fel / Le | |
| Ingazár | Zár / Old | |
| Vonórúd (kézi) | Balra / Jobbra | az automata vonórúd később |
| Szabad funkció 1 / 2 | A / B irány | saját névvel (pl. „Markerkar”) |
| Nyitószelepek | Nyit / Csuk | a nyitási változat szerint |

**Vezérlés:** *Irányonként tekercs* – saját irányváltó szelep, két kimenet (soha nem kapcsol egyszerre).
*Választószelep* – egy kimenet, az olajat és az irányt a traktor kihelyezett szelepe adja (a kezelő a
traktor karját is működteti).

**Keretnyitás:**

| Nyitószelepek | Szelepek | Sorrend |
|---|---|---|
| 1 | az egész keret | – |
| 2 | belső tagok, külső tagok | nyitás: belső → külső; csukás: külső → belső |
| 3 | belső tagok, bal külső, jobb külső | a két külső együtt mozog |
| 4 | bal / jobb belső, bal / jobb külső | a két belső, majd a két külső együtt |

A *Nyitás* / *Csukás* gomb a sorrendet végzi: a következő fokozat akkor indul, ha az előző minden szelepe
elérte a végállását – végálláskapcsoló nélkül a max. mozgásidő után (a félbehagyott nyitás ideje megmarad,
a gomb újbóli nyomásakor folytatódik). Tagonként is mozgatható.

**Mozgásidő:** végálláskapcsoló nélkül a funkció a max. idő után megáll (*„a mozgásidő letelt”*), új
nyomásra újra indul. Végálláskapcsolóval a max. idő **hibahatár**: ha addig nem jön meg a végállás (szakadt
kapcsoló, beragadt szelep), a funkció hibára áll, a modul csipog; a gomb felengedése után újra próbálható.

**Reteszelések** (bekapcsolhatók): nyitás / csukás csak álló gépnél (a sebesség a traktor ISOBUS-
üzeneteiből jön; ha nincs sebességadat, a nyitás tiltva); csak felemelt keretnél (ehhez a keretemelés „Fel”
végálláskapcsolója kell); egyszerre csak egy funkció mozoghat (alapból be).

**Közös nyomásszelep:** ha a gépen van (pl. nyomás alá helyező / leválasztó szelep), minden mozgásnál
bekapcsol.

## Kapcsolat a permetezővezérlővel (ISOBUS)

* A modul saját ISOBUS-címet foglal (NAME: mezőgazdasági, permetező, *Machine Control*; a permetezővezérlővel
  azonos gyártókód – így ismerik fel egymást). A címet a Diagnosztika oldal mutatja.
* Gyártói üzenetek (Proprietary B): a vezérlő 100 ms-onként küldi a nyomva tartott parancsokat (ez egyben
  életjel), a modul 100 ms-onként az állapotát (mozgás, végállások, tiltások, hibák), és kérésre / beállítás-
  változáskor a **funkciólistát** (mi van beállítva, nevek). A vezérlő ebből rajzolja a kezelőgombokat.
* **Biztonság:** a gomb felengedése azonnal megy (a következő keretben); ha a vezérlő elhallgat, a modul a
  nyomva tartott parancsait 300 ms-on belül elengedi, 1 s után „nem válaszol”. A STOP mindkét felületről működik.
* A permetezővezérlő webes felületén megjelenik a **Hidraulika** fül, amint a modul a buszon van: ugyanazok a
  nyomva tartós gombok, végállások, állapot.

## Kezelés a terminálon (VT) és joystickkal (AUX-N)

* **Belépés:** a főlap 3. softkey-lapján a *Hidraulika* gomb (henger ikon) – csak akkor látszik, ha a modul
  indulás óta megjelent a buszon.
* **Hidraulika oldal** (a Müller SPRAYER-Controller szemléletével): fent a gép felülnézetben, a keret fejjel
  lefelé fordított „W” alakban félig nyitva (a tagok a tartály mellé csukódnak) – a mozgó tag zöld, mellette
  zöld nyíl (kifelé = nyit, befelé = csuk), a kinyitott (végálláson lévő) tag fehér. Alatta hátulnézetben a
  rácsos keret: emelés, billentés, szárnyak mozgása nyíllal. A nyitás softkey-ikonjai ugyanezt a felülnézetet
  használják, az emelés / billentés / szárny ikonjai a rácsos hátulnézetet. Alatta
  funkciónként egy sor (név, állapot: *mozog*, *fent / lent*, *nyitva / csukva*, *nincs sebesség*, *HIBA* …),
  legalul üzenetsor (miért nem mozog, STOP, a modul nem válaszol).
* **Softkey-k:** laponként 4 funkció, egymás alatt a két irány (pl. *Nyitás* / *Csukás*, *Fel* / *Le*); csak
  a modulon beállított funkciók jelennek meg, sorrend: keret nyitás/csukás, emelés, billentés, szárnyak,
  nyitószelepek, ingazár, vonórúd, szabad funkciók. Több lap esetén a bal alsó gomb lapoz (1/2, 2/2 …), a jobb
  felső vissza. A gombok **nyomva tartásig** működnek; ha a terminál 1 s-ig nem jelzi a nyomva tartást, a
  vezérlő elengedi.
* **AUX-N:** a terminál AUX hozzárendelés menüjében a hidraulikafunkciók is megjelennek (irányonként egy, nyomva
  tartós): emelés fel / le, billentés, bal / jobb szárny, ingazár, vonórúd, szabad funkciók, keret nyitás /
  csukás és az 1–4. nyitószelep. A kiosztó listában mindig az összes lehetséges funkció látszik (a pool
  rögzített); a gépen nem létezőhöz rendelt gomb nem csinál semmit.
* A pool ezzel kb. 300 kB lett (új ikonok): az első csatlakozáskor a terminál kicsit tovább tölti, utána a
  terminál tárolja.

**Próba (asztalon):** terminál + permetezővezérlő + modul egy buszon. A modul Diagnosztikáján: ISOBUS cím
van, *Permetezővezérlő: kapcsolódva*; a permetezővezérlő weboldalán a Hidraulika fülön a modulon beállított
funkciók látszanak; egy gombot nyomva a modul reléje behúz, felengedve azonnal elenged; a modul Wi-Fi-jét
vagy tápját bontva a vezérlőn „nem válaszol”.

## Bekötés

| Jel | Csatlakozó | Megjegyzés |
|---|---|---|
| ISOBUS (CAN) | CAN H / L (GPIO17 / 18) | 250 kbit/s, ugyanaz a busz, mint a permetezővezérlőé (lezárás: csak a busz két végén) |
| Végálláskapcsolók | DI1 … DI8 | optós bemenet, 5–36 V; NO vagy NC (Beállítás) |
| Hidraulikaszelepek | Relé 1 … 8 | a kiosztás a Beállítás oldalon |
| további szelepek | Relé 9 … 16 | TCA9554 / PCA9554 relépanel az I2C buszon, **0x21** cím (opcionális) |
| Őrrelé életjel | GPIO47 | lásd lent |
| Táp | 7–36 V DC | |

**Szeleptekercsek:** a relé COM kapcsa az **őrrelén keresztül** kapja a biztosított +12 V-ot, az NO kapocs
megy a tekercsre, a tekercs másik vége a testre. **Minden tekercsre szabadonfutó dióda** (pl. 1N5408,
katód a + felé), különben a relé érintkezője gyorsan elég. A panel reléi 10 A-esek; egy tekercs
jellemzően 1,5–2,5 A.

### Őrrelé (kötelező)

A panel reléit egy I2C-s bővítő kapcsolja, ami lefagyáskor **megtartja az utolsó állapotát**. Ezért a
tekercsek közös tápját egy külön **őrrelé** adja, amit csak a modul életjele tart behúzva:

* a GPIO47 **csak mozgás közben** ad 50 Hz-es négyszögjelet, és csak akkor, ha a relépanel válaszol;
* ha a program megáll, a jel állandó szintre áll → az őrrelé 0,1–0,2 s alatt elenged;
* a firmware feladat-őrkutyája 2 s elakadás után újraindítja a modult (induláskor minden relé elenged).

Egyszerű őráramkör (töltéspumpa, statikus jelre nem húz be):

```
GPIO47 ──┤├── C1 1 µF ──┬──|>|── D2 ──┬───────────── G  (N-MOSFET, 2,5 V-on is teljesen nyit: pl. AO3400)
                        │             │
                       D1 (anód a   C2 1 µF ║ R1 100 kΩ
                       GND-n)         │
GND ────────────────────┴─────────────┴───────────── S ── GND
                                                      D ── őrrelé tekercs (12 V) ── +12 V
                                                           (szabadonfutó dióda a tekercsen)
D1, D2: 1N4148 (a C2 kb. 2 V-ra töltődik – ezért kell alacsony küszöbű MOSFET) · az őrrelé munkaérintkezője: +12 V (biztosíték) → a 8 (16) szeleprelé COM kapcsa
```

Az életjel GPIO47-e a Waveshare panelen a TF-kártya foglalat MOSI lába is – a bekötés előtt ellenőrizd a
panel tüskesorán, hogy hozzáférhető-e (ha nem, más szabad lábra tehető, szólj).

## Fejlesztés

* Vezérlőmag (PC-n tesztelhető): `include/hydro/hydro.hpp`, `src/core/` – tesztek: `tests/test_hydro.cpp`
  (a fő projekt `host/CMakeLists.txt`-je fordítja: `ctest -R hydro`).
* ESP-réteg: `src/esp/` (relék, bemenetek, CAN, web, NVS), webes felület: `web/index.html`.
* Fordítás: `pio run -d hidraulika`; kiadás: `python build_release.py --env waveshare_hidraulika`.
* A beállítás `key=value` szövegként az NVS-ben (`hydro/cfg`); az ismeretlen kulcsokat kihagyja, így a
  későbbi verziók a régi beállítást is betöltik.
