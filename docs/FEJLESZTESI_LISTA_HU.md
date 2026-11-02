# Fejlesztési lista (feljegyzés – még nincs megvalósítva)

Felvétel dátuma: 2026-11-02. Ezek a pontok csak fel vannak jegyezve, a firmware-ben még nincsenek benne.

## 1. Nyomásmérő szenzor és elméleti nyomás
- Beállítható legyen, hogy **van-e nyomásszenzor**.
- **Ha nincs szenzor:** a rendszer **elméleti nyomást számol** egy előre kiválasztott ISO méretű fúvókából
  (ISO színkód / méret, pl. 01, 015, 02, 025, 03, 04, 05…), a tényleges l/perc/fúvóka és a fúvókaosztás alapján.
- **Ha van szenzor:** a szenzor beállítható legyen (bemenet típusa, méréshatár, nullpont / kalibrálás,
  min/max riasztási határ).
- A nyomás látszódjon a főképernyőn és a weben.

## 2. Szakaszok egyszerűbb kezelése
- Jelenleg a szakaszok menüből érhetők el, és onnan kell visszalépni – ez nehézkes.
- Lehetséges megoldások:
  - a **főképernyőn a szakaszra kattintva** lehessen ki/be kapcsolni, vagy
  - a permetezőknél megszokott softkey-k: **balról zár / balról nyit** sorban, és ugyanez **jobbról**.

## 3. AUX-N (kiegészítő kezelőszerv) támogatás
AUX-N bemenetre kiosztható legyen:
- minden szakasz külön,
- balról zár / balról nyit, jobbról zár / jobbról nyit (sorban),
- főelzáró,
- dózis fel / le.

## 4. Szélszóró (határ-) fúvóka kiegészítőként
- A rendszer kezeljen szélszóró fúvókát (bal és/vagy jobb oldal).
- Mutassa a kijelző, hogy melyik működik.
- Választható legyen: **önállóan** kapcsolható, vagy **egy adott szakasszal együtt** megy.
- Ha együtt: kiválasztható, melyik szakasszal; ekkor csak akkor nyit, amikor az a szakasz is nyitva van.

## 5. Geometria: szakaszonkénti előre/hátra eltolás
- A geometriában szakaszonként megadható legyen az eltolás a munkaponthoz képest, ha a szakasz
  nem a keret vonalában van (sok gépen a keretgeometria miatt a középső rész máshol van).
- A TC-nek (DDOP) és a szakaszolásnak ezt figyelembe kell vennie – a szakaszolás pontossága miatt fontos.

## 6. Windows szoftver + UDP kapcsolat
- Ugyanúgy, mint a vetőgépes és a műtrágyaszórós projektnél: Windows-os program, UDP kapcsolaton.

## 7. Diagnosztika
- Ugyanolyan diagnosztika, mint a vetőgépes és a szórós projektnél (bemenetek, kimenetek, CAN/VT/TC állapot,
  impulzusok, szabályzó állapota).

## 8. Menü optimalizálása
- A VT-menü átszervezése, kevesebb lépés a gyakran használt funkciókhoz.
