#include "sprayer/sprayer.hpp"

#include <cstdlib>
#include <cstring>

namespace sprayer {
namespace {
const char *find_value(const char *json, const char *key) {
    if (!json || !key) return nullptr;
    const std::size_t klen = std::strlen(key);
    for (const char *p = std::strchr(json, '"'); p; p = std::strchr(p + 1, '"')) {
        if (std::strncmp(p + 1, key, klen) == 0 && p[1 + klen] == '"') {
            const char *q = p + 2 + klen;
            while (*q == ' ' || *q == '\t' || *q == '\n' || *q == '\r') ++q;
            if (*q != ':') continue;
            ++q;
            while (*q == ' ' || *q == '\t' || *q == '\n' || *q == '\r') ++q;
            return q;
        }
    }
    return nullptr;
}
} // namespace

bool json_get_string(const char *json, const char *key, std::string &out) {
    const char *v = find_value(json, key);
    if (!v || *v != '"') return false;
    out.clear();
    for (++v; *v && *v != '"'; ++v) {
        if (*v == '\\' && v[1]) ++v;
        out += *v;
    }
    return *v == '"';
}

bool json_get_number(const char *json, const char *key, double &out) {
    const char *v = find_value(json, key);
    if (!v) return false;
    if (std::strncmp(v, "true", 4) == 0) { out = 1; return true; }
    if (std::strncmp(v, "false", 5) == 0) { out = 0; return true; }
    if (*v == '"') ++v;
    char *end = nullptr;
    out = std::strtod(v, &end);
    return end != v;
}

bool apply_command(Sprayer &s, const std::string &c, double v, std::string &error) {
    const int iv = static_cast<int>(v);
    const float fv = static_cast<float>(v);
    if (c == "master") s.set_master(iv != 0);
    else if (c == "master_toggle") s.toggle_master();
    else if (c == "auto") s.set_auto(iv != 0);
    else if (c == "rate_step") s.rate_step(iv >= 0 ? +1 : -1);
    else if (c == "rate_reset") s.rate_offset_reset();
    else if (c == "preset") s.select_preset(iv);
    else if (c == "section") s.toggle_section(iv);
    else if (c == "all_sections") s.set_all_sections(iv != 0);
    else if (c == "sec_left_close") s.sections_from_left(true);
    else if (c == "sec_left_open") s.sections_from_left(false);
    else if (c == "sec_right_close") s.sections_from_right(true);
    else if (c == "sec_right_open") s.sections_from_right(false);
    else if (c == "sec_auto") s.set_param(P_tc_sec, s.settings().tc_sec ? 0.0f : 1.0f);
    else if (c == "edge") s.toggle_edge(iv);
    else if (c == "nozzle") s.nozzle_toggle(iv);
    else if (c == "nozzle_auto") s.nozzle_auto();
    else if (c == "droplet") s.droplet_step(iv);
    else if (c == "light") s.toggle_light();
    else if (c == "grease") s.grease_cycle();
    else if (c == "press_zero") {
        if (!s.pressure_zero()) { error = "Nullázás csak érvényes nyomásszenzor-jellel (Nyomás forrása: szenzor)"; return false; }
    }
    else if (c == "manual_step") s.manual_step(iv >= 0 ? +1 : -1);
    else if (c == "tank_set") s.tank_set(fv);
    else if (c == "tank_add") s.tank_add(fv);
    else if (c == "tank_full") s.tank_fill_full();
    else if (c == "reset_day") s.reset_day();
    else if (c == "ack") s.ack_alarms();
    else if (c == "equalize") s.set_param(P_sec_equal, 1.0f);
    else if (c == "flow_cal_start") s.flow_cal_start();
    else if (c == "flow_cal_stop") s.flow_cal_stop();
    else if (c == "flow_cal_cancel") s.flow_cal_cancel();
    else if (c == "flow_cal_before") s.flow_cal_set_weights(fv, s.status().flow_cal.weight_after_kg);
    else if (c == "flow_cal_after") s.flow_cal_set_weights(s.status().flow_cal.weight_before_kg, fv);
    else if (c == "flow_cal_liters") s.flow_cal_set_liters(fv);
    else if (c == "flow_cal_save") {
        if (!s.flow_cal_save()) { error = "A kalibrálás nem menthető (állítsd le, add meg a mennyiséget)"; return false; }
    } else if (c == "wheel_cal_start") s.wheel_cal_start();
    else if (c == "wheel_cal_stop") s.wheel_cal_stop();
    else if (c == "wheel_cal_cancel") s.wheel_cal_cancel();
    else if (c == "wheel_cal_pulses") s.wheel_cal_set_pulses(v < 0 ? 0u : static_cast<std::uint32_t>(v));
    else if (c == "wheel_cal_distance") s.wheel_cal_set_distance(fv);
    else if (c == "wheel_cal_save") {
        if (!s.wheel_cal_save()) { error = "A kerékkalibrálás nem menthető (előbb állítsd le)"; return false; }
    } else {
        error = "Ismeretlen parancs: " + c;
        return false;
    }
    return true;
}
} // namespace sprayer
