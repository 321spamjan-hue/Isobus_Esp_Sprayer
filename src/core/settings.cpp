#define SPRAYER_PARAMS_IMPLEMENTATION
#include "sprayer/settings.hpp"

#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace sprayer {
namespace {

float *fptr(Settings &s, const ParamDef &d) {
    return reinterpret_cast<float *>(reinterpret_cast<std::uint8_t *>(&s) + d.offset);
}
const float *fptr(const Settings &s, const ParamDef &d) {
    return reinterpret_cast<const float *>(reinterpret_cast<const std::uint8_t *>(&s) + d.offset);
}
std::int32_t *iptr(Settings &s, const ParamDef &d) {
    return reinterpret_cast<std::int32_t *>(reinterpret_cast<std::uint8_t *>(&s) + d.offset);
}
const std::int32_t *iptr(const Settings &s, const ParamDef &d) {
    return reinterpret_cast<const std::int32_t *>(reinterpret_cast<const std::uint8_t *>(&s) + d.offset);
}
char *sptr(Settings &s, const ParamDef &d) {
    return reinterpret_cast<char *>(&s) + d.offset;
}
const char *sptr(const Settings &s, const ParamDef &d) {
    return reinterpret_cast<const char *>(&s) + d.offset;
}

float clampf(float v, float lo, float hi) {
    if (!(v == v)) return lo; // NaN
    return v < lo ? lo : (v > hi ? hi : v);
}

float quantize(float v, float step) {
    if (step <= 0.0f) return v;
    return std::round(v / step) * step;
}

bool is_section_width(int id) {
    return id >= P_sec_w1 && id < P_sec_w1 + MAX_SECTIONS;
}

void append_number(std::string &out, double v, int decimals) {
    char buf[48];
    if (decimals < 0) decimals = 0;
    if (decimals > 6) decimals = 6;
    std::snprintf(buf, sizeof(buf), "%.*f", decimals, v);
    out += buf;
}

} // namespace

std::string json_escape(const char *text) {
    std::string r;
    if (!text) return r;
    for (const unsigned char *p = reinterpret_cast<const unsigned char *>(text); *p; ++p) {
        switch (*p) {
        case '"': r += "\\\""; break;
        case '\\': r += "\\\\"; break;
        case '\n': r += "\\n"; break;
        case '\r': r += "\\r"; break;
        case '\t': r += "\\t"; break;
        default:
            if (*p < 0x20) r += ' ';
            else r += static_cast<char>(*p);
        }
    }
    return r;
}

Settings default_settings() {
    Settings s;
    std::memset(&s, 0, sizeof(s));
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i) {
        const ParamDef &d = PARAMS[i];
        switch (d.kind) {
        case ParamKind::Float: *fptr(s, d) = d.def; break;
        case ParamKind::Str: std::snprintf(sptr(s, d), static_cast<std::size_t>(d.max) + 1, "%s", d.def_str); break;
        default: *iptr(s, d) = static_cast<std::int32_t>(d.def); break;
        }
    }
    normalize(s);
    return s;
}

int param_find(const char *key) {
    if (!key) return -1;
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i)
        if (std::strcmp(PARAMS[i].key, key) == 0) return i;
    return -1;
}

float param_get(const Settings &s, std::uint16_t id) {
    if (id >= PARAM_COUNT) return 0.0f;
    const ParamDef &d = PARAMS[id];
    switch (d.kind) {
    case ParamKind::Float: return *fptr(s, d);
    case ParamKind::Str: return 0.0f;
    default: return static_cast<float>(*iptr(s, d));
    }
}

const char *param_get_str(const Settings &s, std::uint16_t id) {
    if (id >= PARAM_COUNT || PARAMS[id].kind != ParamKind::Str) return "";
    return sptr(s, PARAMS[id]);
}

