// Az AgIsoStack++ LockFreeQueue több író szálas használata (tools/patch_agisostack.py).
//
// A CANHardwareInterface a küldendő CAN kereteket ebbe a sorba teszi, és nálunk több szál ír bele
// egyszerre (a CAN frissítő szál: ETP adatcsomagok; a VT kliens saját szála: maintenance, parancsok;
// minden más send_can_message hívó). Az eredeti push zár nélkül olvassa és írja a writeIndex-et, így két
// egyidejű push ugyanarra a helyre írhat: az egyik keret elveszik (a VT-n „bad sequence number”).
// A teszt több szálról nagyon sok elemet tol át egy kis soron, egy olvasó szál folyamatosan kiveszi
// őket; minden elemnek pontosan egyszer kell megérkeznie. Javítás nélkül ez (legalább esetenként) elbukik.
#include <isobus/utility/thread_synchronization.hpp>

#include <atomic>
#include <cstdint>
#include <cstdio>
#include <thread>
#include <vector>

namespace {

constexpr int WRITERS = 4;
constexpr std::uint32_t PER_WRITER = 200000;
constexpr std::size_t QUEUE_SIZE = 64;   // jóval kisebb, mint az összes elem: a sor sokszor megtelik
constexpr int ROUNDS = 20;

// Egy kör: hány elem veszett el és hány jött duplán / hibásan.
bool run_round(int round, std::uint64_t &lost, std::uint64_t &dup) {
    LockFreeQueue<std::uint32_t> q(QUEUE_SIZE);
    const std::uint32_t total = WRITERS * PER_WRITER;
    std::vector<std::uint8_t> seen(total, 0);
    std::atomic<bool> writers_done{false};
    std::atomic<int> start{0};

    std::thread reader([&] {
        std::uint32_t v = 0;
        for (;;) {
            if (q.peek(v)) {
                q.pop();
                if (v < total) {
                    if (seen[v] < 255) ++seen[v];
                } else {
                    ++dup;   // érvénytelen érték (felülírt / szakadt elem)
                }
            } else if (writers_done.load(std::memory_order_acquire)) {
                if (!q.peek(v)) break;   // a lezárás után már semmi sem jön
            } else {
                std::this_thread::yield();
            }
        }
    });

    std::vector<std::thread> writers;
    for (int w = 0; w < WRITERS; ++w) {
        writers.emplace_back([&, w] {
            start.fetch_add(1);
            while (start.load() < WRITERS) {
            }
            for (std::uint32_t i = 0; i < PER_WRITER; ++i) {
                const std::uint32_t v = static_cast<std::uint32_t>(w) * PER_WRITER + i;
                while (!q.push(v)) std::this_thread::yield();   // tele: újra (a sor sosem nyel el elemet)
            }
        });
    }
    for (auto &t : writers) t.join();
    writers_done.store(true, std::memory_order_release);
    reader.join();

    std::uint64_t l = 0, d = 0;
    for (std::uint32_t i = 0; i < total; ++i) {
        if (seen[i] == 0) ++l;
        else if (seen[i] > 1) d += seen[i] - 1u;
    }
    lost += l;
    dup += d;
    std::printf("  %d. kör: %u elem, elveszett %llu, többször %llu\n", round, total,
                static_cast<unsigned long long>(l), static_cast<unsigned long long>(d));
    return l == 0 && d == 0;
}

} // namespace

int main() {
    std::printf("LockFreeQueue: %d író szál x %u elem, sor mérete %zu, %d kör\n", WRITERS, PER_WRITER, QUEUE_SIZE,
                ROUNDS);
    std::uint64_t lost = 0, dup = 0;
    bool ok = true;
    for (int r = 1; r <= ROUNDS; ++r) ok = run_round(r, lost, dup) && ok;
    if (!ok) {
        std::printf("HIBA: a több író szálas push elemeket veszít / ismétel (elveszett %llu, többször %llu) – "
                    "nincs alkalmazva a tools/patch_agisostack.py javítás?\n",
                    static_cast<unsigned long long>(lost), static_cast<unsigned long long>(dup));
        return 1;
    }
    std::printf("OK: minden elem pontosan egyszer érkezett meg\n");
    return 0;
}
