#include "hydro/hydro.hpp"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace hydro {

namespace {
const char *const KEYS[CMD_COUNT] = {"lift", "tilt", "wingl", "wingr", "lock", "drawbar", "aux1",
                                     "aux2", "fold1", "fold2", "fold3", "fold4", "fold"};

// nyitószelepek neve és fokozata változatonként (1..4 szelep)
struct FoldDef {
    const char *name;
    int stage;
};
const FoldDef FOLD_DEFS[4][4] = {
    {{"Keret (egyben)", 1}, {"", 0}, {"", 0}, {"", 0}},
    {{"Belső tagok", 1}, {"Külső tagok", 2}, {"", 0}, {"", 0}},
    {{"Belső tagok", 1}, {"Bal külső tag", 2}, {"Jobb külső tag", 2}, {"", 0}},
    {{"Bal belső tag", 1}, {"Jobb belső tag", 1}, {"Bal külső tag", 2}, {"Jobb külső tag", 2}},
};

int clampi(long v, int lo, int hi) { return static_cast<int>(std::max<long>(lo, std::min<long>(hi, v))); }

float clampf(float v, float lo, float hi) {
    if (!(v == v)) return lo;   // NaN
    return std::max(lo, std::min(hi, v));
}

void put(std::string &out, const char *key, long v) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%s=%ld\n", key, v);
    out += buf;
}

void putf(std::string &out, const char *key, float v) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "%s=%.1f\n", key, static_cast<double>(v));
    out += buf;
}
} // namespace

const char *func_key(int f) { return f >= 0 && f < CMD_COUNT ? KEYS[f] : ""; }

int fold_stage(const Config &c, int f) {
    if (!is_fold(f) || c.fold_valves < 1 || c.fold_valves > 4) return 0;
    return FOLD_DEFS[c.fold_valves - 1][f - FOLD1].stage;
}

bool func_configured(const Config &c, int f) {
    if (!c.enabled) return false;
    if (f == FOLD_ALL) return c.fold_valves > 0 && func_configured(c, FOLD1);
    if (f < 0 || f >= FUNC_COUNT) return false;
    if (is_fold(f) && fold_stage(c, f) == 0) return false;
    return c.f[f].ctrl == static_cast<std::uint8_t>(Ctrl::TwoCoil) || c.f[f].ctrl == static_cast<std::uint8_t>(Ctrl::Selector);
}

std::string func_name(const Config &c, int f) {
    switch (f) {
    case LIFT: return "Keretemelés";
    case TILT: return "Keretbillentés";
    case WING_L: return "Bal szárny billentés";
    case WING_R: return "Jobb szárny billentés";
    case LOCK: return "Ingazár";
    case DRAWBAR: return "Vonórúd (kézi)";
    case AUX1:
    case AUX2:
        if (c.f[f].name[0]) return c.f[f].name;
        return f == AUX1 ? "Szabad funkció 1" : "Szabad funkció 2";
    case FOLD_ALL: return "Keret nyitás / csukás";
    default:
        if (is_fold(f)) {
            if (c.fold_valves >= 1 && c.fold_valves <= 4 && FOLD_DEFS[c.fold_valves - 1][f - FOLD1].stage)
                return FOLD_DEFS[c.fold_valves - 1][f - FOLD1].name;
            return std::string("Nyitószelep ") + static_cast<char>('1' + (f - FOLD1));
        }
        return "";
    }
}

const char *dir_name(int f, int dir) {
    static const char *const UPDOWN[2] = {"Fel", "Le"};
    static const char *const LR[2] = {"Balra", "Jobbra"};
    static const char *const LOCKN[2] = {"Zár", "Old"};
    static const char *const AB[2] = {"A irány", "B irány"};
    static const char *const FOLDN[2] = {"Nyit", "Csuk"};
    const int d = dir ? 1 : 0;
    switch (f) {
    case LIFT:
    case WING_L:
    case WING_R: return UPDOWN[d];
    case TILT:
    case DRAWBAR: return LR[d];
    case LOCK: return LOCKN[d];
    case AUX1:
    case AUX2: return AB[d];
    default: return FOLDN[d];
    }
}

