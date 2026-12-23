#pragma once
#include "sprayer/sprayer.hpp"

namespace sprayer {
// First-use defaults for the output-free demo board only. Preserve user settings on restart.
inline void apply_demo_profile(Settings &s, Persistent &p, bool had_settings, bool had_persistent) {
    if (!had_settings) {
        s.speed_src = 3;  // simulated travel speed
        s.sim_flow = 1;
        s.press_src = 0;  // calculated pressure; no external sensor
    }
    s.out_enable = 0;     // demo board never drives implement outputs
    if (!had_persistent) p.tank_l = s.tank_size;
}
} // namespace sprayer
