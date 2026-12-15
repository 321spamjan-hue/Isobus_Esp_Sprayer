#include "hydro/hydro.hpp"

#include <algorithm>
#include <cstdio>

namespace hydro {

namespace {
std::string esc(const std::string &s) {
    std::string o;
    o.reserve(s.size() + 2);
    for (char ch : s) {
        if (ch == '"' || ch == '\\') {
            o += '\\';
            o += ch;
        } else if (static_cast<unsigned char>(ch) < 0x20) {
            o += ' ';
        } else {
            o += ch;
        }
    }
    return o;
}
} // namespace

Controller::Controller() { configure(default_config()); }

void Controller::configure(const Config &c) {
    cfg_ = c;
    for (auto &s : st_) s = FuncState{};
    for (auto &h : hold_) h[0] = h[1] = Hold{};
    for (auto &t : test_) t = Hold{};
    out_ = 0;
    guard_ = false;
    active_cmd_ = -1;
    for (auto &r : run_dir_) r = -1;
    fold_block_ = Block::None;
    fold_stage_now_ = 0;
}

bool Controller::fresh(const Hold &h, std::uint32_t now) const {
    return h.on && static_cast<std::uint32_t>(now - h.ts) <= HOLD_TIMEOUT_MS;
}

void Controller::hold(int cmd, int dir, std::uint32_t now_ms) {
    if (cmd < 0 || cmd >= CMD_COUNT) return;
    Hold &h = hold_[cmd][dir ? 1 : 0];
    if (!fresh(h, now_ms)) h.start = now_ms;
    h.ts = now_ms;
    h.on = true;
}

void Controller::release(int cmd, int dir) {
    if (cmd < 0 || cmd >= CMD_COUNT) return;
    hold_[cmd][dir ? 1 : 0].on = false;
}

void Controller::hold_test(int out, std::uint32_t now_ms) {
    if (out < 1 || out > MAX_OUTPUTS) return;
    Hold &h = test_[out - 1];
    if (!fresh(h, now_ms)) h.start = now_ms;
    h.ts = now_ms;
    h.on = true;
}

void Controller::stop(std::uint32_t now_ms) {
    stop_latched_ = true;
    stop_ts_ = now_ms;
    out_ = 0;
    guard_ = false;
    for (auto &s : st_) s.moving = -1;
    active_cmd_ = -1;
}

bool Controller::end_active(int f, int dir) const {
    if (f < 0 || f >= FUNC_COUNT) return false;
    const int in = cfg_.f[f].end_in[dir ? 1 : 0];
    return in >= 1 && in <= INPUT_COUNT && ((di_ >> (in - 1)) & 1u);
}

bool Controller::done_dir(int f, int dir) const {
    if (cfg_.f[f].end_in[dir]) return end_active(f, dir);
    return st_[f].t[dir] >= cfg_.f[f].max_s;
}

Block Controller::interlock(int f, const Inputs &in) const {
    (void)f;
    if (cfg_.lock_fold_speed) {
        if (!in.speed_valid) return Block::SpeedUnknown;
        if (in.speed_kmh > cfg_.fold_max_kmh) return Block::Speed;
    }
    if (cfg_.lock_fold_lifted) {
        if (!func_configured(cfg_, LIFT) || cfg_.f[LIFT].end_in[0] == 0) return Block::NoLiftSwitch;
        if (!end_active(LIFT, 0)) return Block::NotLifted;
    }
    return Block::None;
}

void Controller::tick(std::uint32_t now_ms, const Inputs &in) {
    float dt = 0.0f;
    if (have_last_) dt = static_cast<float>(static_cast<std::uint32_t>(now_ms - last_ms_)) / 1000.0f;
    dt = std::min(std::max(dt, 0.0f), 0.5f);
    last_ms_ = now_ms;
    have_last_ = true;
    di_ = static_cast<std::uint8_t>(in.di_raw ^ cfg_.in_nc);

    bool any_fresh = false;
    for (const auto &h : hold_) any_fresh = any_fresh || fresh(h[0], now_ms) || fresh(h[1], now_ms);
    for (const auto &h : test_) any_fresh = any_fresh || fresh(h, now_ms);
    if (stop_latched_ && !any_fresh && static_cast<std::uint32_t>(now_ms - stop_ts_) >= STOP_RELEASE_MS)
        stop_latched_ = false;

    // ---- kérések funkciónként: irány (0/1), -1 = nincs, -2 = ütközés; és a kérő parancs
    int want[FUNC_COUNT], src[FUNC_COUNT];
    std::uint32_t start[FUNC_COUNT];
    for (int f = 0; f < FUNC_COUNT; ++f) want[f] = -1, src[f] = -1, start[f] = 0;
    auto add = [&](int f, int d, int cmd, std::uint32_t t0) {
        if (want[f] == -1) {
            want[f] = d, src[f] = cmd, start[f] = t0;
        } else if (want[f] >= 0 && want[f] != d) {
            want[f] = -2;
        }
    };
    for (int cmd = 0; cmd < FUNC_COUNT; ++cmd) {
        const bool a = fresh(hold_[cmd][0], now_ms), b = fresh(hold_[cmd][1], now_ms);
        if (a && b) want[cmd] = -2;
        else if (a || b) add(cmd, b ? 1 : 0, cmd, hold_[cmd][b ? 1 : 0].start);
    }
    fold_block_ = Block::None;
    fold_stage_now_ = 0;
    {
        const bool a = fresh(hold_[FOLD_ALL][0], now_ms), b = fresh(hold_[FOLD_ALL][1], now_ms);
        if (a && b) {
            fold_block_ = Block::BothDirs;
        } else if (a || b) {
            const int d = b ? 1 : 0;
            if (!cfg_.enabled) fold_block_ = Block::Disabled;
            else if (!func_configured(cfg_, FOLD_ALL)) fold_block_ = Block::NotConfigured;
            else {
                const int order[2][2] = {{1, 2}, {2, 1}};   // nyitás: belül kezd, csukás: kívül
                bool found = false;
                for (int i = 0; i < 2 && !found; ++i) {
                    const int stage = order[d][i];
                    for (int v = FOLD1; v <= FOLD4; ++v) {
                        if (fold_stage(cfg_, v) != stage || !func_configured(cfg_, v)) continue;
                        if (done_dir(v, d)) continue;
                        found = true;
                        fold_stage_now_ = stage;
                        add(v, d, FOLD_ALL, hold_[FOLD_ALL][d].start);
                    }
                }
                if (!found) fold_block_ = Block::AtEnd;   // a keret már teljesen nyitva / csukva
            }
        }
    }

    // ---- kérések elbírálása
    bool ok[FUNC_COUNT];
    for (int f = 0; f < FUNC_COUNT; ++f) {
        FuncState &s = st_[f];
        ok[f] = false;
        if (want[f] == -1) {
            // nincs kérés: a hiba és a folyamatos idő törlődik
            if (s.fault && is_fold(f)) {
                for (float &t : s.t) t = 0.0f;   // újra próbálható a teljes idővel
            }
            s.fault = false;
            s.run_s = 0.0f;
            run_dir_[f] = -1;
            s.block = Block::None;
            continue;
        }
        if (want[f] == -2) {
            s.block = Block::BothDirs;
            continue;
        }
        const int d = want[f];
        if (run_dir_[f] != d) s.run_s = 0.0f;
        run_dir_[f] = static_cast<std::int8_t>(d);
        Block b = Block::None;
        if (!cfg_.enabled) b = Block::Disabled;
        else if (stop_latched_) b = Block::Stop;
        else if (!func_configured(cfg_, f)) b = Block::NotConfigured;
        else if (s.fault) b = Block::Fault;
        else if (is_fold(f)) b = interlock(f, in);
        if (b == Block::None) {
            const FuncCfg &x = cfg_.f[f];
            const float used = is_fold(f) ? s.t[d] : s.run_s;
            if (x.end_in[d] && end_active(f, d)) b = Block::AtEnd;
            else if (used >= x.max_s) {
                if (x.end_in[d]) {
                    s.fault = true;
                    b = Block::Fault;
                } else {
                    b = Block::TimeUp;
                }
            }
        }
        s.block = b;
        ok[f] = b == Block::None;
    }
    if (fold_block_ == Block::None && fold_stage_now_ > 0) {
        // a nyitás tiltásának oka az első tiltott szelepé
        for (int v = FOLD1; v <= FOLD4; ++v)
            if (src[v] == FOLD_ALL && !ok[v] && st_[v].block != Block::None) {
                fold_block_ = st_[v].block;
                break;
            }
    }

    // ---- egyszerre csak egy funkció (egy parancs: a teljes nyitás egy fokozata együtt mozog)
    if (cfg_.single_motion) {
        int keep = -1;
        std::uint32_t best = 0;
        for (int f = 0; f < FUNC_COUNT; ++f) {
            if (!ok[f]) continue;
            if (src[f] == active_cmd_) {
                keep = active_cmd_;
                break;
            }
            const std::uint32_t age = static_cast<std::uint32_t>(now_ms - start[f]);
            if (keep < 0 || age > best) keep = src[f], best = age;
        }
        for (int f = 0; f < FUNC_COUNT; ++f)
            if (ok[f] && src[f] != keep) {
                ok[f] = false;
                st_[f].block = Block::OtherMoving;
            }
        active_cmd_ = keep;
    } else {
        active_cmd_ = -1;
    }

    // ---- mozgás, idők, kimenetek
    std::uint16_t out = 0;
    bool moving_any = false;
    const int n_out = output_count(cfg_);
    auto set_out = [&](int o) {
        if (o >= 1 && o <= n_out) out = static_cast<std::uint16_t>(out | (1u << (o - 1)));
    };
    for (int f = 0; f < FUNC_COUNT; ++f) {
        FuncState &s = st_[f];
        if (!ok[f]) {
            s.moving = -1;
            continue;
        }
        const int d = want[f];
        s.moving = static_cast<std::int8_t>(d);
        s.run_s += dt;
        if (is_fold(f)) {
            s.t[d] += dt;
            s.t[1 - d] = 0.0f;
        }
        moving_any = true;
        const FuncCfg &x = cfg_.f[f];
        if (x.ctrl == static_cast<std::uint8_t>(Ctrl::TwoCoil)) set_out(x.out[d]);
        else set_out(x.out[0]);
    }
    if (moving_any && cfg_.pressure_out) set_out(cfg_.pressure_out);
    if (!moving_any && !stop_latched_) {
        // szerviz relépróba: csak ha semmi sem mozog
        for (int k = 0; k < MAX_OUTPUTS; ++k)
            if (fresh(test_[k], now_ms)) set_out(k + 1);
    }
    if (stop_latched_) out = 0;
    out_ = out;
    guard_ = out_ != 0;
}

std::string Controller::status_json(const Inputs &in) const {
    std::string o;
    o.reserve(3000);
    char buf[640];
    std::snprintf(buf, sizeof(buf),
                  "{\"en\":%d,\"stop\":%s,\"guard\":%s,\"out\":%u,\"nout\":%d,\"di\":%u,\"di_raw\":%u,\"speed_ok\":%s,"
                  "\"speed\":%.1f,\"single\":%d,",
                  cfg_.enabled, stop_latched_ ? "true" : "false", guard_ ? "true" : "false", static_cast<unsigned>(out_),
                  output_count(cfg_), static_cast<unsigned>(di_), static_cast<unsigned>(in.di_raw),
                  in.speed_valid ? "true" : "false", static_cast<double>(in.speed_kmh), cfg_.single_motion);
    o += buf;
    std::snprintf(buf, sizeof(buf), "\"fold\":{\"n\":%d,\"c\":%s,\"stage\":%d,\"b\":\"%s\"},\"f\":[", cfg_.fold_valves,
                  func_configured(cfg_, FOLD_ALL) ? "true" : "false", fold_stage_now_, block_text(fold_block_));
    o += buf;
    for (int f = 0; f < FUNC_COUNT; ++f) {
        const FuncState &s = st_[f];
        const FuncCfg &x = cfg_.f[f];
        std::snprintf(buf, sizeof(buf),
                      "%s{\"k\":\"%s\",\"n\":\"%s\",\"d\":[\"%s\",\"%s\"],\"c\":%s,\"ctrl\":%u,\"stage\":%d,\"mv\":%d,"
                      "\"b\":\"%s\",\"fault\":%s,\"e\":[%d,%d],\"ea\":[%d,%d],\"t\":%.1f}",
                      f ? "," : "", func_key(f), esc(func_name(cfg_, f)).c_str(), dir_name(f, 0), dir_name(f, 1),
                      func_configured(cfg_, f) ? "true" : "false", static_cast<unsigned>(x.ctrl), fold_stage(cfg_, f),
                      s.moving, block_text(s.block), s.fault ? "true" : "false", x.end_in[0], x.end_in[1],
                      end_active(f, 0) ? 1 : 0, end_active(f, 1) ? 1 : 0,
                      static_cast<double>(s.moving >= 0 ? s.run_s : 0.0f));
        o += buf;
    }
    o += "]}";
    return o;
}

} // namespace hydro
