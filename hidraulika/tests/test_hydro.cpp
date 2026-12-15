// A hidraulikamodul vezérlőmagjának unit tesztjei (PC-n futnak, hardver nélkül).
#include "hydro/hydro.hpp"

#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

using namespace hydro;

namespace {
int g_failures = 0;
int g_checks = 0;
std::vector<std::pair<const char *, std::function<void()>>> &registry() {
    static std::vector<std::pair<const char *, std::function<void()>>> r;
    return r;
}
struct Reg {
    Reg(const char *n, std::function<void()> f) { registry().emplace_back(n, std::move(f)); }
};
#define TEST(name)                      \
    static void name();                 \
    static Reg reg_##name(#name, name); \
    static void name()
#define CHECK(cond)                                                       \
    do {                                                                  \
        ++g_checks;                                                       \
        if (!(cond)) {                                                    \
            ++g_failures;                                                 \
            std::printf("  HIBA %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        }                                                                 \
    } while (0)

constexpr std::uint16_t bit(int out) { return static_cast<std::uint16_t>(1u << (out - 1)); }

/// szimulált idő: 50 ms-os lépések, minden lépés előtt a megadott parancsok „nyomva”
struct Sim {
    Controller c;
    Inputs in;
    std::uint32_t now = 1000;
    explicit Sim(const Config &cfg) {
        in.speed_valid = true;
        c.configure(cfg);
    }
    void run(std::uint32_t ms, std::vector<std::pair<int, int>> holds = {}) {
        for (std::uint32_t t = 0; t < ms; t += 50) {
            now += 50;
            for (auto &h : holds) c.hold(h.first, h.second, now);
            c.tick(now, in);
        }
    }
};

Config lift_cfg() {
    Config c = default_config();
    c.enabled = 1;
    c.lock_fold_speed = 0;
    c.f[LIFT].ctrl = static_cast<std::uint8_t>(Ctrl::TwoCoil);
    c.f[LIFT].out[0] = 1;
    c.f[LIFT].out[1] = 2;
    c.f[LIFT].max_s = 5.0f;
    return c;
}

/// 4 nyitószelep (bal / jobb belső, bal / jobb külső), mind végálláskapcsolóval
Config fold4_cfg() {
    Config c = default_config();
    c.enabled = 1;
    c.lock_fold_speed = 0;
    c.fold_valves = 4;
    for (int i = 0; i < 4; ++i) {
        FuncCfg &x = c.f[FOLD1 + i];
        x.ctrl = static_cast<std::uint8_t>(Ctrl::TwoCoil);
        x.out[0] = static_cast<std::uint8_t>(1 + 2 * i);
        x.out[1] = static_cast<std::uint8_t>(2 + 2 * i);
        x.max_s = 10.0f;
    }
    return c;
}
} // namespace

TEST(disabled_does_nothing) {
    Config cfg = lift_cfg();
    cfg.enabled = 0;
    Sim s(cfg);
    s.run(200, {{LIFT, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(!s.c.guard());
    CHECK(s.c.state(LIFT).block == Block::Disabled);
}

TEST(two_coil_hold_to_run_and_release) {
    Config cfg = lift_cfg();
    cfg.pressure_out = 8;
    Sim s(cfg);
    s.run(200, {{LIFT, 0}});
    CHECK(s.c.outputs() == (bit(1) | bit(8)));
    CHECK(s.c.guard());
    CHECK(s.c.state(LIFT).moving == 0);
    s.run(200, {{LIFT, 1}});   // az előző irány parancsa még érvényes 300 ms-ig: ütközés
    s.run(400, {{LIFT, 1}});
    CHECK(s.c.outputs() == (bit(2) | bit(8)));
    // felengedés: HOLD_TIMEOUT_MS után megáll
    s.run(400);
    CHECK(s.c.outputs() == 0);
    CHECK(!s.c.guard());
    CHECK(s.c.state(LIFT).moving == -1);
}

TEST(both_directions_is_blocked) {
    Sim s(lift_cfg());
    s.run(100, {{LIFT, 0}, {LIFT, 1}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.state(LIFT).block == Block::BothDirs);
}

TEST(selector_valve_uses_one_output_both_ways) {
    Config cfg = lift_cfg();
    cfg.f[LIFT].ctrl = static_cast<std::uint8_t>(Ctrl::Selector);
    cfg.f[LIFT].out[1] = 0;
    Sim s(cfg);
    s.run(100, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
    s.run(400);
    s.run(100, {{LIFT, 1}});
    CHECK(s.c.outputs() == bit(1));
}

TEST(end_switch_stops_and_nc_inversion) {
    Config cfg = lift_cfg();
    cfg.f[LIFT].end_in[0] = 3;   // DI3: fent
    Sim s(cfg);
    s.run(100, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
    s.in.di_raw = 1u << 2;   // a kapcsoló zár
    s.run(100, {{LIFT, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.state(LIFT).block == Block::AtEnd);
    CHECK(!s.c.state(LIFT).fault);
    // lefelé mehet
    s.run(400);
    s.run(100, {{LIFT, 1}});
    CHECK(s.c.outputs() == bit(2));
    // NC kapcsoló: feszültség = nincs végállás
    cfg.in_nc = 1u << 2;
    Sim n(cfg);
    n.in.di_raw = 1u << 2;
    n.run(100, {{LIFT, 0}});
    CHECK(n.c.outputs() == bit(1));
    n.in.di_raw = 0;   // a nyitó kapcsoló bont = végállás
    n.run(100, {{LIFT, 0}});
    CHECK(n.c.outputs() == 0);
    CHECK(n.c.state(LIFT).block == Block::AtEnd);
}

TEST(timeout_with_end_switch_is_fault_until_release) {
    Config cfg = lift_cfg();
    cfg.f[LIFT].end_in[0] = 1;
    cfg.f[LIFT].max_s = 2.0f;
    Sim s(cfg);
    s.run(1900, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
    s.run(300, {{LIFT, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.state(LIFT).fault);
    CHECK(s.c.state(LIFT).block == Block::Fault);
    s.run(1000, {{LIFT, 0}});   // nyomva tartva is tiltva marad
    CHECK(s.c.outputs() == 0);
    s.run(400);                 // felengedés: törlődik
    CHECK(!s.c.state(LIFT).fault);
    s.run(100, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
}

TEST(time_limit_without_end_switch) {
    Config cfg = lift_cfg();
    cfg.f[LIFT].max_s = 1.0f;
    Sim s(cfg);
    s.run(900, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
    s.run(300, {{LIFT, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.state(LIFT).block == Block::TimeUp);
    CHECK(!s.c.state(LIFT).fault);
    s.run(400);
    s.run(100, {{LIFT, 0}});   // új nyomás: új idő
    CHECK(s.c.outputs() == bit(1));
}

TEST(fold_sequence_four_valves_with_switches) {
    Config cfg = fold4_cfg();
    // végállások: belső nyitva DI1 / DI2, külső nyitva DI3 / DI4, belső csukva DI5 / DI6, külső csukva DI7 / DI8
    for (int i = 0; i < 4; ++i) {
        cfg.f[FOLD1 + i].end_in[0] = static_cast<std::uint8_t>(1 + i);
        cfg.f[FOLD1 + i].end_in[1] = static_cast<std::uint8_t>(5 + i);
    }
    Sim s(cfg);
    CHECK(fold_stage(cfg, FOLD1) == 1 && fold_stage(cfg, FOLD2) == 1);
    CHECK(fold_stage(cfg, FOLD3) == 2 && fold_stage(cfg, FOLD4) == 2);
    s.in.di_raw = 0xF0;   // minden csukva
    s.run(200, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == (bit(1) | bit(3)));   // a két belső tag nyit együtt
    CHECK(s.c.fold_all_stage() == 1);
    s.in.di_raw = 0x01 | 0xC0;   // bal belső kinyílt, jobb belső még megy
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == bit(3));
    s.in.di_raw = 0x03 | 0xC0;   // mindkét belső nyitva → külső tagok
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == (bit(5) | bit(7)));
    CHECK(s.c.fold_all_stage() == 2);
    s.in.di_raw = 0x0F;          // minden nyitva
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.fold_all_block() == Block::AtEnd);
    // csukás: előbb a külső tagok
    s.run(400);
    s.run(100, {{FOLD_ALL, 1}});
    CHECK(s.c.outputs() == (bit(6) | bit(8)));
    CHECK(s.c.fold_all_stage() == 2);
    // egy tag külön is mozgatható
    s.run(400);
    s.run(100, {{FOLD2, 1}});
    CHECK(s.c.outputs() == bit(4));
}

TEST(fold_sequence_time_based_two_valves) {
    Config cfg = default_config();
    cfg.enabled = 1;
    cfg.lock_fold_speed = 0;
    cfg.fold_valves = 2;   // belső + külső tagok, végállás nélkül
    cfg.f[FOLD1].ctrl = cfg.f[FOLD2].ctrl = static_cast<std::uint8_t>(Ctrl::TwoCoil);
    cfg.f[FOLD1].out[0] = 1, cfg.f[FOLD1].out[1] = 2, cfg.f[FOLD1].max_s = 2.0f;
    cfg.f[FOLD2].out[0] = 3, cfg.f[FOLD2].out[1] = 4, cfg.f[FOLD2].max_s = 3.0f;
    CHECK(validate(cfg).empty());
    Sim s(cfg);
    s.run(1000, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == bit(1));
    // a kezelő félúton felengedi, majd folytatja: a megtett idő megmarad
    s.run(500);
    s.run(1100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == bit(3));
    s.run(3000, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.fold_all_block() == Block::AtEnd);
    // csukás: külső először, a nyitás ideje törlődik
    s.run(400);
    s.run(200, {{FOLD_ALL, 1}});
    CHECK(s.c.outputs() == bit(4));
    CHECK(s.c.state(FOLD2).t[0] == 0.0f);
}

TEST(fold_interlocks_speed_and_lifted) {
    Config cfg = fold4_cfg();
    cfg.lock_fold_speed = 1;
    cfg.fold_max_kmh = 1.0f;
    Sim s(cfg);
    s.in.speed_valid = false;
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.fold_all_block() == Block::SpeedUnknown);
    s.in.speed_valid = true;
    s.in.speed_kmh = 5.0f;
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.fold_all_block() == Block::Speed);
    CHECK(s.c.state(FOLD1).block == Block::Speed);
    s.in.speed_kmh = 0.0f;
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == (bit(1) | bit(3)));
    // mozgás közben elindul a gép: megáll
    s.in.speed_kmh = 3.0f;
    s.run(100, {{FOLD_ALL, 0}});
    CHECK(s.c.outputs() == 0);

    // csak emelt keretnél
    Config c2 = fold4_cfg();
    c2.lock_fold_lifted = 1;
    CHECK(!validate(c2).empty());   // nincs emelés-végállás
    c2.f[LIFT].ctrl = static_cast<std::uint8_t>(Ctrl::Selector);
    c2.f[LIFT].out[0] = 9;
    c2.ext_relays = 1;
    c2.f[LIFT].end_in[0] = 8;
    CHECK(validate(c2).empty());
    Sim t(c2);
    t.run(100, {{FOLD1, 0}});
    CHECK(t.c.state(FOLD1).block == Block::NotLifted);
    CHECK(t.c.outputs() == 0);
    t.in.di_raw = 0x80;
    t.run(100, {{FOLD1, 0}});
    CHECK(t.c.outputs() == bit(1));
}

TEST(single_motion_first_wins) {
    Config cfg = lift_cfg();
    cfg.f[TILT].ctrl = static_cast<std::uint8_t>(Ctrl::TwoCoil);
    cfg.f[TILT].out[0] = 3;
    cfg.f[TILT].out[1] = 4;
    Sim s(cfg);
    s.run(100, {{LIFT, 0}});
    s.run(200, {{LIFT, 0}, {TILT, 1}});
    CHECK(s.c.outputs() == bit(1));
    CHECK(s.c.state(TILT).block == Block::OtherMoving);
    s.run(400, {{TILT, 1}});   // az emelés felengedve
    CHECK(s.c.outputs() == bit(4));
    // ha engedélyezett, együtt mozoghatnak
    cfg.single_motion = 0;
    Sim m(cfg);
    m.run(100, {{LIFT, 0}, {TILT, 1}});
    CHECK(m.c.outputs() == (bit(1) | bit(4)));
}

TEST(stop_latches_until_release) {
    Sim s(lift_cfg());
    s.run(100, {{LIFT, 0}});
    s.c.stop(s.now);
    CHECK(s.c.outputs() == 0);
    s.run(1000, {{LIFT, 0}});
    CHECK(s.c.outputs() == 0);
    CHECK(s.c.state(LIFT).block == Block::Stop);
    s.run(1000);
    CHECK(!s.c.stopped());
    s.run(100, {{LIFT, 0}});
    CHECK(s.c.outputs() == bit(1));
}

TEST(relay_test_only_when_idle) {
    Config cfg = lift_cfg();
    cfg.enabled = 0;   // a relépróba beállítás nélkül is megy
    Sim s(cfg);
    for (int i = 0; i < 4; ++i) {
        s.now += 50;
        s.c.hold_test(6, s.now);
        s.c.tick(s.now, s.in);
    }
    CHECK(s.c.outputs() == bit(6));
    s.run(400);
    CHECK(s.c.outputs() == 0);
    // mozgás közben nincs relépróba
    Sim m(lift_cfg());
    for (int i = 0; i < 4; ++i) {
        m.now += 50;
        m.c.hold(LIFT, 0, m.now);
        m.c.hold_test(6, m.now);
        m.c.tick(m.now, m.in);
    }
    CHECK(m.c.outputs() == bit(1));
    // a 8 relénél nagyobb kimenet bővítő nélkül nem kapcsol
    Sim e(cfg);
    e.now += 50;
    e.c.hold_test(12, e.now);
    e.c.tick(e.now, e.in);
    CHECK(e.c.outputs() == 0);
}

TEST(config_text_roundtrip) {
    Config c = fold4_cfg();
    c.pressure_out = 9;
    c.ext_relays = 1;
    c.in_nc = 0x81;
    c.fold_max_kmh = 2.5f;
    c.f[AUX1].ctrl = static_cast<std::uint8_t>(Ctrl::Selector);
    c.f[AUX1].out[0] = 10;
    std::snprintf(c.f[AUX1].name, sizeof(c.f[AUX1].name), "Markerkar");
    const std::string text = config_to_text(c);
    const Config r = config_from_text(text + "ismeretlen=5\nszemet\n");
    CHECK(config_to_text(r) == text);
    CHECK(r.pressure_out == 9 && r.in_nc == 0x81 && r.fold_valves == 4);
    CHECK(std::strcmp(r.f[AUX1].name, "Markerkar") == 0);
    CHECK(func_name(r, AUX1) == "Markerkar");
    CHECK(func_name(r, AUX2) == "Szabad funkció 2");
    // tartományon kívüli értékek levágva; hosszú UTF-8 név karakterhatáron vágva
    const Config b = config_from_text("fold=9\nf.lift.o1=99\nf.lift.max=500\nf.aux2.name=ááááááááááááááááá\n");
    CHECK(b.fold_valves == 4);
    CHECK(b.f[LIFT].out[0] == MAX_OUTPUTS);
    CHECK(b.f[LIFT].max_s == 120.0f);
    CHECK(std::strlen(b.f[AUX2].name) == 22);
}

TEST(validate_reports_problems) {
    Config c = lift_cfg();
    CHECK(validate(c).empty());
    c.f[TILT].ctrl = static_cast<std::uint8_t>(Ctrl::TwoCoil);
    c.f[TILT].out[0] = 2;   // ütközik az emelés „le” kimenetével
    c.f[TILT].out[1] = 9;   // nincs bővítő
    CHECK(validate(c).size() == 2);
    c.f[TILT].out[0] = 3;
    c.f[TILT].out[1] = 3;
    CHECK(validate(c).size() == 1);   // a két irány ugyanaz
    Config f = default_config();
    f.enabled = 1;
    f.fold_valves = 3;
    CHECK(validate(f).size() == 3);   // a három nyitószelepnek vezérlés kell
    f.enabled = 0;
    CHECK(validate(f).empty());       // kikapcsolt hidraulikánál nincs mit ellenőrizni
    CHECK(func_name(f, FOLD2) == "Bal külső tag");
    CHECK(fold_stage(f, FOLD4) == 0);
}

TEST(status_json_lists_functions) {
    Sim s(fold4_cfg());
    s.run(100, {{FOLD_ALL, 0}});
    const std::string j = s.c.status_json(s.in);
    CHECK(j.find("\"k\":\"lift\"") != std::string::npos);
    CHECK(j.find("\"n\":\"Bal belső tag\"") != std::string::npos);
    CHECK(j.find("\"fold\":{\"n\":4,\"c\":true,\"stage\":1") != std::string::npos);
    CHECK(j.front() == '{' && j.back() == '}');
}

int main() {
    for (auto &t : registry()) {
        const int before = g_failures;
        t.second();
        std::printf("%s %s\n", g_failures == before ? "[ OK ]" : "[HIBA]", t.first);
    }
    std::printf("\n%d ellenőrzés, %d hiba\n", g_checks, g_failures);
    return g_failures ? 1 : 0;
}
