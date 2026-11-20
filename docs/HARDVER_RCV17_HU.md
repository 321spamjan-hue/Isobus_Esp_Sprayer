# ESP32S3 RCv1.7 panel (AgOpenGPS Rate Controller)

Tervezők: Vági Ferenc / Gunics Balázs. Modul: ESP32-S3-WROOM-1U, 16 MB flash, **PSRAM nincs**.
Firmware-környezet: `rcv17_16mb` → kiadási fájlok: `PERMETEZO_RCV17_16MB_vXXX_FULL_0x0.bin` / `_OTA.bin`.

## Első feltöltés új, nyers panelre (eFuse 3,3 V)

A GPIO45 strapping láb a W5500 INT-re kötött: az INT induláskor magas, ezért a nyers panel a 3,3 V-os
flash-t 1,8 V-ról próbálja járatni – nem indul, és a böngészős feltöltő sem tud írni rá. A flash
feszültségét egyszer, véglegesen eFuse-zal 3,3 V-ra kell égetni. Ehhez kész Windows-szkript van:

* a GitHub kiadásban: **`RCV17_ELSO_FELTOLTES.zip`** (forrás: `tools/rcv17_elso_feltoltes/`);
* kicsomagolás után tedd mellé a `…RCV17_16MB_vXXX_FULL_0x0.bin` fájlt, és indítsd az
  **`ELSO_FELTOLTES_RCV17.bat`**-ot (dupla katt);
* a szkript letölti az Espressif esptool / espefuse programot, kiválasztod a COM portot, letöltő módba
  teszed a panelt (BOOT nyomva → RESET → BOOT elenged), kiolvassa az eFuse-t, és ha kell, kétszeri
  megerősítés után beégeti (`set_flash_voltage 3.3V`); táp ki / be után feltölti a FULL firmware-t 0x0-ra;
* ha az eFuse már be van égetve (pl. a másik firmware-rel), csak feltölt. A Waveshare-fájlt nem engedi.

