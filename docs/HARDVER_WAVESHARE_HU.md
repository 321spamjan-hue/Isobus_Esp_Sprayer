# Hardver: Waveshare ESP32-S3-ETH-8DI-8RO-C

Forrás: <https://www.waveshare.com/wiki/ESP32-S3-ETH-8DI-8RO-C>

* MCU: ESP32-S3-WROOM-1U-N16R8 – 16 MB flash, 8 MB oktális PSRAM, külső antenna
* Táp: 7–36 V DC a sorkapcson (vagy 5 V USB-C)
* Izolált CAN (TWAI), 120 Ω lezárás jumperrel
* 8 optocsatolt digitális bemenet, 8 relé (TCA9554 I/O bővítőn), RS485, Ethernet (W5500), RTC

## Lábkiosztás a firmware-ben

| Funkció | Csatlakozó | GPIO | Megjegyzés |
|---|---|---|---|
| CAN TX | CAN | 17 | 250 kbit/s ISOBUS |
| CAN RX | CAN | 18 | |
| Átfolyásmérő | DI1 | 4 | lefutó él, pergésszűrés 200 µs (max. ~5 kHz) |
| Kerékszenzor | DI2 | 5 | lefutó él, pergésszűrés 2 ms; 1 imp/fordulat is jó (periódusidő-mérés) |
| DI3–DI8 | | 6–11 | szabad (pl. későbbi külső főkapcsoló, munkahelyzet) |

A fenti kiosztás a `src/esp/board.hpp`-ban van egy helyen.

## Bemenetek bekötése
* A DI bemenetek optocsatoltak; a szenzor kimenetét a panel leírása szerinti szinttel kösd be
  (NPN/PNP és tápfeszültség ellenőrzése a szenzor adatlapján). 12 V-os szenzort **ne** köss
  közvetlenül az ESP32 lábára – a DI sorkapocs erre való.
* Ha nincs bekötve átfolyásmérő, hagyd bekapcsolva az *Átfolyás szimuláció* opciót.

## ISOBUS csatlakozás
* CAN_H / CAN_L a panel izolált CAN sorkapcsára; a lezárást (120 Ω jumper) csak akkor kapcsold
  be, ha a panel a busz egyik vége.
* Müller A csatlakozó (DB9) korábbi mérésed szerint: 1/2 CAN_L, 4/7 CAN_H, 3 CAN_GND – az adott
  kábelkötegen mindig ellenőrizd.
* Áramtalanítva a CAN_H–CAN_L közt kb. 60 Ω várható két lezárásnál.

## Kimenetek – szándékosan NINCSENEK definiálva
A firmware kiszámítja, de nem adja ki:
* főelzáró (kijuttatás / visszakeringetés)
* szakaszszelepek (1–12)
* szabályzó PWM (%) és DIR (motoros szelepnél), PWM frekvencia a beállításokból

Ezek a VT *Szimuláció / teszt* oldalán és a web *Rendszer → Kimenetek* paneljén látszanak. A
végleges hardvernél a PWM/DIR kimenethez MOSFET/H-híd fokozat, a szelepekhez megfelelő
teljesítménykimenet kell; a panel reléi PWM-re nem alkalmasak.
