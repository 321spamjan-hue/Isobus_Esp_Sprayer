"""
PlatformIO pre-build szkript: a rögzített AgIsoStack++ (platformio.ini lib_deps) LockFreeQueue::push
függvényét több író szálra biztonságossá teszi.

Miért: a CANHardwareInterface a küldendő CAN kereteket a LockFreeQueue-ba teszi, ami csak EGY író szálra
biztonságos (writeIndex olvasás -> buffer írás -> writeIndex írás, zár nélkül). Nálunk több szál ír bele:
a CAN frissítő szál (CANNetworkManager, ETP adatcsomagok), a VT kliens saját szála (initialize(true):
maintenance, parancsok) és minden más send_can_message hívó. Két egyidejű push ugyanarra a helyre ír,
az egyik keret elveszik - a VT a pool feltöltést (ETP) "bad sequence number" miatt bontja.

Javítás: egy std::mutex tag a sorban, a push teljes törzse lock_guard alatt. A peek/pop egyetlen olvasó
szálról megy (a CAN frissítő szál), az maradhat zár nélküli. A CAN_STACK_DISABLE_THREADS / ARDUINO ág
(egyszerű std::queue) érintetlen.

Ugyanez a javítás a PC-s buildben: host/CMakeLists.txt (agisostack_patch). Teszt:
tests/host/test_lockfree_queue.cpp (javítás nélkül elbukik).

Minden környezetnek saját könyvtár-másolata van (.pio/libdeps/<env>/); a már javított másolatot az új kód
alapján ismeri fel (idempotens). Ha a javítandó kód nincs meg (pl. más AgIsoStack commit), a fordítás
hibával leáll: ilyenkor nézd meg, javították-e a könyvtárban, és frissítsd vagy töröld a javítást.
"""
import pathlib

try:
    Import("env")  # noqa: F821 - a PlatformIO adja
except NameError:  # közvetlen futtatás / teszt
    env = None

REL = pathlib.Path("utility/include/isobus/utility/thread_synchronization.hpp")
MARK = "Isobus_Esp_Sprayer javítás"

PATCHES = [
    (
        "LockFreeQueue::push zár alatt",
        "\tbool push(const T &item)\n\t{\n\t\tconst auto currentWriteIndex = writeIndex.load(std::memory_order_relaxed);",
        "\tbool push(const T &item)\n\t{\n"
        "\t\t// " + MARK + " (tools/patch_agisostack.py): több író szál - a push zár alatt\n"
        "\t\tconst std::lock_guard<std::mutex> pushLock(pushMutex);\n"
        "\t\tconst auto currentWriteIndex = writeIndex.load(std::memory_order_relaxed);",
    ),
    (
        "LockFreeQueue::pushMutex tag",
        "\tconst std::size_t capacity; ///< The capacity of the circular buffer.\n",
        "\tconst std::size_t capacity; ///< The capacity of the circular buffer.\n"
        "\tstd::mutex pushMutex; ///< " + MARK + ": a push több író szálról is biztonságos\n",
    ),
]


def patch_text(text, where="?"):
    """A javított szöveg és az alkalmazott javítások neve. Hibánál SystemExit."""
    applied = []
    for name, old, new in PATCHES:
        if new in text:
            continue
        if text.count(old) != 1:
            raise SystemExit(f"patch_agisostack: '{name}' nem illeszkedik ({where}) - "
                             "változott a rögzített AgIsoStack commit? Nézd meg, javították-e a könyvtárban.")
        text = text.replace(old, new)
        applied.append(name)
    return text, applied


def patch_file(path):
    path = pathlib.Path(path)
    text = path.read_text(encoding="utf-8")
    new, applied = patch_text(text, str(path))
    if applied:
        path.write_text(new, encoding="utf-8")
        print(f"patch_agisostack: {', '.join(applied)} -> {path}")
    return applied


def patch_library():
    libdeps = pathlib.Path(env.subst("$PROJECT_LIBDEPS_DIR")) / env.subst("$PIOENV")  # noqa: F821
    headers = list(libdeps.glob("*/" + REL.as_posix()))
    if not headers:
        raise SystemExit(f"patch_agisostack: az AgIsoStack nem található itt: {libdeps}")
    for h in headers:
        patch_file(h)


if env is not None:
    patch_library()
elif __name__ == "__main__":
    import sys
    for p in sys.argv[1:]:
        patch_file(p)