bool param_set(Settings &s, std::uint16_t id, float value) {
    if (id >= PARAM_COUNT) return false;
    const ParamDef &d = PARAMS[id];
    switch (d.kind) {
    case ParamKind::Float:
        *fptr(s, d) = clampf(quantize(value, d.step), d.min, d.max);
        return true;
    case ParamKind::Int:
        *iptr(s, d) = static_cast<std::int32_t>(std::lround(clampf(quantize(value, d.step), d.min, d.max)));
        return true;
    case ParamKind::Enum:
    case ParamKind::Bool: {
        long v = std::lround(value);
        if (v < 0 || v >= d.option_count) return false;
        *iptr(s, d) = static_cast<std::int32_t>(v);
        return true;
    }
    case ParamKind::Str: return false;
    }
    return false;
}

bool param_set_str(Settings &s, std::uint16_t id, const char *value) {
    if (id >= PARAM_COUNT || !value) return false;
    const ParamDef &d = PARAMS[id];
    if (d.kind != ParamKind::Str) return false;
    const std::size_t len = std::strlen(value);
    if (len < static_cast<std::size_t>(d.min) || len > static_cast<std::size_t>(d.max)) return false;
    for (std::size_t i = 0; i < len; ++i)
        if (static_cast<unsigned char>(value[i]) < 0x20) return false;
    std::snprintf(sptr(s, d), static_cast<std::size_t>(d.max) + 1, "%s", value);
    return true;
}

int section_count(const Settings &s) {
    int n = s.section_count;
    return n < 1 ? 1 : (n > MAX_SECTIONS ? MAX_SECTIONS : n);
}

float section_width_sum(const Settings &s) {
    float sum = 0.0f;
    for (int i = 0; i < section_count(s); ++i) sum += s.sec_w[i];
    return sum;
}

bool section_widths_ok(const Settings &s) {
    return std::fabs(section_width_sum(s) - s.width_m) <= 0.0151f;
}

void equalize_sections(Settings &s) {
    const int n = section_count(s);
    const long total_cm = std::lround(s.width_m * 100.0f);
    const long each_cm = total_cm / n;
    const long rest_cm = total_cm - each_cm * n;
    for (int i = 0; i < n; ++i) s.sec_w[i] = static_cast<float>(each_cm) / 100.0f;
    // maradék a középső szakasz(ok)ra, szimmetrikus elrendezéshez
    s.sec_w[n / 2] += static_cast<float>(rest_cm) / 100.0f;
    for (int i = n; i < MAX_SECTIONS; ++i)
        if (s.sec_w[i] < PARAMS[P_sec_w1].min) s.sec_w[i] = 1.0f;
}

bool parse_ipv4(const char *text, std::uint8_t out[4]) {
    if (!text) return false;
    const char *p = text;
    for (int i = 0; i < 4; ++i) {
        if (*p < '0' || *p > '9') return false;
        int v = 0, digits = 0;
        while (*p >= '0' && *p <= '9') {
            v = v * 10 + (*p++ - '0');
            if (++digits > 3 || v > 255) return false;
        }
        out[i] = static_cast<std::uint8_t>(v);
        if (i < 3) {
            if (*p != '.') return false;
            ++p;
        }
    }
    return *p == '\0';
}