Kézzel: `python -m espefuse --chip esp32s3 --port COMx set_flash_voltage 3.3V`, táp ki / be, majd a
FULL fájl 0x0-ra (esptool vagy https://espressif.github.io/esptool-js/). Részletek: `tools/rcv17_elso_feltoltes/OLVASS_EL.txt`.

## Feltöltés

* **USB (natív micro-USB):** Chrome/Edge → https://espressif.github.io/esptool-js/ → Connect →
  `PERMETEZO_RCV17_16MB_vXXX_FULL_0x0.bin` a **0x0** címre → Program → RESET.
  (Ha nem csatlakozik: BOOT nyomva + RESET.) A FULL kép a beállításokat alapra állítja.
* **OTA:** Wi-Fi `PERMETEZO-xxxx` (jelszó `12345678`) → http://192.168.4.1 → Rendszer →
  Firmware frissítés → `…_OTA.bin`.

Az Arduino IDE beállításai (ESP32S3 Dev Module, 16 MB, DIO, PSRAM Disabled, USB CDC On Boot) az eredeti
RC_ESP32 firmware-hez kellenek; ez a firmware ESP-IDF-fel készül, ugyanezekkel a paraméterekkel
(16 MB, DIO, PSRAM nélkül, napló a natív USB-n).

## Lábkiosztás

| Jel | GPIO / eszköz | Használat a permetező firmware-ben |
|---|---|---|
| CAN TX / RX (ISOBUS, 250 kbit/s) | 17 / 16, MCP2562 | VT, TC, sebesség; 120 Ω lezárás jumperrel |
| Átfolyásmérő (Sensor0) | 21 | átfolyásmérő, felfutó él |
| Átfolyásmérő (Sensor1) | 47 | tartalék |
| Szabályzó H-híd (Sensor0 / F1) | IN1 = 15, IN2 = 7 | motoros szelep: irány szerint IN1 vagy IN2 PWM; arányos szelep / hidromotor: IN1 PWM |
| Második H-híd (Sensor1 / F2) | IN1 = 4, IN2 = 5 | tartalék (alacsony szinten) |
| Cytron engedélyező | 13 | a kimenetek engedélyezésekor magas |
| I2C | SDA 8, SCL 18 | 400 kHz |
| PCA9685 (0x40) | I2C | 8 szelepkimenet, kimenetenként két csatorna (2k nyit / 2k+1 zár) |
| ADS1115 (0x48) | I2C | AIN0–AIN3 (0–5 V és 4–20 mA): nyomásszenzor |
| PCF8574 (0x20) | I2C | nem használt (csak felismerés) |
| Áramszenzor (szakaszok / Cytron) | 6 / 14 (ADC) | diagnosztika |
| W5500 Ethernet | MISO 37, MOSI 35, SCLK 36, CS 38, INT 45, RST 48 | AgOpenGPS / Windows-program |
| Szabad lábak | IO1, IO2, IO3, IO9, IO10, IO11, IO12, IO46 | – |

## Szelepkimenetek

A PCA9685 16 csatornája 8 kimenetet ad; minden kimenet egy H-híd (két csatorna), az eredeti RC firmware
„PCA9685 paired” kiosztásával: **k. kimenet → 2(k−1) és 2(k−1)+1 csatorna**.

* **Kétvezetékes (irányváltós)** szelep: nyitva = első csatorna magas, zárva = második magas (folyamatos
  zárási polaritás, mint az eredeti firmware-ben).
* **Egyvezetékes** szelep: nyitva = első csatorna magas, zárva = nincs táp.
* **Háromvezetékes** szelep (állandó táp + vezérlőjel): a szelep + és − szála közvetlenül a tápra, saját
  biztosítékkal (a motor árama nem a panelen megy). A vezérlőszál a kimenet **1. lábára** (OUT1), a 2. láb
  szabadon marad. Nyitva = +12 V, zárva = GND – a H-híd mindkét állapotban hajt, a jel nem lebeg.
  Ha a szelep fordítva működik: **Szelepirány megfordítása**. Letiltott kimeneteknél / áramtalan panelnél a
  H-híd nagy impedanciás, a vezérlőszál lebeg; ha ilyenkor biztosan zárnia kell, kb. 10 kΩ a vezérlőszál és
  a zárójel (általában −) közé.
* **Szelepirány megfordítása:** a két csatorna szerepe felcserélődik.

Kiosztás (Beállítások → Kimenetek): a **főelzáró** a megadott kimenetre kerül (alapból a 8.), a
**szakaszok** sorban a többit kapják. 8 szakasz + főelzáró nem fér el (8 kimenet): ilyenkor a szabályzó
lehet a főelzáró, vagy a főelzáró kimenete „Nincs”.

**Főelzáró (v0.3.0):** saját üzemmód a szakaszkimenetektől függetlenül – *Polaritásváltós* (nyit: első
csatorna, zár: második csatorna, fordított polaritás) vagy *Csak kivezérlés* (nyitva = táp, zárva = nincs
táp) – és *Főelzáró inverz*.

**Második PCA9685 (I2C 0x41, v0.3.0):** Beállítások → Kimenetek → *I2C bővítő* = PCA9685 a 0x41 címen →
kimenet 9–16, ugyanazzal a kétcsatornás kiosztással (saját 8 H-híddal, pl. DRV8870). Az A0 címláb
magasra kötve adja a 0x41 címet; táp és SDA/SCL a panel I2C sorkapcsáról. Tandem / quattro fúvókatartónál
a fúvókasorok (A–D) kimenete is itt választható; egy sornyi elektromos tartó áramát (0,5–1 A/db) a H-híd
nem bírja – relé vagy MOSFET fokozat kell a kimenet után, légszelep mehet közvetlenül.

## Biztonság

* A **Kimenetek engedélyezése** alapból **Nem**: első indításkor a panel semmit nem kapcsol, a
  számított értékek csak a kijelzőn látszanak. Bekötés és ellenőrzés (Diagnosztika) után kapcsold be.
* Letiltott kimeneteknél a PCA9685 minden csatornája alacsony, a H-híd PWM 0, a Cytron tiltva.
* Újraindítás, OTA és gyári visszaállítás előtt minden kimenet kikapcsol.
* Első indításkor ezen a panelen az átfolyásmérő-szimuláció ki van kapcsolva.
