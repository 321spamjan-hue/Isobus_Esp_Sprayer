#pragma once
// A modul közös állapota (vezérlő feladat ↔ webszerver)
#include "hydro/hydro.hpp"

#include <cstdint>
#include <mutex>
#include <string>
#include <vector>

namespace app {

struct Shared {
    std::mutex lock;
    hydro::Controller ctl;
    hydro::Inputs in;
};

Shared &shared();
std::uint32_t now_ms();
/// beállítás szövegből: ellenőrzés, mentés, érvényesítés; hibánál semmi sem változik
bool apply_config(const std::string &text, std::vector<std::string> &errors);

} // namespace app