void normalize(Settings &s, int changed_id) {
    // 0) érvénytelen IP-cím helyett az alapérték
    {
        std::uint8_t ip[4];
        if (!parse_ipv4(s.aog_ip, ip)) std::snprintf(s.aog_ip, sizeof(s.aog_ip), "%s", PARAMS[P_aog_ip].def_str);
    }
    // 1) tartományok
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i) {
        const ParamDef &d = PARAMS[i];
        if (d.kind == ParamKind::Str) {
            char *p = sptr(s, d);
            p[static_cast<std::size_t>(d.max)] = '\0';
            if (std::strlen(p) < static_cast<std::size_t>(d.min))
                std::snprintf(p, static_cast<std::size_t>(d.max) + 1, "%s", d.def_str);
            continue;
        }
        if (d.kind == ParamKind::Float) {
            float &v = *fptr(s, d);
            v = clampf(v, d.min, d.max);
        } else {
            std::int32_t &v = *iptr(s, d);
            const std::int32_t hi = (d.kind == ParamKind::Int) ? static_cast<std::int32_t>(d.max)
                                                               : static_cast<std::int32_t>(d.option_count) - 1;
            const std::int32_t lo = (d.kind == ParamKind::Int) ? static_cast<std::int32_t>(d.min) : 0;
            if (v < lo || v > hi) v = static_cast<std::int32_t>(d.def);
        }
    }
    // 2) sebességküszöbök: szabályzás-küszöb >= permetezés-küszöb
    if (s.reg_min_speed < s.spray_min_speed) {
        if (changed_id == P_reg_min_speed) s.reg_min_speed = s.spray_min_speed;
        else s.reg_min_speed = s.spray_min_speed;
    }
    // 3) PWM min <= max
    if (s.pwm_min_pct > s.pwm_max_pct) {
        if (changed_id == P_pwm_max_pct) s.pwm_min_pct = s.pwm_max_pct;
        else s.pwm_max_pct = s.pwm_min_pct;
    }
    // 4) tartály
    if (s.tank_warn > s.tank_size) s.tank_warn = s.tank_size;
    // 5) szakaszszélességek
    if (is_section_width(changed_id)) {
        s.sec_equal = 0;
    } else if (s.sec_equal && (changed_id < 0 || changed_id == P_width_m || changed_id == P_section_count ||
                               changed_id == P_sec_equal)) {
        equalize_sections(s);
    }
}

bool apply_param(Settings &s, std::uint16_t id, float value) {
    if (id >= PARAM_COUNT) return false;
    const Settings before = s;
    if (!param_set(s, id, value)) return false;
    normalize(s, id);
    return std::memcmp(&before, &s, sizeof(Settings)) != 0;
}

float preset_rate(const Settings &s) {
    switch (s.rate_preset) {
    case 1: return s.rate2;
    case 2: return s.rate3;
    default: return s.rate1;
    }
}

std::string settings_to_json(const Settings &s) {
    std::string out = "{";
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i) {
        const ParamDef &d = PARAMS[i];
        if (i) out += ',';
        out += '"';
        out += d.key;
        out += "\":";
        if (d.kind == ParamKind::Str) {
            out += '"';
            out += json_escape(param_get_str(s, i));
            out += '"';
        } else if (d.kind == ParamKind::Float) {
            append_number(out, param_get(s, i), d.decimals + 1);
        } else {
            append_number(out, param_get(s, i), 0);
        }
    }
    out += '}';
    return out;
}

// ------------------------------------------------------------ minimális lapos JSON olvasó
namespace {
struct Reader {
    const char *p;
    void ws() {
        while (*p && std::isspace(static_cast<unsigned char>(*p))) ++p;
    }
    bool str(std::string &out) {
        ws();
        if (*p != '"') return false;
        ++p;
        out.clear();
        while (*p && *p != '"') {
            if (*p == '\\') {
                ++p;
                switch (*p) {
                case 'n': out += '\n'; break;
                case 't': out += '\t'; break;
                case 'r': out += '\r'; break;
                case 'u': {
                    // \uXXXX: csak ASCII/Latin tartomány, UTF-8-ra alakítva
                    unsigned v = 0;
                    for (int k = 1; k <= 4; ++k) {
                        char c = p[k];
                        v <<= 4;
                        if (c >= '0' && c <= '9') v |= static_cast<unsigned>(c - '0');
                        else if (c >= 'a' && c <= 'f') v |= static_cast<unsigned>(c - 'a' + 10);
                        else if (c >= 'A' && c <= 'F') v |= static_cast<unsigned>(c - 'A' + 10);
                        else return false;
                    }
                    p += 4;
                    if (v < 0x80) out += static_cast<char>(v);
                    else if (v < 0x800) {
                        out += static_cast<char>(0xC0 | (v >> 6));
                        out += static_cast<char>(0x80 | (v & 0x3F));
                    } else {
                        out += static_cast<char>(0xE0 | (v >> 12));
                        out += static_cast<char>(0x80 | ((v >> 6) & 0x3F));
                        out += static_cast<char>(0x80 | (v & 0x3F));
                    }
                    break;
                }
                case '\0': return false;
                default: out += *p; break;
                }
                ++p;
            } else {
                out += *p++;
            }
        }
        if (*p != '"') return false;
        ++p;
        return true;
    }
};
} // namespace

