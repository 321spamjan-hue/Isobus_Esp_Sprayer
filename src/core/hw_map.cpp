#include "sprayer/hw_map.hpp"
#include "sprayer/nozzles.hpp"

#include <algorithm>

namespace sprayer {

static std::uint32_t bit(int k) { return std::uint32_t{1} << k; }

ValveMap map_valves(const Settings &s, const Outputs &o, int output_count) {
    ValveMap m;
    output_count = std::clamp(output_count, 0, MAX_BOARD_OUTPUTS);
    const int main_k = s.main_out >= 1 && s.main_out <= output_count ? s.main_out - 1 : -1;
    m.main_index = main_k;
    if (main_k >= 0) m.used |= bit(main_k);
    const int edge_out[2] = {s.edge_l_mode ? s.edge_l_out : 0, s.edge_r_mode ? s.edge_r_out : 0};
    for (int side = 0; side < 2; ++side) {
        const int k = edge_out[side] - 1;
        if (k < 0 || k >= output_count || ((m.used >> k) & 1u)) continue;   // ütköző kiosztás: kimarad
        m.edge_index[side] = k;
        m.used |= bit(k);
    }
    const int rows = holder_rows(s);
    const int row_out[4] = {s.noz_out_a, s.noz_out_b, s.noz_out_c, s.noz_out_d};
    for (int r = 0; r < rows && rows > 1; ++r) {
        const int k = row_out[r] - 1;
        if (k < 0 || k >= output_count || ((m.used >> k) & 1u)) continue;
        m.row_index[r] = k;
        m.used |= bit(k);
    }
    if (s.light_out >= 1 && s.light_out <= output_count && !((m.used >> (s.light_out - 1)) & 1u)) {
        m.light_index = s.light_out - 1;
        m.used |= bit(m.light_index);
    }
    int section = 0;
    for (int k = 0; k < output_count; ++k) {
        if ((m.used >> k) & 1u) continue;   // főelzáró, szélszóró, fúvókasor, lámpa
        if (section >= s.section_count || section >= MAX_SECTIONS) break;
        m.section_of[k] = section + 1;
        m.used |= bit(k);
        ++section;
    }
    m.sections_mapped = section;
    if (!s.out_enable) return m;
    if (main_k >= 0 && o.main_valve) m.on |= bit(main_k);
    for (int side = 0; side < 2; ++side)
        if (m.edge_index[side] >= 0 && ((o.edge >> side) & 1u)) m.on |= bit(m.edge_index[side]);
    for (int r = 0; r < 4; ++r)
        if (m.row_index[r] >= 0 && ((o.rows >> r) & 1u)) m.on |= bit(m.row_index[r]);
    if (m.light_index >= 0 && o.light) m.on |= bit(m.light_index);
    for (int k = 0; k < output_count; ++k) {
        const int sec = m.section_of[k];
        if (sec > 0 && (o.section_mask >> (sec - 1)) & 1u) m.on |= bit(k);
    }
    return m;
}

void valve_channel_levels(const Settings &s, bool on, bool &first_high, bool &second_high) {
    bool drive = false, other = false;
    if (s.valve_wiring == 0) {
        // kétvezetékes: nyit = drive H / other L, zár = drive L / other H
        drive = on;
        other = !on;
    } else {
        // egyvezetékes: csak nyitáskor kap tápot, a pár másik fele mindig L
        drive = on;
        other = false;
    }
    if (s.valve_invert) std::swap(drive, other);
    first_high = drive;
    second_high = other;
}

void main_valve_levels(const Settings &s, bool open, bool &first_high, bool &second_high) {
    const bool active = open != (s.main_invert != 0);
    first_high = active;
    second_high = s.main_mode == 0 ? !active : false;   // polaritásváltós: zárásnál fordított polaritás
}

int board_output_count(const Settings &s, int base) {
    return std::min(MAX_BOARD_OUTPUTS, base * (1 + std::clamp(static_cast<int>(s.io_ext), 0, 3)));
}

RegulatorDrive regulator_drive(const Settings &s, const Outputs &o) {
    RegulatorDrive d;
    if (!s.out_enable) return d;
    d.enable = true;
    if (!o.reg_active) return d;
    const float pct = std::clamp(o.reg_pwm_pct, 0.0f, 100.0f);
    if (s.reg_type == 0) {
        if (o.reg_dir_level) d.in1_pct = pct;
        else d.in2_pct = pct;
    } else {
        d.in1_pct = pct;
    }
    return d;
}

} // namespace sprayer