const char *block_text(Block b) {
    switch (b) {
    case Block::None: return "";
    case Block::NotConfigured: return "nincs beállítva";
    case Block::Fault: return "HIBA: nem érte el a végállást a megadott időn belül – engedd fel a gombot";
    case Block::SpeedUnknown: return "nincs sebességadat (nyitás csak álló gépnél)";
    case Block::Speed: return "a gép mozog (nyitás csak álló gépnél)";
    case Block::NoLiftSwitch: return "nincs emelés-végállás (Fel) beállítva";
    case Block::NotLifted: return "a keret nincs felemelve";
    case Block::AtEnd: return "végálláson";
    case Block::TimeUp: return "a mozgásidő letelt";
    case Block::OtherMoving: return "másik funkció mozog";
    case Block::Stop: return "STOP – engedj fel minden gombot";
    case Block::Disabled: return "a hidraulika nincs bekapcsolva";
    case Block::BothDirs: return "mindkét irány egyszerre";
    }
    return "";
}

int output_count(const Config &c) { return c.ext_relays ? MAX_OUTPUTS : BASE_OUTPUTS; }

Config default_config() {
    Config c;
    for (int f = 0; f < FUNC_COUNT; ++f) c.f[f] = FuncCfg{};
    return c;
}

std::string config_to_text(const Config &c) {
    std::string out;
    out.reserve(1400);
    put(out, "en", c.enabled);
    put(out, "ext", c.ext_relays);
    put(out, "press", c.pressure_out);
    put(out, "fold", c.fold_valves);
    put(out, "nc", c.in_nc);
    put(out, "single", c.single_motion);
    put(out, "lk_spd", c.lock_fold_speed);
    putf(out, "spd_max", c.fold_max_kmh);
    put(out, "lk_lift", c.lock_fold_lifted);
    char key[32];
    for (int f = 0; f < FUNC_COUNT; ++f) {
        const FuncCfg &x = c.f[f];
        const char *k = KEYS[f];
        std::snprintf(key, sizeof(key), "f.%s.ctrl", k), put(out, key, x.ctrl);
        std::snprintf(key, sizeof(key), "f.%s.o1", k), put(out, key, x.out[0]);
        std::snprintf(key, sizeof(key), "f.%s.o2", k), put(out, key, x.out[1]);
        std::snprintf(key, sizeof(key), "f.%s.e1", k), put(out, key, x.end_in[0]);
        std::snprintf(key, sizeof(key), "f.%s.e2", k), put(out, key, x.end_in[1]);
        std::snprintf(key, sizeof(key), "f.%s.max", k), putf(out, key, x.max_s);
        if (f == AUX1 || f == AUX2) {
            out += "f.";
            out += k;
            out += ".name=";
            out += x.name;
            out += "\n";
        }
    }
    return out;
}