int settings_from_json(Settings &s, const char *json, std::string *error) {
    if (!json) return -1;
    Reader r{json};
    r.ws();
    if (*r.p != '{') {
        if (error) *error = "JSON objektum kell";
        return -1;
    }
    ++r.p;
    Settings work = s;
    int applied = 0;
    std::string key, sval;
    // első kör: minden kulcs beírása, a végén egy teljes normalize (a szakaszszélesség-flag
    // sorrendfüggetlen kezeléséhez a sec_equal-t a végén értékeljük ki)
    bool any_width = false;
    int sec_equal_value = -1;
    for (;;) {
        r.ws();
        if (*r.p == '}') { ++r.p; break; }
        if (!r.str(key)) { if (error) *error = "hibás kulcs"; return -1; }
        r.ws();
        if (*r.p != ':') { if (error) *error = "hiányzó ':'"; return -1; }
        ++r.p;
        r.ws();
        const int id = param_find(key.c_str());
        if (*r.p == '"') {
            if (!r.str(sval)) { if (error) *error = "hibás szöveg"; return -1; }
            if (id >= 0) {
                if (PARAMS[id].kind == ParamKind::Str) {
                    if (!param_set_str(work, static_cast<std::uint16_t>(id), sval.c_str())) {
                        if (error) *error = std::string("érvénytelen érték: ") + key;
                        return -1;
                    }
                } else {
                    char *end = nullptr;
                    const double v = std::strtod(sval.c_str(), &end);
                    if (end == sval.c_str() || !param_set(work, static_cast<std::uint16_t>(id), static_cast<float>(v))) {
                        if (error) *error = std::string("érvénytelen érték: ") + key;
                        return -1;
                    }
                }
                ++applied;
            }
        } else if (std::strncmp(r.p, "true", 4) == 0 || std::strncmp(r.p, "false", 5) == 0) {
            const bool v = (*r.p == 't');
            r.p += v ? 4 : 5;
            if (id >= 0) {
                if (!param_set(work, static_cast<std::uint16_t>(id), v ? 1.0f : 0.0f)) return -1;
                ++applied;
            }
        } else if (std::strncmp(r.p, "null", 4) == 0) {
            r.p += 4;
        } else {
            char *end = nullptr;
            const double v = std::strtod(r.p, &end);
            if (end == r.p) { if (error) *error = std::string("hibás szám: ") + key; return -1; }
            r.p = end;
            if (id >= 0) {
                if (!param_set(work, static_cast<std::uint16_t>(id), static_cast<float>(v))) {
                    if (error) *error = std::string("érvénytelen érték: ") + key;
                    return -1;
                }
                ++applied;
            }
        }
        if (id >= 0 && is_section_width(id)) any_width = true;
        if (id == P_sec_equal) sec_equal_value = work.sec_equal;
        r.ws();
        if (*r.p == ',') { ++r.p; continue; }
        if (*r.p == '}') { ++r.p; break; }
        if (error) *error = "hiányzó ',' vagy '}'";
        return -1;
    }
    // Ha egyedi szélességek jöttek és nem kértek kifejezetten egyenlő osztást, azok maradnak.
    if (any_width && sec_equal_value != 1) work.sec_equal = 0;
    normalize(work, work.sec_equal ? P_sec_equal : -2);
    s = work;
    return applied;
}

