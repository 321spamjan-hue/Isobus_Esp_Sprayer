#include "sprayer/nozzles.hpp"

#include "sprayer/sprayer.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstddef>

namespace sprayer {

// a kombinációk engedélyezése (comb1 … comb15) egymás utáni int32 mezők a Settings-ben
static_assert(offsetof(Settings, comb15) - offsetof(Settings, comb1) == 14 * sizeof(std::int32_t), "comb mezők");

int holder_rows(const Settings &s) { return s.holder_type == 2 ? 4 : (s.holder_type == 1 ? 2 : 1); }

static int row_index(const Settings &s, int row) {
    const std::int32_t idx[4] = {s.nozzle_iso, s.noz_iso_b, s.noz_iso_c, s.noz_iso_d};
    return idx[row < 0 ? 0 : (row > 3 ? 3 : row)];
}

float row_q3(const Settings &s, int row) {
    return nozzle_q3bar(row_index(s, row));
}


void combo_pressure_range(const Settings &s, std::uint8_t mask, float &pmin, float &pmax) {
    // a kombináció tartománya a benne lévő fúvókatípusok tartományának metszete (ISO laposszóró / CP4916 lapka)
    pmin = 0.0f;
    pmax = 1e9f;
    for (int r = 0; r < 4; ++r) {
        if (!((mask >> r) & 1u)) continue;
        const bool cp = nozzle_is_cp(row_index(s, r));
        pmin = std::max(pmin, cp ? s.cp_p_min : s.p_work_min);
        pmax = std::min(pmax, cp ? s.cp_p_max : s.p_work_max);
    }
    if (mask == 0) {
        pmin = s.p_work_min;
        pmax = s.p_work_max;
    }
    pmin = std::max(0.1f, pmin);
    pmax = std::max(pmin + 0.1f, pmax);
}

float mask_q3(const Settings &s, std::uint8_t mask) {
    float q = 0.0f;
    for (int r = 0; r < 4; ++r)
        if ((mask >> r) & 1u) q += row_q3(s, r);
    return q;
}

static int bits(std::uint8_t m) {
    int n = 0;
    for (; m; m &= static_cast<std::uint8_t>(m - 1)) ++n;
    return n;
}

int usable_combos(const Settings &s, NozzleCombo out[COMBO_COUNT]) {
    const int rows = holder_rows(s);
    const std::uint8_t row_mask = static_cast<std::uint8_t>((1u << rows) - 1u);
    const std::int32_t *enabled = &s.comb1;
    const std::uint8_t auto_rows = static_cast<std::uint8_t>((s.noz_auto_a ? 1u : 0u) | (s.noz_auto_b ? 2u : 0u) |
                                                             (s.noz_auto_c ? 4u : 0u) | (s.noz_auto_d ? 8u : 0u));
    const float dens = std::sqrt(s.liquid_density > 0.1f ? s.liquid_density : 1.0f);
    int n = 0;
    for (int i = 0; i < COMBO_COUNT; ++i) {
        const std::uint8_t m = COMBO_MASKS[i];
        if (m & ~row_mask) continue;                       // nincs ilyen sor a tartón
        if (rows > 1 && !enabled[i]) continue;             // a kezelő tiltotta
        if (bits(m) > s.noz_max && rows > 1) continue;     // túl sok fúvóka együtt
        if (rows > 1 && (m & ~auto_rows)) continue;        // olyan fúvóka, ami nem vesz részt az automatában
        NozzleCombo c;
        c.mask = m;
        c.number = static_cast<std::uint8_t>(i + 1);
        c.q3 = mask_q3(s, m);
        float pmin, pmax;
        combo_pressure_range(s, m, pmin, pmax);
        c.q_min = c.q3 * std::sqrt(pmin / 3.0f) / dens;   // a táblázat vízre szól (q ~ 1/√ρ)
        c.q_max = c.q3 * std::sqrt(pmax / 3.0f) / dens;
        out[n++] = c;
    }
    std::stable_sort(out, out + n, [](const NozzleCombo &a, const NozzleCombo &b) {
        if (std::fabs(a.q3 - b.q3) > 1e-4f) return a.q3 < b.q3;
        return bits(a.mask) < bits(b.mask);
    });
    // gyakorlatilag azonos átfolyás: a kevesebb fúvókás marad (a lista már így rendezett)
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (k > 0 && out[i].q3 <= out[k - 1].q3 * 1.02f) continue;
        out[k++] = out[i];
    }
    return k;
}

