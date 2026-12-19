# Folyadékkijuttató (permetező) ISOBUS vezérlő – fejlesztési szabályok

* A kommunikáció magyarul megy (kód-megjegyzések, dokumentáció, commit üzenetek is).
* Hardvert nem égetünk / nem flashelünk: a felhasználó tölti fel (USB vagy OTA) és teszteli.
* Éles panel: ESP32S3 RCv1.7 (`rcv17_16mb`); hidraulikamodul: Waveshare ESP32-S3-ETH-8DI-8RO-C (`hidraulika/`).
* A VT-felület maradjon VT2- és VT3-kompatibilis; a pool objektum-ID-i ne tolódjanak (AUX-N hozzárendelések).
* A `SPRAYER_FW_VERSION` mindhárom környezetben ugyanaz legyen (a `build_release.py` ellenőrzi); minden
  kiadott változtatásnál emeld (a modulnál a `HYDRO_FW_VERSION`-t).

## AgIsoStack javítás (fordításkor)

* A rögzített AgIsoStack++ (3e37ba6) `LockFreeQueue::push`-a (a küldendő CAN keretek sora) csak egy író szálra
  biztonságos, nálunk több szál küld (CAN frissítő szál: ETP; VT kliens szál, `initialize(true)`: maintenance;
  minden `send_can_message` hívó) → elveszett keret, a VT „bad sequence number” miatt bontja a pool
  feltöltést. Javítás: `std::mutex` a sorban, a push teljes törzse zár alatt (a peek/pop egy olvasó szálé,
  zár nélkül marad; a `CAN_STACK_DISABLE_THREADS` ág érintetlen).
* Hol: `tools/patch_agisostack.py` (PlatformIO `extra_scripts = pre:`, a fő projektben és a `hidraulika/`-ban
  is), a PC-s buildben `host/CMakeLists.txt` (FetchContent után). Teszt: `tests/host/test_lockfree_queue.cpp`
  (javítás nélkül elbukik). A könyvtár forrását kézzel ne módosítsd.
* **AgIsoStack verzióváltáskor felül kell vizsgálni:** ha a minta nem illeszkedik, a fordítás leáll – nézd meg,
  javították-e a könyvtárban, és frissítsd vagy töröld a javítást (mindkét helyen).
* A szálkezelést nem kell átalakítani: a zár az általános javítás, mert több rész is több szálról küld.

## Ellenőrzés

* `python tools/gen_params.py` → `python tools/pool/generate_pool.py --preview` (paraméter / VT változásnál)
* host build: `cmake -S host -B build-host && cmake --build build-host -j && ctest --test-dir build-host`
  (test_core, test_aux, test_hydro, iop_check, isobus_sim, hydro_link_sim, lockfree_queue …)
* Push után a CI-nek (rcv17_16mb, agisoaux_8mb, waveshare_hidraulika) zöldnek kell lennie.