std::string schema_head_json() {
    std::string out = "{\"groups\":[";
    for (std::size_t g = 0; g < GROUP_COUNT; ++g) {
        if (g) out += ',';
        out += "{\"id\":\"";
        out += GROUPS[g].id;
        out += "\",\"label\":\"";
        out += json_escape(GROUPS[g].label);
        out += "\",\"icon\":\"";
        out += GROUPS[g].icon;
        out += "\"}";
    }
    out += "],\"params\":[";
    return out;
}

std::string schema_param_json(std::uint16_t i) {
    std::string out;
    if (i >= PARAM_COUNT) return out;
    const ParamDef &d = PARAMS[i];
    out.reserve(256);
    if (i) out += ',';
    out += "{\"key\":\"";
    out += d.key;
    out += "\",\"group\":\"";
    out += d.group;
    out += "\",\"label\":\"";
    out += json_escape(d.label);
    out += "\",\"unit\":\"";
    out += json_escape(d.unit);
    out += "\",\"help\":\"";
    out += json_escape(d.help);
    out += "\",\"kind\":\"";
    static const char *const kinds[] = {"float", "int", "enum", "bool", "str"};
    out += kinds[static_cast<int>(d.kind)];
    out += "\",\"min\":";
    append_number(out, d.min, 3);
    out += ",\"max\":";
    append_number(out, d.max, 3);
    out += ",\"step\":";
    append_number(out, d.step, 4);
    out += ",\"decimals\":";
    append_number(out, d.decimals, 0);
    if (d.option_count) {
        out += ",\"options\":[";
        for (std::uint8_t k = 0; k < d.option_count; ++k) {
            if (k) out += ',';
            out += '"';
            out += json_escape(d.options[k]);
            out += '"';
        }
        out += ']';
    }
    out += '}';
    return out;
}

const char *schema_tail_json() { return "]}"; }

std::string schema_json() {
    std::string out = schema_head_json();
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i) out += schema_param_json(i);
    out += schema_tail_json();
    return out;
}

std::uint32_t ddop_relevant_hash(const Settings &s) {
    // FNV-1a a TC-t érintő mezőkön
    std::uint32_t h = 2166136261u;
    auto mix = [&h](const void *data, std::size_t n) {
        const auto *b = static_cast<const std::uint8_t *>(data);
        for (std::size_t i = 0; i < n; ++i) {
            h ^= b[i];
            h *= 16777619u;
        }
    };
    const std::int32_t width_mm = static_cast<std::int32_t>(std::lround(s.width_m * 1000.0f));
    mix(&width_mm, sizeof(width_mm));
    const std::int32_t n = section_count(s);
    mix(&n, sizeof(n));
    for (int i = 0; i < n; ++i) {
        const std::int32_t w = static_cast<std::int32_t>(std::lround(s.sec_w[i] * 1000.0f));
        mix(&w, sizeof(w));
        const std::int32_t x = static_cast<std::int32_t>(std::lround(s.sec_x[i] * 1000.0f));
        mix(&x, sizeof(x));
    }
    const std::int32_t geo[] = {
        s.machine_type,
        static_cast<std::int32_t>(std::lround(s.boom_x_m * 1000.0f)),
        static_cast<std::int32_t>(std::lround(s.hitch_axle_m * 1000.0f)),
        static_cast<std::int32_t>(std::lround(s.boom_y_m * 1000.0f)),
        s.delay_on_ms,
        s.delay_off_ms,
        s.tc_sec,
        s.tc_geo,
        static_cast<std::int32_t>(std::lround(s.tank_size)),
    };
    mix(geo, sizeof(geo));
    return h;
}

} // namespace sprayer
