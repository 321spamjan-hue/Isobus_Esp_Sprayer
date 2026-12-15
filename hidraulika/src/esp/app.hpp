#pragma once
// A modul közös állapota (vezérlő feladat ↔ webszerver)
#include "hydro/hydro.hpp"
#include "hydro/link.hpp"

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace app {

struct Shared {
    std::mutex lock;
    hydro::Controller ctl;
    hydro::Inputs in;
    hydro::link::CommandApplier applier;   ///< a permetezővezérlő parancsai
    std::uint8_t cfg_ver = 0;
};

Shared &shared();

/// ISOBUS-kapcsolat állapota (webes diagnosztikához)
struct BusDiag {
    bool started = false;
    const char *state = "–";
    int address = -1;
    bool controller = false;
    unsigned commands = 0;
};
BusDiag bus_diag();
std::uint32_t now_ms();
/// beállítás szövegből: ellenőrzés, mentés, érvényesítés; hibánál semmi sem változik
bool apply_config(const std::string &text, std::vector<std::string> &errors);

} // namespace app
