#include "hydro/link.hpp"

#include <cstdio>
#include <cstring>

namespace hydro {
namespace link {

namespace {
bool fresh_age(std::uint32_t now, std::uint32_t ts, std::uint32_t limit) {
    return static_cast<std::uint32_t>(now - ts) <= limit;
}

void put24(std::uint8_t *p, std::uint32_t v) {
    p[0] = static_cast<std::uint8_t>(v);
    p[1] = static_cast<std::uint8_t>(v >> 8);
    p[2] = static_cast<std::uint8_t>(v >> 16);
}

std::uint32_t get24(const std::uint8_t *p) {
    return static_cast<std::uint32_t>(p[0]) | (static_cast<std::uint32_t>(p[1]) << 8) |
           (static_cast<std::uint32_t>(p[2]) << 16);
}

Block to_block(unsigned v) { return v <= static_cast<unsigned>(Block::BothDirs) ? static_cast<Block>(v) : Block::None; }

std::string esc(const std::string &s) {
    std::string o;
    for (char ch : s) {
        if (ch == '"' || ch == '\\') o += '\\', o += ch;
        else if (static_cast<unsigned char>(ch) < 0x20) o += ' ';
        else o += ch;
    }
    return o;
}
} // namespace

ModuleState::ModuleState() {
    for (auto &m : moving) m = -1;
    for (auto &b : block) b = Block::None;
}

Frame encode_command(const Command &c) {
    Frame f{};
    f[0] = MAGIC;
    f[1] = VERSION;
    f[2] = static_cast<std::uint8_t>((c.stop ? 1u : 0u) | (c.want_funclist ? 2u : 0u));
    f[3] = c.seq;
    for (int i = 0; i < 4; ++i) f[4 + i] = static_cast<std::uint8_t>(c.hold_mask >> (8 * i));
    return f;
}

bool decode_command(const std::uint8_t *d, std::size_t len, Command &out) {
    if (!d || len < 8 || d[0] != MAGIC || d[1] != VERSION) return false;
    out.stop = d[2] & 1u;
    out.want_funclist = d[2] & 2u;
    out.seq = d[3];
    out.hold_mask = 0;
    for (int i = 0; i < 4; ++i) out.hold_mask |= static_cast<std::uint32_t>(d[4 + i]) << (8 * i);
    out.hold_mask &= (1u << (CMD_COUNT * 2)) - 1u;
    return true;
}

ModuleState state_of(const Controller &c, bool speed_ok, bool relay_ok, bool link_ok, std::uint8_t cfg_ver) {
    ModuleState s;
    const Config &cfg = c.config();
    s.flags = static_cast<std::uint8_t>((cfg.enabled ? S_ENABLED : 0) | (c.guard() ? S_GUARD : 0) |
                                        (c.stopped() ? S_STOP : 0) | (speed_ok ? S_SPEED_OK : 0) |
                                        (link_ok ? S_LINK : 0) | (relay_ok ? S_RELAY_OK : 0));
    for (int f = 0; f < FUNC_COUNT; ++f) {
        const FuncState &st = c.state(f);
        s.moving[f] = st.moving;
        s.block[f] = st.block;
        if (st.fault) {
            s.faults = static_cast<std::uint16_t>(s.faults | (1u << f));
            s.flags |= S_FAULT;
        }
        for (int d = 0; d < 2; ++d)
            if (c.end_active(f, d)) s.ends |= 1u << (f * 2 + d);
    }
    s.fold_stage = static_cast<std::uint8_t>(c.fold_all_stage());
    s.fold_block = c.fold_all_block();
    s.cfg_ver = cfg_ver;
    return s;
}

std::array<Frame, 3> encode_state(const ModuleState &s, std::uint8_t seq) {
    std::array<Frame, 3> fr{};
    for (auto &f : fr) f[0] = MAGIC;
    // állapot
    fr[0][1] = T_STATE;
    fr[0][2] = s.flags;
    std::uint32_t mv = 0;
    for (int f = 0; f < FUNC_COUNT; ++f)
        if (s.moving[f] >= 0) mv |= static_cast<std::uint32_t>(s.moving[f] ? 2u : 1u) << (2 * f);
    put24(&fr[0][3], mv);
    fr[0][6] = static_cast<std::uint8_t>((s.fold_stage & 0x0Fu) | (static_cast<unsigned>(s.fold_block) << 4));
    fr[0][7] = seq;
    // végállások, hibák
    fr[1][1] = T_ENDS;
    put24(&fr[1][2], s.ends);
    fr[1][5] = static_cast<std::uint8_t>(s.faults);
    fr[1][6] = static_cast<std::uint8_t>(s.faults >> 8);
    fr[1][7] = s.cfg_ver;
    // tiltások
    fr[2][1] = T_BLOCKS;
    for (int f = 0; f < FUNC_COUNT; ++f) {
        const unsigned v = static_cast<unsigned>(s.block[f]) & 0x0Fu;
        fr[2][2 + f / 2] = static_cast<std::uint8_t>(fr[2][2 + f / 2] | (f % 2 ? v << 4 : v));
    }
    return fr;
}

std::vector<Frame> encode_funclist(const Config &c, std::uint8_t cfg_ver) {
    std::vector<Frame> out;
    for (int f = 0; f < FUNC_COUNT; ++f) {
        Frame fr{};
        fr[0] = MAGIC;
        fr[1] = T_FUNC;
        fr[2] = static_cast<std::uint8_t>(f);
        fr[3] = func_configured(c, f) ? c.f[f].ctrl : 0;
        fr[4] = static_cast<std::uint8_t>((c.f[f].end_in[0] ? 1u : 0u) | (c.f[f].end_in[1] ? 2u : 0u) |
                                          (static_cast<unsigned>(fold_stage(c, f)) << 2));
        fr[5] = c.fold_valves;
        fr[6] = cfg_ver;
        fr[7] = c.enabled ? 1 : 0;
        out.push_back(fr);
    }
    for (int a = 0; a < 2; ++a) {
        const char *name = c.f[AUX1 + a].name;
        for (int part = 0; part < 6; ++part) {
            Frame fr{};
            fr[0] = MAGIC;
            fr[1] = T_NAME;
            fr[2] = static_cast<std::uint8_t>(AUX1 + a);
            fr[3] = static_cast<std::uint8_t>(part);
            for (int i = 0; i < 4; ++i) {
                const int k = part * 4 + i;
                fr[4 + i] = k < 23 ? static_cast<std::uint8_t>(name[k]) : 0;
            }
            out.push_back(fr);
        }
    }
    return out;
}

void CommandApplier::apply(Controller &c, const Command &cmd, std::uint32_t now_ms) {
    if (cmd.stop && !prev_stop) c.stop(now_ms);
    prev_stop = cmd.stop;
    for (int b = 0; b < CMD_COUNT * 2; ++b) {
        const std::uint32_t bit = 1u << b;
        if (cmd.hold_mask & bit) c.hold(b / 2, b % 2, now_ms);
        else if (prev_mask & bit) c.release(b / 2, b % 2);
    }
    prev_mask = cmd.hold_mask;
}

void CommandApplier::link_lost(Controller &c) {
    for (int b = 0; b < CMD_COUNT * 2; ++b)
        if (prev_mask & (1u << b)) c.release(b / 2, b % 2);
    prev_mask = 0;
    prev_stop = false;
}

// ------------------------------------------------------------------ Client
void Client::hold(int cmd, int dir, std::uint32_t now_ms) {
    if (cmd < 0 || cmd >= CMD_COUNT) return;
    const int b = cmd * 2 + (dir ? 1 : 0);
    hold_ts_[b] = now_ms;
    hold_on_[b] = true;
}

void Client::release(int cmd, int dir) {
    if (cmd < 0 || cmd >= CMD_COUNT) return;
    hold_on_[cmd * 2 + (dir ? 1 : 0)] = false;
}

void Client::stop(std::uint32_t now_ms) {
    for (auto &h : hold_on_) h = false;
    stop_pending_ = true;
    stop_until_ = now_ms + 300;   // néhány keretben ismételjük (egy elveszett keret se számítson)
}

std::uint32_t Client::mask(std::uint32_t now_ms) const {
    std::uint32_t m = 0;
    for (int b = 0; b < CMD_COUNT * 2; ++b)
        if (hold_on_[b] && fresh_age(now_ms, hold_ts_[b], HOLD_TIMEOUT_MS)) m |= 1u << b;
    return m;
}

bool Client::poll_command(std::uint32_t now_ms, Frame &out) {
    const std::uint32_t m = mask(now_ms);
    const bool stopping = stop_pending_ || static_cast<std::int32_t>(stop_until_ - now_ms) > 0;
    const bool active = connected(now_ms) || m != 0 || stopping;
    const std::uint32_t period = active ? CMD_PERIOD_MS : CMD_IDLE_PERIOD_MS;
    const bool due = !sent_once_ || !fresh_age(now_ms, last_sent_, period - 1) || m != last_mask_ || stop_pending_;
    if (!due) return false;
    Command c;
    c.stop = stopping;
    c.hold_mask = stopping ? 0 : m;
    c.seq = ++seq_;
    if (connected(now_ms) && !funclist_complete() && (!fresh_age(now_ms, last_req_, 1000) || last_req_ == 0)) {
        c.want_funclist = true;
        last_req_ = now_ms ? now_ms : 1;
    }
    out = encode_command(c);
    stop_pending_ = false;
    last_mask_ = m;
    last_sent_ = now_ms;
    sent_once_ = true;
    return true;
}

void Client::on_frame(const std::uint8_t *d, std::size_t len, std::uint32_t now_ms) {
    if (!d || len < 8 || d[0] != MAGIC) return;
    switch (d[1]) {
    case T_STATE: {
        st_.flags = d[2];
        const std::uint32_t mv = get24(d + 3);
        for (int f = 0; f < FUNC_COUNT; ++f) {
            const unsigned v = (mv >> (2 * f)) & 3u;
            st_.moving[f] = static_cast<std::int8_t>(v == 1 ? 0 : (v == 2 ? 1 : -1));
        }
        st_.fold_stage = d[6] & 0x0Fu;
        st_.fold_block = to_block(d[6] >> 4);
        last_rx_ = now_ms;
        rx_once_ = true;
        break;
    }
    case T_ENDS:
        st_.ends = get24(d + 2);
        st_.faults = static_cast<std::uint16_t>(d[5] | (d[6] << 8));
        st_.cfg_ver = d[7];
        if (list_ver_valid_ && st_.cfg_ver != list_ver_) {
            func_seen_ = 0;   // a modulon megváltozott a beállítás: új funkciólista kell
            name_parts_[0] = name_parts_[1] = 0;
            list_ver_valid_ = false;
        }
        break;
    case T_BLOCKS:
        for (int f = 0; f < FUNC_COUNT; ++f) st_.block[f] = to_block((d[2 + f / 2] >> (f % 2 ? 4 : 0)) & 0x0Fu);
        break;
    case T_FUNC: {
        const int f = d[2];
        if (f >= FUNC_COUNT) break;
        if (!list_ver_valid_ || d[6] != list_ver_) {
            func_seen_ = 0;
            name_parts_[0] = name_parts_[1] = 0;
            list_ver_ = d[6];
            list_ver_valid_ = true;
        }
        FuncCfg &x = cfg_.f[f];
        x.ctrl = d[3] <= 2 ? d[3] : 0;
        // a kimenetek a vezérlőnek nem kellenek; a végállás jelzésére 1 / 0
        x.end_in[0] = (d[4] & 1u) ? 1 : 0;
        x.end_in[1] = (d[4] & 2u) ? 1 : 0;
        cfg_.fold_valves = d[5] <= 4 ? d[5] : 0;
        cfg_.enabled = d[7] & 1u;
        func_seen_ = static_cast<std::uint16_t>(func_seen_ | (1u << f));
        break;
    }
    case T_NAME: {
        const int f = d[2], part = d[3];
        if ((f != AUX1 && f != AUX2) || part > 5) break;
        char *n = names_[f - AUX1];
        for (int i = 0; i < 4; ++i)
            if (part * 4 + i < 23) n[part * 4 + i] = static_cast<char>(d[4 + i]);
        n[23] = 0;
        name_parts_[f - AUX1] = static_cast<std::uint8_t>(name_parts_[f - AUX1] | (1u << part));
        if (name_parts_[f - AUX1] == 0x3F) std::memcpy(cfg_.f[f].name, n, sizeof(cfg_.f[f].name));
        break;
    }
    default: break;
    }
}

bool Client::connected(std::uint32_t now_ms) const { return rx_once_ && fresh_age(now_ms, last_rx_, LINK_TIMEOUT_MS); }

bool Client::funclist_complete() const {
    return list_ver_valid_ && func_seen_ == (1u << FUNC_COUNT) - 1u && name_parts_[0] == 0x3F && name_parts_[1] == 0x3F;
}

std::string Client::json(std::uint32_t now_ms) const {
    const bool link = connected(now_ms), list = funclist_complete();
    std::string o;
    o.reserve(2800);
    char buf[512];
    const std::uint8_t fl = link ? st_.flags : 0;
    std::snprintf(buf, sizeof(buf),
                  "{\"link\":%s,\"list\":%s,\"en\":%d,\"stop\":%s,\"guard\":%s,\"speed_ok\":%s,\"relay_ok\":%s,"
                  "\"module_link\":%s,\"fold\":{\"n\":%d,\"c\":%s,\"stage\":%d,\"b\":\"%s\"},\"f\":[",
                  link ? "true" : "false", list ? "true" : "false", (link && list && cfg_.enabled) ? 1 : 0,
                  (fl & S_STOP) ? "true" : "false", (fl & S_GUARD) ? "true" : "false",
                  (fl & S_SPEED_OK) ? "true" : "false", (fl & S_RELAY_OK) ? "true" : "false",
                  (fl & S_LINK) ? "true" : "false", cfg_.fold_valves,
                  (link && list && func_configured(cfg_, FOLD_ALL)) ? "true" : "false", link ? st_.fold_stage : 0,
                  link ? block_text(st_.fold_block) : "");
    o += buf;
    for (int f = 0; f < FUNC_COUNT; ++f) {
        const FuncCfg &x = cfg_.f[f];
        const bool c = link && list && func_configured(cfg_, f);
        std::snprintf(buf, sizeof(buf),
                      "%s{\"k\":\"%s\",\"n\":\"%s\",\"d\":[\"%s\",\"%s\"],\"c\":%s,\"ctrl\":%u,\"stage\":%d,\"mv\":%d,"
                      "\"b\":\"%s\",\"fault\":%s,\"e\":[%d,%d],\"ea\":[%d,%d]}",
                      f ? "," : "", func_key(f), esc(func_name(cfg_, f)).c_str(), dir_name(f, 0), dir_name(f, 1),
                      c ? "true" : "false", static_cast<unsigned>(x.ctrl), fold_stage(cfg_, f),
                      link ? st_.moving[f] : -1, link ? block_text(st_.block[f]) : "",
                      (link && ((st_.faults >> f) & 1u)) ? "true" : "false", x.end_in[0] ? 1 : 0, x.end_in[1] ? 1 : 0,
                      (link && ((st_.ends >> (2 * f)) & 1u)) ? 1 : 0, (link && ((st_.ends >> (2 * f + 1)) & 1u)) ? 1 : 0);
        o += buf;
    }
    o += "]}";
    return o;
}

} // namespace link
} // namespace hydro
