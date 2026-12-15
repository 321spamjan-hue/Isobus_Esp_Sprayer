#pragma once
// ISOBUS (CAN) – 1. lépés: csak hallgatás, a traktor sebességüzeneteiből a gép sebessége.
// (A permetezővezérlővel folytatott forgalom – parancsok, állapot – a következő lépésben jön.)
#include <cstdint>

namespace can_bus {

struct Diag {
    bool started = false;
    const char *state = "–";
    std::uint32_t frames = 0;
    std::uint32_t speed_frames = 0;
    const char *speed_src = "–";   ///< melyik üzenetből jön a sebesség
};

bool start();
/// sebesség km/h-ban; false, ha 1 s óta nincs érvényes sebességüzenet
bool speed(float &kmh, std::uint32_t now_ms);
Diag diag();

} // namespace can_bus