float combo_switch_point(const Settings &s, const NozzleCombo &lo, const NozzleCombo &hi, bool *gap) {
    const float a = hi.q_min, b = lo.q_max;   // közös tartomány: [a, b]
    if (a > b) {
        if (gap) *gap = true;
        return 0.5f * (a + b);
    }
    if (gap) *gap = false;
    const int d = s.droplet < 1 ? 1 : (s.droplet > 6 ? 6 : s.droplet);
    const float f = (static_cast<float>(d) - 0.5f) / 6.0f;   // 1 → korai (alul), 6 → késői (felül)
    return a + (b - a) * f;
}

float speed_for_flow(float q, float rate, float spacing) {
    if (!(rate > 0.1f) || !(spacing > 0.01f)) return 0.0f;
    return q * 600.0f / (rate * spacing);
}

const char *combo_name(std::uint8_t mask) {
    static const char *const NAMES[16] = {"-",   "A",   "B",   "A+B",   "C",   "A+C",   "B+C",   "A+B+C",
                                          "D",   "A+D", "B+D", "A+B+D", "C+D", "A+C+D", "B+C+D", "A+B+C+D"};
    return NAMES[mask & 0xF];
}

std::uint8_t NozzleSelector::select(const Settings &s, float q) {
    NozzleCombo list[COMBO_COUNT];
    const int n = usable_combos(s, list);
    if (n == 0) {
        // minden kombináció tiltva: az első automatában részt vevő fúvóka (vagy A)
        const std::uint8_t r[4] = {static_cast<std::uint8_t>(s.noz_auto_a), static_cast<std::uint8_t>(s.noz_auto_b),
                                   static_cast<std::uint8_t>(s.noz_auto_c), static_cast<std::uint8_t>(s.noz_auto_d)};
        current_ = 0x1;
        for (int k = 0; k < holder_rows(s); ++k)
            if (r[k]) {
                current_ = static_cast<std::uint8_t>(1u << k);
                break;
            }
        return current_;
    }
    int i = -1;
    for (int k = 0; k < n; ++k)
        if (list[k].mask == current_) i = k;
    if (i < 0) {
        // nincs érvényes jelenlegi: a váltási pontok szerinti helyére lép
        i = 0;
        while (i < n - 1 && q > combo_switch_point(s, list[i], list[i + 1])) ++i;
    } else {
        // szimmetrikus hiszterézis a váltási pont körül (ne kapcsolgasson a határon)
        while (i < n - 1 && q > combo_switch_point(s, list[i], list[i + 1]) * (1.0f + 0.5f * HYSTERESIS)) ++i;
        while (i > 0 && q < combo_switch_point(s, list[i - 1], list[i]) * (1.0f - 0.5f * HYSTERESIS)) --i;
    }
    current_ = list[i].mask;
    return current_;
}

std::string nozzles_json(const Settings &s) {
    NozzleCombo list[COMBO_COUNT];
    const int n = holder_rows(s) > 1 ? usable_combos(s, list) : 0;
    std::string out = "[";
    char buf[160];
    for (int i = 0; i < n; ++i) {
        const auto &c = list[i];
        const float lo = i > 0 ? combo_switch_point(s, list[i - 1], c) : c.q_min;
        const float hi = i < n - 1 ? combo_switch_point(s, c, list[i + 1]) : c.q_max;
        std::snprintf(buf, sizeof(buf), "%s{\"m\":%u,\"n\":\"%s\",\"q3\":%.3f,\"qmin\":%.3f,\"qmax\":%.3f,\"lo\":%.3f,\"hi\":%.3f}",
                      i ? "," : "", static_cast<unsigned>(c.mask), combo_name(c.mask), static_cast<double>(c.q3),
                      static_cast<double>(c.q_min), static_cast<double>(c.q_max), static_cast<double>(lo),
                      static_cast<double>(hi));
        out += buf;
    }
    return out + "]";
}

} // namespace sprayer
