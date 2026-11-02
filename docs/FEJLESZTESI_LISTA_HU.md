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
VT: Funkciók → Diagnosztika (I/O); web: Rendszer; Windows: Diagnosztika fül.

## 8. Menü
- Főképernyő legfeljebb 10 softkey (Müller BASIC 2 × 5).
- Funkciók oldal a ritkábban használtakhoz (érintőgombok + softkey-ek).
- Beállítások: 3 oszlopos rács, minden oldal egy érintéssel.

## Még nyitott / tesztre vár
- Terepi teszt az RCv1.7 panelen: szelepirány, PWM frekvencia a Cytronhoz, nyomásszenzor jelleggörbe.
- Szélszóró fúvóka mennyiségi korrekciója (jelenleg a szabályzás a szakaszszélességgel számol, a
  szélszóró átfolyását az átfolyásmérő méri).