Config config_from_text(const std::string &text) {
    Config c = default_config();
    std::size_t pos = 0;
    while (pos < text.size()) {
        std::size_t eol = text.find('\n', pos);
        if (eol == std::string::npos) eol = text.size();
        std::string line = text.substr(pos, eol - pos);
        pos = eol + 1;
        if (!line.empty() && line.back() == '\r') line.pop_back();
        const std::size_t eq = line.find('=');
        if (eq == std::string::npos) continue;
        const std::string key = line.substr(0, eq), val = line.substr(eq + 1);
        const long iv = std::strtol(val.c_str(), nullptr, 10);
        const float fv = static_cast<float>(std::strtod(val.c_str(), nullptr));
        if (key == "en") c.enabled = iv ? 1 : 0;
        else if (key == "ext") c.ext_relays = iv ? 1 : 0;
        else if (key == "press") c.pressure_out = static_cast<std::uint8_t>(clampi(iv, 0, MAX_OUTPUTS));
        else if (key == "fold") c.fold_valves = static_cast<std::uint8_t>(clampi(iv, 0, 4));
        else if (key == "nc") c.in_nc = static_cast<std::uint8_t>(clampi(iv, 0, 255));
        else if (key == "single") c.single_motion = iv ? 1 : 0;
        else if (key == "lk_spd") c.lock_fold_speed = iv ? 1 : 0;
        else if (key == "spd_max") c.fold_max_kmh = clampf(fv, 0.1f, 20.0f);
        else if (key == "lk_lift") c.lock_fold_lifted = iv ? 1 : 0;
        else if (key.size() > 2 && key.compare(0, 2, "f.") == 0) {
            const std::size_t dot = key.find('.', 2);
            if (dot == std::string::npos) continue;
            const std::string fk = key.substr(2, dot - 2), field = key.substr(dot + 1);
            int f = -1;
            for (int i = 0; i < FUNC_COUNT; ++i)
                if (fk == KEYS[i]) f = i;
            if (f < 0) continue;
            FuncCfg &x = c.f[f];
            if (field == "ctrl") x.ctrl = static_cast<std::uint8_t>(clampi(iv, 0, 2));
            else if (field == "o1") x.out[0] = static_cast<std::uint8_t>(clampi(iv, 0, MAX_OUTPUTS));
            else if (field == "o2") x.out[1] = static_cast<std::uint8_t>(clampi(iv, 0, MAX_OUTPUTS));
            else if (field == "e1") x.end_in[0] = static_cast<std::uint8_t>(clampi(iv, 0, INPUT_COUNT));
            else if (field == "e2") x.end_in[1] = static_cast<std::uint8_t>(clampi(iv, 0, INPUT_COUNT));
            else if (field == "max") x.max_s = clampf(fv, 1.0f, 120.0f);
            else if (field == "name" && (f == AUX1 || f == AUX2)) {
                std::string n;
                for (char ch : val)
                    if (static_cast<unsigned char>(ch) >= 0x20) n += ch;
                // UTF-8 karakter közepén ne vágjunk
                std::size_t len = std::min<std::size_t>(n.size(), sizeof(x.name) - 1);
                while (len > 0 && len < n.size() && (static_cast<unsigned char>(n[len]) & 0xC0) == 0x80) --len;
                std::memcpy(x.name, n.data(), len);
                x.name[len] = 0;
            }
        }
    }
    return c;
}

std::vector<std::string> validate(const Config &c) {
    std::vector<std::string> err;
    if (!c.enabled) return err;
    const int n_out = output_count(c);
    int owner[MAX_OUTPUTS + 1];
    std::fill(owner, owner + MAX_OUTPUTS + 1, -1);
    char buf[160];
    auto use_out = [&](int out, int who, const std::string &what) {
        if (out < 1 || out > n_out) {
            std::snprintf(buf, sizeof(buf), "%s: a kimenet (%d) nincs a panelen (1–%d)", what.c_str(), out, n_out);
            err.emplace_back(buf);
            return;
        }
        if (owner[out] >= 0 && owner[out] != who) {
            std::snprintf(buf, sizeof(buf), "%s: a %d. kimenetet már más funkció használja", what.c_str(), out);
            err.emplace_back(buf);
            return;
        }
        if (owner[out] == who) {
            std::snprintf(buf, sizeof(buf), "%s: a két irány kimenete nem lehet ugyanaz", what.c_str());
            err.emplace_back(buf);
            return;
        }
        owner[out] = who;
    };
    if (c.pressure_out) use_out(c.pressure_out, 100, "Közös nyomásszelep");
    for (int f = 0; f < FUNC_COUNT; ++f) {
        if (is_fold(f) && fold_stage(c, f) == 0) continue;
        const FuncCfg &x = c.f[f];
        const std::string name = func_name(c, f);
        if (x.ctrl == static_cast<std::uint8_t>(Ctrl::None)) {
            if (is_fold(f)) err.push_back(name + ": a nyitási változathoz ez a szelep kell – válassz vezérlést");
            continue;
        }
        use_out(x.out[0], f, name);
        if (x.ctrl == static_cast<std::uint8_t>(Ctrl::TwoCoil)) use_out(x.out[1], f, name);
        for (int d = 0; d < 2; ++d)
            if (x.end_in[d] > INPUT_COUNT) err.push_back(name + ": érvénytelen végállás-bemenet");
        if (x.end_in[0] && x.end_in[0] == x.end_in[1]) err.push_back(name + ": a két végállás nem lehet ugyanaz a bemenet");
    }
    if (c.lock_fold_lifted && c.fold_valves > 0 &&
        (c.f[LIFT].ctrl == static_cast<std::uint8_t>(Ctrl::None) || c.f[LIFT].end_in[0] == 0))
        err.emplace_back("„Nyitás csak emelt keretnél”: ehhez a keretemelés „Fel” végálláskapcsolója kell");
    return err;
}

} // namespace hydro
