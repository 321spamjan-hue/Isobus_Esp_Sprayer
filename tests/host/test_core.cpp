// A vezérlőmag unit tesztjei (PC-n futnak, hardver nélkül).
// Fordítás: cmake -S host -B build-host && cmake --build build-host && ctest --test-dir build-host
#include "sprayer/aog.hpp"
#include "sprayer/demo_profile.hpp"
#include "sprayer/hw_map.hpp"
#include "sprayer/nozzles.hpp"
#include "sprayer/sprayer.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>
#include <functional>
#include <string>
#include <vector>

using namespace sprayer;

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
#define TEST(name)                                  \
    static void name();                             \
    static Reg reg_##name(#name, name);             \
    static void name()
#define CHECK(cond)                                                                   \
    do {                                                                              \
        ++g_checks;                                                                   \
        if (!(cond)) {                                                                \
            ++g_failures;                                                             \
            std::printf("  HIBA %s:%d: %s\n", __FILE__, __LINE__, #cond);             \
        }                                                                             \
    } while (0)
#define CHECK_NEAR(a, b, tol)                                                                         \
    do {                                                                                              \
        ++g_checks;                                                                                   \
        const double va = (a), vb = (b);                                                              \
        if (std::fabs(va - vb) > (tol)) {                                                             \
            ++g_failures;                                                                             \
            std::printf("  HIBA %s:%d: %s = %.4f, várt %.4f (±%.4f)\n", __FILE__, __LINE__, #a, va, vb, \
                        static_cast<double>(tol));                                                    \
        }                                                                                             \
    } while (0)

/// Szimulált futtatás: n másodperc 50 ms-os ciklusokkal.
void run(Sprayer &s, float seconds, TickInputs in = {}) {
    in.dt_s = 0.05f;
    const int steps = static_cast<int>(seconds / in.dt_s);
    for (int i = 0; i < steps; ++i) s.tick(in);
}

Sprayer make(std::function<void(Settings &)> tweak = nullptr) {
    Settings st = default_settings();
    st.speed_src = 3;     // szimulált sebesség
    st.sim_speed = 8.0f;
    st.sim_flow = 1;
    if (tweak) tweak(st);
    normalize(st);
    Sprayer s;
    Persistent p;
    p.tank_l = 1000.0;
    s.load(st, p);
    return s;
}
} // namespace

// ------------------------------------------------------------------ beállítások
TEST(demo_profile_starts_without_external_sensors) {
    Settings st = default_settings();
    Persistent p;
    st.out_enable = 1;
    apply_demo_profile(st, p, false, false);
    CHECK(st.speed_src == 3);
    CHECK(st.sim_flow == 1);
    CHECK(st.press_src == 0);
    CHECK(st.out_enable == 0);
    CHECK_NEAR(p.tank_l, st.tank_size, 1e-6);
    Sprayer s;
    s.load(st, p);
    run(s, 0.1f);
    CHECK(!s.status().master);
    CHECK(s.status().speed_src == SpeedSource::Simulated);
    CHECK_NEAR(s.status().tank_l, st.tank_size, 1e-5);
    st.speed_src = 1;
    p.tank_l = 123;
    apply_demo_profile(st, p, true, true);
    CHECK(st.speed_src == 1);
    CHECK_NEAR(p.tank_l, 123, 1e-6);
}

TEST(default_section_widths_sum_to_working_width) {
    Settings s = default_settings();
    CHECK(s.section_count == 3);
    CHECK_NEAR(s.width_m, 4.0, 1e-6);
    CHECK_NEAR(s.sec_w[0], 1.33, 1e-4);
    CHECK_NEAR(s.sec_w[1], 1.34, 1e-4); // a kerekítési maradék a középső szakaszé
    CHECK_NEAR(s.sec_w[2], 1.33, 1e-4);
    CHECK(section_widths_ok(s));
}

TEST(width_or_count_change_reequalizes) {
    Settings s = default_settings();
    apply_param(s, P_width_m, 6.0f);
    apply_param(s, P_section_count, 4);
    for (int i = 0; i < 4; ++i) CHECK_NEAR(s.sec_w[i], 1.5, 1e-4);
    apply_param(s, P_section_count, 7);
    apply_param(s, P_width_m, 4.0f);
    CHECK(section_widths_ok(s));
    CHECK_NEAR(s.sec_w[3], 0.58, 1e-4); // 7 × 0,57 = 3,99 → középső +1 cm
}

TEST(manual_section_width_disables_equal_split) {
    Settings s = default_settings();
    apply_param(s, P_sec_w2, 2.0f);
    CHECK(s.sec_equal == 0);
    CHECK(!section_widths_ok(s)); // 1,33 + 2 + 1,33 ≠ 4
    apply_param(s, P_width_m, 4.66f);
    CHECK_NEAR(s.sec_w[1], 2.0, 1e-4); // nem írja felül az egyedi értéket
    CHECK(section_widths_ok(s));
    apply_param(s, P_sec_equal, 1);
    CHECK_NEAR(s.sec_w[0], 1.55, 1e-4);
}

TEST(speed_thresholds_kept_consistent) {
    Settings s = default_settings();
    apply_param(s, P_spray_min_speed, 5.0f);
    CHECK(s.reg_min_speed >= 5.0f);
    apply_param(s, P_reg_min_speed, 1.0f);
    CHECK_NEAR(s.reg_min_speed, 5.0, 1e-6);
}

TEST(param_clamping_and_enum_validation) {
    Settings s = default_settings();
    apply_param(s, P_section_count, 40);
    CHECK(s.section_count == 16);
    CHECK(!param_set(s, P_section_mode, 5));
    CHECK(s.section_mode == 0);
    apply_param(s, P_pwm_min_pct, 90);
    apply_param(s, P_pwm_max_pct, 50);
    CHECK(s.pwm_min_pct <= s.pwm_max_pct);
}

TEST(json_roundtrip_and_import) {
    Settings a = default_settings();
    apply_param(a, P_rate1, 333);
    apply_param(a, P_sec_w3, 0.9f);
    param_set_str(a, P_wifi_pass, "titok1234");
    const std::string js = settings_to_json(a);
    Settings b = default_settings();
    CHECK(settings_from_json(b, js.c_str()) == static_cast<int>(PARAM_COUNT));
    CHECK_NEAR(b.rate1, 333, 1e-4);
    CHECK_NEAR(b.sec_w[2], 0.9, 1e-4);
    CHECK(b.sec_equal == 0);
    CHECK(std::strcmp(b.wifi_pass, "titok1234") == 0);
    std::string err;
    CHECK(settings_from_json(b, "{\"rate1\":", &err) < 0);
    CHECK(settings_from_json(b, "{\"ismeretlen\":5,\"rate2\":120}") == 1);
    CHECK_NEAR(b.rate2, 120, 1e-4);
    CHECK(settings_from_json(b, "{\"wifi_pass\":\"rov\"}", &err) < 0); // túl rövid jelszó
}

TEST(schema_contains_every_param) {
    const std::string sc = schema_json();
    for (std::uint16_t i = 0; i < PARAM_COUNT; ++i)
        CHECK(sc.find(std::string("\"key\":\"") + PARAMS[i].key + "\"") != std::string::npos);
}

// ------------------------------------------------------------------ cél-átfolyás, szakaszolás
TEST(target_flow_formula) {
    Sprayer s = make();
    s.set_master(true);
    run(s, 1.0f);
    // 200 l/ha × 8 km/h × 4 m / 600 = 10,667 l/min
    CHECK_NEAR(s.status().target_lpm, 10.667, 0.01);
    CHECK(s.status().main_open);
}

TEST(dynamic_sections_reduce_target_bypass_does_not) {
    Sprayer dyn = make([](Settings &st) { st.section_mode = 1; });
    dyn.set_master(true);
    dyn.toggle_section(2);
    run(dyn, 1.0f);
    CHECK_NEAR(dyn.status().reg_width_m, 2.67, 0.001);
    CHECK_NEAR(dyn.status().target_lpm, 200 * 8 * 2.67 / 600.0, 0.01);

    Sprayer byp = make([](Settings &st) { st.section_mode = 0; });
    byp.set_master(true);
    byp.toggle_section(2);
    run(byp, 1.0f);
    CHECK_NEAR(byp.status().reg_width_m, 4.0, 0.001);
    CHECK_NEAR(byp.status().active_width_m, 2.67, 0.001);
    CHECK_NEAR(byp.status().target_lpm, 10.667, 0.01);
}

TEST(bypass_accounting_counts_only_applied_volume) {
    Sprayer s = make([](Settings &st) { st.section_mode = 0; });
    s.set_master(true);
    s.toggle_section(0); // 1,33 m le
    run(s, 60.0f);
    const Status &st = s.status();
    CHECK(st.returned_lpm > 0.0f);
    CHECK_NEAR(st.applied_lpm / st.flow_lpm, 2.67 / 4.0, 0.01);
    // tartályfogyás = kijuttatott mennyiség (a visszavezetett lé a tartályba megy)
    CHECK_NEAR(1000.0 - s.persistent().tank_l, s.persistent().day.volume_l, 0.01);
    // terület = aktív szélesség × út
    CHECK_NEAR(s.persistent().day.area_m2, 2.67 * s.persistent().day.distance_m, 1.0);
}

TEST(master_off_and_no_sections_close_main_valve) {
    Sprayer s = make();
    run(s, 0.5f);
    CHECK(!s.outputs().main_valve);
    CHECK(s.status().block == BlockReason::MasterOff);
    s.set_master(true);
    s.set_all_sections(false);
    run(s, 0.5f);
    CHECK(!s.outputs().main_valve);
    CHECK(s.status().block == BlockReason::NoSections);
    s.set_all_sections(true);
    run(s, 0.5f);
    CHECK(s.outputs().main_valve);
    CHECK(s.outputs().section_mask == 0x7);
}

TEST(speed_thresholds_close_and_hold) {
    Sprayer s = make([](Settings &st) {
        st.spray_min_speed = 2.0f;
        st.reg_min_speed = 4.0f;
        st.sim_speed = 1.0f;
    });
    s.set_master(true);
    run(s, 0.5f);
    CHECK(!s.status().main_open);
    CHECK(s.status().block == BlockReason::SpeedLow);
    s.set_param(P_sim_speed, 3.0f);
    run(s, 0.5f);
    CHECK(s.status().main_open);
    CHECK(s.status().reg_hold);
    s.set_param(P_sim_speed, 6.0f);
    run(s, 0.5f);
    CHECK(!s.status().reg_hold);
}

TEST(rate_offset_and_presets) {
    Sprayer s = make();
    s.set_master(true);
    s.rate_step(+1);
    s.rate_step(+1);
    run(s, 0.2f);
    CHECK_NEAR(s.status().target_rate, 240.0, 0.01);
    s.rate_offset_reset();
    s.cycle_preset();
    run(s, 0.2f);
    CHECK_NEAR(s.status().target_rate, 150.0, 0.01);
}

// ------------------------------------------------------------------ szabályzás (szimulált gépen)
TEST(proportional_pump_regulates_to_target) {
    Sprayer s = make([](Settings &st) { st.reg_type = 1; });
    s.set_master(true);
    run(s, 30.0f);
    const Status &st = s.status();
    CHECK_NEAR(st.flow_lpm, st.target_lpm, st.target_lpm * 0.04);
    CHECK_NEAR(st.actual_rate, 200.0, 8.0);
    // sebességváltozás után is visszaáll
    s.set_param(P_sim_speed, 12.0f);
    run(s, 20.0f);
    CHECK_NEAR(s.status().flow_lpm, 16.0, 16.0 * 0.04);
}

TEST(motor_valve_regulates_to_target) {
    Sprayer s = make([](Settings &st) { st.reg_type = 0; });
    s.set_master(true);
    run(s, 40.0f);
    const Status &st = s.status();
    CHECK_NEAR(st.flow_lpm, st.target_lpm, st.target_lpm * 0.05);
    s.set_param(P_section_mode, 1);
    s.toggle_section(0);
    run(s, 30.0f);
    CHECK_NEAR(s.status().flow_lpm, s.status().target_lpm, s.status().target_lpm * 0.05);
}

TEST(motor_regulator_as_main_shutoff_runs_to_end_and_restores) {
    Sprayer s = make([](Settings &st) {
        st.reg_type = 0;
        st.reg_is_main = 1;
        st.motor_travel_s = 4.0f;
    });
    s.set_master(true);
    run(s, 30.0f);
    const float pos_before = s.status().reg.position_est;
    CHECK(pos_before > 0.05f);
    s.set_master(false);
    run(s, 2.0f);
    CHECK(s.status().reg.active);         // végállásba fut
    CHECK(!s.status().reg.dir_more);
    run(s, 5.0f);
    CHECK_NEAR(s.status().reg.position_est, 0.0, 1e-3);
    CHECK(!s.status().reg.active);
    s.set_master(true);
    run(s, 0.3f);
    CHECK(s.status().reg.dir_more);       // visszaáll a korábbi helyzetbe
    run(s, 1.0f);
    CHECK_NEAR(s.status().reg.position_est, pos_before, 0.03); // kifutás nélkül áll meg
    run(s, 15.0f);
    CHECK_NEAR(s.status().flow_lpm, s.status().target_lpm, s.status().target_lpm * 0.05);
}

TEST(manual_mode_prop_steps) {
    Sprayer s = make([](Settings &st) { st.reg_type = 1; });
    s.set_master(true);
    s.set_auto(false);
    run(s, 3.0f);
    const float d0 = s.status().reg.pwm_pct;
    s.manual_step(+1);
    s.manual_step(+1);
    run(s, 1.0f);
    CHECK_NEAR(s.status().reg.pwm_pct, d0 + 4.0, 0.5);
}

TEST(no_flow_alarm) {
    Sprayer s = make([](Settings &st) { st.sim_max_lpm = 1.0f; st.no_flow_timeout_s = 2.0f; st.reg_type = 1; st.pwm_max_pct = 10; st.pwm_min_pct = 0; });
    s.set_master(true);
    run(s, 4.0f);
    CHECK((s.status().alarms_active >> static_cast<int>(AlarmId::NoFlow)) & 1u);
    CHECK(s.status().top_alarm == AlarmId::NoFlow || s.status().top_alarm == AlarmId::RateNotHeld);
    s.ack_alarms();
    run(s, 0.1f);
    CHECK(s.status().alarms_unacked == 0);
}

// ------------------------------------------------------------------ sebesség
TEST(speed_source_selection_and_fallback) {
    Settings st = default_settings();
    IsobusSpeeds iso;
    st.speed_src = 1;
    SpeedResult r = select_speed(st, 5.0f, iso);
    CHECK(!r.valid);
    iso.ground = {true, 7.5f, 100};
    iso.wheel = {true, 9.0f, 100};
    r = select_speed(st, 5.0f, iso);
    CHECK(r.valid && r.used == SpeedSource::IsobusGround);
    CHECK_NEAR(r.kmh, 7.5, 1e-6);
    iso.machine = {true, 7.0f, 50};
    r = select_speed(st, 5.0f, iso);
    CHECK(r.used == SpeedSource::IsobusMachine);
    st.isobus_speed_pref = 2;
    r = select_speed(st, 5.0f, iso);
    CHECK(r.used == SpeedSource::IsobusWheel);
    // időtúllépés + tartalék kerék
    st.speed_src = 2;
    iso.wheel.age_ms = 5000;
    r = select_speed(st, 5.0f, iso);
    CHECK(r.valid && r.fallback && r.used == SpeedSource::Wheel);
    CHECK_NEAR(r.kmh, 5.0, 1e-6);
}

TEST(wheel_speed_from_simulated_pulses) {
    Sprayer s = make([](Settings &st) {
        st.speed_src = 0;
        st.sim_wheel = 1;
        st.sim_speed = 10.0f;
        st.wheel_ppm = 40.0f; // ritka impulzus (1 imp / 2,5 m)
    });
    run(s, 6.0f);
    CHECK_NEAR(s.status().speed_kmh, 10.0, 0.6);
}

TEST(pulse_rate_decays_to_zero_without_pulses) {
    PulseRate pr;
    PulseSample p;
    p.count = 1;
    p.last_period_us = 500000;
    p.us_since_last = 0;
    for (int i = 0; i < 40; ++i) {
        pr.update(0.05f, p, 3.0f);
        p.count = (i % 10 == 9) ? 1 : 0;
        p.us_since_last = p.count ? 0 : p.us_since_last + 50000;
    }
    CHECK(pr.hz() > 1.0f);
    p.count = 0;
    for (int i = 0; i < 80; ++i) {
        p.us_since_last += 50000;
        pr.update(0.05f, p, 3.0f);
    }
    CHECK(pr.hz() == 0.0f);
}

// ------------------------------------------------------------------ kalibrálás
TEST(flow_calibration_by_weighing) {
    FlowCalibration c;
    c.pulses = 120000;
    c.weight_before_kg = 5200;
    c.weight_after_kg = 5000;
    float l = 0, ppl = 0;
    const char *e = nullptr;
    CHECK(c.compute(1.0f, l, ppl, &e));
    CHECK_NEAR(l, 200.0, 1e-3);
    CHECK_NEAR(ppl, 600.0, 1e-2);
    CHECK(c.compute(1.25f, l, ppl, &e));
    CHECK_NEAR(l, 160.0, 1e-3);
    c.weight_after_kg = 5300;
    CHECK(!c.compute(1.0f, l, ppl, &e));
    c.weight_before_kg = c.weight_after_kg = 0;
    c.liters_entered = 300;
    CHECK(c.compute(1.0f, l, ppl, &e));
    CHECK_NEAR(ppl, 400.0, 1e-2);
}

TEST(flow_calibration_flow_in_controller) {
    Sprayer s = make([](Settings &st) { st.reg_type = 1; st.sim_speed = 0.0f; st.spray_min_speed = 1.0f; });
    s.set_master(true);
    s.set_auto(false);
    s.flow_cal_start();
    run(s, 20.0f);
    CHECK(s.status().main_open);           // álló helyzetben is kijuttat kalibrálás közben
    s.flow_cal_stop();
    const std::uint32_t pulses = s.status().flow_cal.pulses;
    CHECK(pulses > 100);
    const double liters = pulses / 600.0;
    s.flow_cal_set_liters(static_cast<float>(liters * 1.1)); // valójában 10%-kal több folyt
    run(s, 0.1f);
    CHECK(s.flow_cal_save());
    CHECK_NEAR(s.settings().flow_ppl, 600.0 / 1.1, 1.0);
}

TEST(wheel_calibration_100m) {
    Sprayer s = make([](Settings &st) { st.speed_src = 0; st.sim_wheel = 1; st.wheel_ppm = 250; st.sim_speed = 7.2f; });
    s.wheel_cal_start();
    run(s, 50.0f); // 7,2 km/h = 2 m/s → 100 m
    s.wheel_cal_stop();
    run(s, 0.1f);
    CHECK_NEAR(s.status().wheel_cal.pulses, 250, 3);
    s.wheel_cal_set_pulses(260);
    run(s, 0.1f);
    CHECK(s.wheel_cal_save());
    CHECK_NEAR(s.settings().wheel_ppm, 260, 1e-3);
}

// ------------------------------------------------------------------ tartály, TC
TEST(tank_level_and_alarms) {
    Sprayer s = make([](Settings &st) { st.tank_warn = 990; });
    s.set_master(true);
    run(s, 90.0f);
    CHECK(s.status().tank_l < 990.0f);
    CHECK((s.status().alarms_active >> static_cast<int>(AlarmId::TankLow)) & 1u);
    s.tank_set(0.0f);
    run(s, 0.2f);
    CHECK((s.status().alarms_active >> static_cast<int>(AlarmId::TankEmpty)) & 1u);
    s.tank_fill_full();
    run(s, 0.2f);
    CHECK_NEAR(s.status().tank_l, 1000.0, 1.0);
}

TEST(task_controller_section_and_rate_control) {
    Sprayer s = make([](Settings &st) { st.section_mode = 1; });
    s.set_master(true);
    TickInputs in;
    in.tc_connected = true;
    s.tc_set_section_auto(true);
    s.tc_set_section_setpoint(1, false);
    s.tc_set_rate(300.0f);
    run(s, 1.0f, in);
    CHECK(s.status().tc_section_auto);
    CHECK(s.status().section_on == 0x5);
    CHECK_NEAR(s.status().base_rate, 300.0, 1e-3);
    CHECK(s.status().rate_source == RateSource::TaskController);
    // kézi lekapcsolás felülírja a TC-t
    s.toggle_section(0);
    run(s, 0.2f, in);
    CHECK(s.status().section_on == 0x4);
    // TC kapcsolat elvesztése: vissza kézi szakaszokra és preset értékre
    in.tc_connected = false;
    run(s, 0.2f, in);
    CHECK(!s.status().tc_section_auto);
    CHECK_NEAR(s.status().base_rate, 200.0, 1e-3);
    CHECK((s.status().alarms_active >> static_cast<int>(AlarmId::TcLost)) & 1u);
}

TEST(status_json_is_wellformed_enough) {
    Sprayer s = make();
    s.set_master(true);
    run(s, 1.0f);
    const std::string js = s.status_json();
    CHECK(js.front() == '{' && js.back() == '}');
    CHECK(js.find("\"target_lpm\"") != std::string::npos);
    CHECK(js.find(",}") == std::string::npos);
    CHECK(js.find(",]") == std::string::npos);
}

TEST(ddop_hash_changes_with_geometry) {
    Settings a = default_settings();
    Settings b = a;
    CHECK(ddop_relevant_hash(a) == ddop_relevant_hash(b));
    apply_param(b, P_section_count, 5);
    CHECK(ddop_relevant_hash(a) != ddop_relevant_hash(b));
    b = a;
    apply_param(b, P_rate1, 123);
    CHECK(ddop_relevant_hash(a) == ddop_relevant_hash(b));
    b = a;
    apply_param(b, P_sec_x2, 0.35f);   // szakasz előre/hátra eltolás → új DDOP
    CHECK(ddop_relevant_hash(a) != ddop_relevant_hash(b));
    b = a;
    apply_param(b, P_sec_x5, 0.35f);   // nem létező (5.) szakasz: nem számít
    CHECK(ddop_relevant_hash(a) == ddop_relevant_hash(b));
}

TEST(hw_map_main_and_sections) {
    Settings s = default_settings();
    CHECK(s.main_out == 8);
    CHECK(s.out_enable == 0);
    Outputs o;
    o.main_valve = true;
    o.section_mask = 0b101;
    // letiltva: kiosztás van, de minden kimenet ki
    ValveMap m = map_valves(s, o, 8);
    CHECK(m.on == 0);
    CHECK(m.main_index == 7);
    CHECK(m.sections_mapped == 3);
    CHECK(m.section_of[0] == 1 && m.section_of[1] == 2 && m.section_of[2] == 3 && m.section_of[3] == 0);
    s.out_enable = 1;
    m = map_valves(s, o, 8);
    CHECK(m.on == ((1u << 7) | 0b101));
    // főelzáró az 1. kimeneten: a szakaszok eggyel arrébb
    s.main_out = 1;
    m = map_valves(s, o, 8);
    CHECK(m.main_index == 0);
    CHECK(m.section_of[1] == 1 && m.section_of[3] == 3);
    CHECK(m.on == (1u | (1u << 1) | (1u << 3)));
    // 8 szakasz + főelzáró 8 kimeneten: csak 7 szakasz fér el
    s.main_out = 8;
    s.section_count = 8;
    m = map_valves(s, o, 8);
    CHECK(m.sections_mapped == 7);
    // nincs külön főelzáró: mind a 8 szakasz
    s.main_out = 0;
    m = map_valves(s, o, 8);
    CHECK(m.sections_mapped == 8 && m.main_index == -1);
    o.main_valve = false;
    o.section_mask = 0;
    m = map_valves(s, o, 8);
    CHECK(m.on == 0);
}

TEST(hw_map_valve_levels) {
    Settings s = default_settings();
    bool a = false, b = false;
    valve_channel_levels(s, true, a, b);
    CHECK(a && !b);
    valve_channel_levels(s, false, a, b);
    CHECK(!a && b);
    s.valve_invert = 1;
    valve_channel_levels(s, true, a, b);
    CHECK(!a && b);
    s.valve_invert = 0;
    s.valve_wiring = 1;
    valve_channel_levels(s, false, a, b);
    CHECK(!a && !b);
    valve_channel_levels(s, true, a, b);
    CHECK(a && !b);
    // háromvezetékes: a vezérlőláb zárva is határozott (GND), nem lebeg
    s.valve_wiring = 2;
    valve_channel_levels(s, true, a, b);
    CHECK(a && !b);
    valve_channel_levels(s, false, a, b);
    CHECK(!a && b);
    s.valve_invert = 1;
    valve_channel_levels(s, true, a, b);
    CHECK(!a && b);
}

TEST(hw_map_regulator_drive) {
    Settings s = default_settings();
    Outputs o;
    o.reg_active = true;
    o.reg_pwm_pct = 40.0f;
    o.reg_dir_level = true;
    RegulatorDrive d = regulator_drive(s, o);
    CHECK(!d.enable && d.in1_pct == 0.0f && d.in2_pct == 0.0f);
    s.out_enable = 1;
    d = regulator_drive(s, o);
    CHECK(d.enable && d.in1_pct == 40.0f && d.in2_pct == 0.0f);
    o.reg_dir_level = false;
    d = regulator_drive(s, o);
    CHECK(d.in1_pct == 0.0f && d.in2_pct == 40.0f);
    s.reg_type = 1;
    d = regulator_drive(s, o);
    CHECK(d.in1_pct == 40.0f && d.in2_pct == 0.0f);
    o.reg_active = false;
    d = regulator_drive(s, o);
    CHECK(d.enable && d.in1_pct == 0.0f && d.in2_pct == 0.0f);
    o.reg_active = true;
    o.reg_pwm_pct = 150.0f;
    d = regulator_drive(s, o);
    CHECK(d.in1_pct == 100.0f);
}

// ------------------------------------------------------------------ nyomás
TEST(theoretical_pressure_from_iso_nozzle) {
    CHECK_NEAR(nozzle_q3bar(4), 1.2, 1e-6);               // 03 kék
    CHECK_NEAR(theoretical_pressure(1.2f, 4), 3.0, 1e-4); // névleges átfolyás = 3 bar
    CHECK_NEAR(theoretical_pressure(0.6f, 4), 0.75, 1e-4);// fele átfolyás = negyed nyomás
    CHECK_NEAR(theoretical_pressure(1.6f, 6), 3.0, 1e-4); // 04 piros
    CHECK(theoretical_pressure(0.0f, 4) == 0.0f);
    CHECK_NEAR(nozzle_q3bar(10), 4.0, 1e-6);              // 10 világoskék: az utolsó ISO
    CHECK_NEAR(nozzle_q3bar(999), 31.6, 1e-4);            // tartományon kívül: a legnagyobb lapka
    // TeeJet CP4916 lapka a listában az ISO-k után: -47 = 11 + 27; a gyári táblázat 1 baron 0,63, 4 baron 1,26 l/perc
    CHECK(!nozzle_is_cp(10) && nozzle_is_cp(11));
    CHECK_NEAR(nozzle_q3bar(11 + 27), 1.09, 1e-4);
    CHECK_NEAR(theoretical_pressure(0.63f, 11 + 27), 1.0, 0.01);
    CHECK_NEAR(theoretical_pressure(1.26f, 11 + 27), 4.0, 0.03);
    // sűrűség: UAN 1,28 kg/l – ugyanahhoz az átfolyáshoz 1,28-szoros nyomás kell
    CHECK_NEAR(theoretical_pressure_q3(1.2f, 1.2f, 1.28f), 3.0 * 1.28, 1e-3);
}

TEST(nozzle_cp_disc_pressure_range_and_combos) {
    // tandem: A = ISO 04, B = CP4916-47 lapka; a lapka a saját nyomástartományával (0,5-4 bar)
    Settings s = default_settings();
    s.holder_type = 1;
    s.nozzle_iso = 6;
    s.noz_iso_b = 11 + 27;
    s.cp_p_min = 0.5f;
    s.cp_p_max = 4.0f;
    normalize(s);
    float lo = 0, hi = 0;
    combo_pressure_range(s, 0x2, lo, hi);
    CHECK_NEAR(lo, 0.5, 1e-4);
    CHECK_NEAR(hi, 4.0, 1e-4);
    combo_pressure_range(s, 0x3, lo, hi);   // vegyes: a két tartomány metszete
    CHECK_NEAR(lo, 1.5, 1e-4);
    CHECK_NEAR(hi, 4.0, 1e-4);
    NozzleCombo c[COMBO_COUNT];
    const int n = usable_combos(s, c);
    CHECK(n == 3);
    CHECK(c[0].mask == 0x2);   // a lapka a kisebb (1,09 < 1,6)
    CHECK_NEAR(c[0].q_min, 1.09 * std::sqrt(0.5 / 3.0), 1e-3);
    // sűrűbb folyadék: ugyanazon a nyomáson kevesebb folyik
    s.liquid_density = 1.28f;
    usable_combos(s, c);
    CHECK_NEAR(c[0].q_max, 1.09 * std::sqrt(4.0 / 3.0) / std::sqrt(1.28), 1e-3);
}

TEST(pressure_theory_while_spraying) {
    // 200 l/ha, 8 km/h, 4 m, 0,5 m fúvókatáv (8 fúvóka): 10,67 l/perc → 1,333 l/perc/fúvóka; 03-as: 3,7 bar
    Sprayer s = make();
    s.set_master(true);
    run(s, 25.0f);
    const Status &st = s.status();
    CHECK(st.main_open);
    CHECK(!st.pressure_measured);
    CHECK_NEAR(st.nozzle_lpm, 1.333, 0.05);
    CHECK_NEAR(st.pressure_theory_bar, 3.7, 0.25);
    CHECK_NEAR(st.pressure_target_bar, 3.7, 0.05);
    CHECK_NEAR(st.pressure_bar, st.pressure_theory_bar, 1e-6);
    // master KI: nincs kijuttatás, a nyomás 0
    s.set_master(false);
    run(s, 1.0f);
    CHECK(s.status().pressure_bar == 0.0f);
}

TEST(pressure_sensor_scaling_zero_and_alarms) {
    Sprayer s = make([](Settings &st) {
        st.press_src = 1;
        st.press_v0 = 0.5f;
        st.press_v1 = 4.5f;
        st.press_range = 10.0f;
        st.press_max = 8.0f;
    });
    TickInputs in;
    in.pressure_valid = true;
    in.pressure_v = 2.5f;   // a tartomány közepe: 5 bar
    run(s, 0.5f, in);
    CHECK(s.status().pressure_measured);
    CHECK_NEAR(s.status().pressure_bar, 5.0, 1e-3);
    // nyomásmentesen 0,6 V (0,25 bar) → nullázás
    in.pressure_v = 0.6f;
    run(s, 0.5f, in);
    CHECK_NEAR(s.status().pressure_bar, 0.25, 1e-3);
    CHECK(s.pressure_zero());
    run(s, 0.2f, in);
    CHECK_NEAR(s.status().pressure_bar, 0.0, 1e-3);
    CHECK_NEAR(s.settings().press_offset, -0.25, 0.006);
    // túl nagy nyomás 2 s után riaszt (álló gépen is, ha mért)
    in.pressure_v = 4.4f;
    run(s, 2.5f, in);
    CHECK((s.status().alarms_active >> static_cast<unsigned>(AlarmId::PressureHigh)) & 1u);
    // szakadt szenzor (0 V) → szenzorhiba, nincs érvényes nyomás, nullázás tiltva
    in.pressure_v = 0.0f;
    run(s, 2.5f, in);
    CHECK(!s.status().pressure_valid);
    CHECK((s.status().alarms_active >> static_cast<unsigned>(AlarmId::PressureSensor)) & 1u);
    CHECK(!s.pressure_zero());
    // elméleti módban nem nullázható
    Sprayer t = make();
    CHECK(!t.pressure_zero());
}

// ------------------------------------------------------------------ szakaszok sorban
TEST(sections_from_left_and_right) {
    Sprayer s = make([](Settings &st) { st.section_count = 5; });
    run(s, 0.1f);
    auto mask = [&]() { return s.status().section_manual; };
    CHECK(mask() == 0b11111);
    s.sections_from_left(true);
    run(s, 0.1f);
    CHECK(mask() == 0b11110);
    s.sections_from_left(true);
    run(s, 0.1f);
    CHECK(mask() == 0b11100);
    s.sections_from_left(false);   // visszanyit kifelé: a 2. szakasz
    run(s, 0.1f);
    CHECK(mask() == 0b11110);
    s.sections_from_right(true);
    s.sections_from_right(true);
    run(s, 0.1f);
    CHECK(mask() == 0b00110);
    s.sections_from_right(false);
    run(s, 0.1f);
    CHECK(mask() == 0b01110);
    // mind zárva: balról nyitás a jobb szélsővel kezd (a fordított sorrend visszaállítása), jobbról a bal szélsővel
    s.set_all_sections(false);
    s.sections_from_left(false);
    run(s, 0.1f);
    CHECK(mask() == 0b10000);
    s.set_all_sections(false);
    s.sections_from_right(false);
    run(s, 0.1f);
    CHECK(mask() == 0b00001);
    // nincs mit zárni / nyitni: nem változik
    s.set_all_sections(true);
    s.sections_from_left(false);
    run(s, 0.1f);
    CHECK(mask() == 0b11111);
    std::string err;
    CHECK(apply_command(s, "sec_right_close", 0, err));
    run(s, 0.1f);
    CHECK(mask() == 0b01111);
}

// ------------------------------------------------------------------ szélszóró fúvókák
TEST(edge_nozzles_independent_and_linked) {
    Sprayer s = make([](Settings &st) {
        st.edge_l_mode = 1;    // önálló
        st.edge_r_mode = 2;    // a 3. szakasszal
        st.edge_r_sec = 3;
    });
    run(s, 0.2f);
    CHECK(s.status().edge_on == 0);       // főkapcsoló KI
    s.set_master(true);
    run(s, 0.2f);
    CHECK(s.status().edge_on == 0b10);    // jobb: a 3. szakasszal megy
    s.toggle_edge(0);
    run(s, 0.2f);
    CHECK(s.status().edge_on == 0b11);
    CHECK(s.outputs().edge == 0b11);
    s.set_section(2, false);              // 3. szakasz KI → a jobb szélszóró is
    run(s, 0.2f);
    CHECK(s.status().edge_on == 0b01);
    s.set_master(false);
    run(s, 0.2f);
    CHECK(s.status().edge_on == 0);       // zárt főelzárónál semmi
    CHECK(s.status().edge_manual == 0b01);// a kézi választás megmarad
}

TEST(hw_map_edge_outputs) {
    Settings s = default_settings();
    s.out_enable = 1;
    s.main_out = 1;
    s.edge_l_mode = 1;
    s.edge_l_out = 2;
    s.edge_r_mode = 2;
    s.edge_r_out = 8;
    Outputs o;
    o.main_valve = true;
    o.section_mask = 0b111;
    o.edge = 0b10;
    ValveMap m = map_valves(s, o, 8);
    CHECK(m.main_index == 0 && m.edge_index[0] == 1 && m.edge_index[1] == 7);
    CHECK(m.section_of[2] == 1 && m.section_of[3] == 2 && m.section_of[4] == 3);
    CHECK(m.on == (1u | (1u << 2) | (1u << 3) | (1u << 4) | (1u << 7)));
    // ütköző kiosztás (a főelzáró kimenetére tett szélszóró) kimarad; kikapcsolt szélszóró nem foglal
    s.edge_l_out = 1;
    s.edge_r_mode = 0;
    m = map_valves(s, o, 8);
    CHECK(m.edge_index[0] == -1 && m.edge_index[1] == -1);
    CHECK(m.section_of[1] == 1);
}


// ------------------------------------------------------------------ több fúvókás tartó (K5)
static Settings tandem_settings() {
    Settings s = default_settings();
    s.holder_type = 1;   // tandem
    s.nozzle_iso = 2;    // A: 02
    s.noz_iso_b = 6;     // B: 04
    s.p_work_min = 1.5f;
    s.p_work_max = 5.0f;
    s.droplet = 3;
    normalize(s);
    return s;
}

TEST(nozzle_combos_sorted_and_limited) {
    Settings s = tandem_settings();
    NozzleCombo c[COMBO_COUNT];
    int n = usable_combos(s, c);
    CHECK(n == 3);
    CHECK(c[0].mask == 0x1 && c[1].mask == 0x2 && c[2].mask == 0x3);
    CHECK_NEAR(c[2].q3, row_q3(s, 0) + row_q3(s, 1), 1e-4);
    CHECK_NEAR(c[0].q_min, c[0].q3 * std::sqrt(1.5f / 3.0f), 1e-3);
    CHECK_NEAR(c[0].q_max, c[0].q3 * std::sqrt(5.0f / 3.0f), 1e-3);
    // tiltás: az A+B kombináció (5.) kikapcsolva
    s.comb5 = 0;
    n = usable_combos(s, c);
    CHECK(n == 2);
    // quattro, legfeljebb 2 fúvóka együtt: 4 egyes + 6 páros = 10 (azonos átfolyásúak összevonva)
    Settings q = default_settings();
    q.holder_type = 2;
    q.nozzle_iso = 0;
    q.noz_iso_b = 2;
    q.noz_iso_c = 4;
    q.noz_iso_d = 8;
    q.noz_max = 2;
    normalize(q);
    n = usable_combos(q, c);
    CHECK(n >= 8 && n <= 10);
    for (int i = 0; i < n; ++i) {
        int bits = 0;
        for (int b = 0; b < 4; ++b) bits += (c[i].mask >> b) & 1;
        CHECK(bits <= 2);
        if (i) CHECK(c[i].q3 > c[i - 1].q3);
    }
    CHECK(std::string(combo_name(0x5)) == "A+C");
}

TEST(nozzle_switch_point_follows_droplet_slider) {
    Settings s = tandem_settings();
    NozzleCombo c[COMBO_COUNT];
    usable_combos(s, c);
    // B → A+B: átfedő tartomány [AB.q_min, B.q_max]
    s.droplet = 1;
    const float early = combo_switch_point(s, c[1], c[2]);
    s.droplet = 6;
    const float late = combo_switch_point(s, c[1], c[2]);
    CHECK(early < late);
    CHECK(early >= c[2].q_min - 1e-4 && late <= c[1].q_max + 1e-4);
    // A → B: nincs átfedés (02 és 04 között rés) → a rés közepén vált
    bool gap = false;
    const float mid = combo_switch_point(s, c[0], c[1], &gap);
    CHECK(gap);
    CHECK_NEAR(mid, 0.5f * (c[0].q_max + c[1].q_min), 1e-3);
    CHECK_NEAR(speed_for_flow(1.0f, 200.0f, 0.5f), 6.0f, 1e-4);
}

TEST(nozzle_selector_hysteresis) {
    Settings s = tandem_settings();
    NozzleCombo c[COMBO_COUNT];
    usable_combos(s, c);
    NozzleSelector sel;
    CHECK(sel.select(s, c[0].q3) == 0x1);
    CHECK(sel.select(s, c[2].q3) == 0x3);
    const float sp = combo_switch_point(s, c[1], c[2]);
    // a váltási pont alatt kicsivel (a hiszterézisen belül) marad az A+B
    CHECK(sel.select(s, sp * 0.99f) == 0x3);
    CHECK(sel.select(s, sp * 0.9f) == 0x2);
    CHECK(sel.select(s, sp * 1.01f) == 0x2);
    CHECK(sel.select(s, sp * 1.1f) == 0x3);
}

TEST(sprayer_nozzle_change_with_overlap) {
    Sprayer s = make([](Settings &st) {
        st = tandem_settings();
        st.speed_src = 3;
        st.sim_flow = 1;
        st.sim_speed = 5.0f;      // 200 l/ha, 0,5 m, 5 km/h → 0,83 l/perc → A
        st.noz_overlap_ms = 400;
    });
    s.set_master(true);
    run(s, 3.0f);
    CHECK(s.status().noz_mask == 0x1);
    CHECK(s.outputs().rows == 0x1);
    s.set_param(P_sim_speed, 9.0f);   // 1,5 l/perc → B
    bool both = false;
    TickInputs in;
    in.dt_s = 0.05f;
    int both_ticks = 0;
    for (int i = 0; i < 60; ++i) {
        s.tick(in);
        if (s.outputs().rows == 0x3) { both = true; ++both_ticks; }
    }
    CHECK(both);                      // előbb az új BE, a régi csak utána KI
    CHECK(both_ticks >= 6 && both_ticks <= 10);
    CHECK(s.status().noz_mask == 0x2);
    CHECK(s.outputs().rows == 0x2);
    // kézi mód: a C/D sor nem létezik tandemnél; az A sor hozzáadása
    s.nozzle_toggle(0);
    run(s, 1.0f);
    CHECK(!s.status().noz_auto);
    CHECK(s.status().noz_mask == 0x3);
    s.nozzle_toggle(3);
    run(s, 1.0f);
    CHECK(s.status().noz_mask == 0x3);
    s.nozzle_auto();
    run(s, 1.0f);
    CHECK(s.status().noz_auto && s.status().noz_mask == 0x2);
    // főelzáró zárva → nincs sorkimenet
    s.set_master(false);
    run(s, 1.0f);
    CHECK(s.outputs().rows == 0);
}

TEST(main_valve_mode_and_invert) {
    Settings s = default_settings();
    bool a, b;
    main_valve_levels(s, true, a, b);
    CHECK(a && !b);
    main_valve_levels(s, false, a, b);
    CHECK(!a && b);                   // polaritásváltós: zárásnál fordítva
    s.main_mode = 1;                  // csak kivezérlés
    main_valve_levels(s, false, a, b);
    CHECK(!a && !b);
    main_valve_levels(s, true, a, b);
    CHECK(a && !b);
    s.main_invert = 1;
    main_valve_levels(s, true, a, b);
    CHECK(!a && !b);
    main_valve_levels(s, false, a, b);
    CHECK(a && !b);
    CHECK(board_output_count(s, 8) == 8);
    s.io_ext = 1;
    CHECK(board_output_count(s, 8) == 16);
}

TEST(hw_map_nozzle_rows_and_16_outputs) {
    Settings s = tandem_settings();
    s.out_enable = 1;
    s.main_out = 1;
    s.noz_out_a = 2;
    s.noz_out_b = 3;
    s.section_count = 5;
    normalize(s);
    Outputs o;
    o.main_valve = true;
    o.section_mask = 0b11111;
    o.rows = 0x2;
    ValveMap m = map_valves(s, o, 8);
    CHECK(m.row_index[0] == 1 && m.row_index[1] == 2);
    CHECK(m.section_of[3] == 1 && m.section_of[7] == 5);
    CHECK(m.on == (1u | (1u << 2) | 0xF8u));
    // 16 kimenet: 13 szakasz is elfér
    s.io_ext = 1;
    s.section_count = 13;
    normalize(s);
    o.section_mask = 0x1FFF;
    m = map_valves(s, o, board_output_count(s, 8));
    CHECK(m.section_of[15] == 13);
    CHECK(m.sections_mapped == 13);
}

// ------------------------------------------------------------------ AgOpenGPS
TEST(aog_speed_and_section_control) {
    Sprayer s = make([](Settings &st) {
        st.speed_src = 4;
        st.aog_enable = 1;
        st.sec_src = 1;
        st.tc_sec = 1;
    });
    TickInputs in;
    in.isobus.aog = {true, 10.0f, 100};
    in.aog.connected = true;
    in.aog.sections_valid = true;
    in.aog.sections = 0b101;
    s.set_master(true);
    run(s, 1.0f, in);
    CHECK(s.status().speed_src == SpeedSource::Aog);
    CHECK_NEAR(s.status().speed_kmh, 10.0, 1e-4);
    CHECK(s.status().aog_section_auto);
    CHECK(s.status().section_on == 0b101);
    // kapcsolat megszakad: kézi előválasztás marad, riasztás
    in.aog.connected = false;
    in.isobus.aog.age_ms = 5000;
    run(s, 0.5f, in);
    CHECK(!s.status().aog_section_auto);
    CHECK(!s.status().speed_valid);
    CHECK((s.status().alarms_active >> static_cast<unsigned>(AlarmId::AogLost)) & 1u);
}

// ------------------------------------------------------------------ AgOpenGPS protokoll (UDP)
namespace {
std::vector<std::uint8_t> aog_frame(std::uint8_t pgn, std::vector<std::uint8_t> data) {
    std::vector<std::uint8_t> f = {0x80, 0x81, 0x7F, pgn, static_cast<std::uint8_t>(data.size())};
    f.insert(f.end(), data.begin(), data.end());
    f.push_back(0);
    f.back() = aog::checksum(f.data(), f.size());
    return f;
}
} // namespace

TEST(aog_protocol_frames) {
    aog::Link link;
    std::vector<std::vector<std::uint8_t>> sent;
    const aog::Link::Sender send = [&](const std::uint8_t *d, std::size_t n) {
        sent.emplace_back(d, d + n);
        return true;
    };
    // hello → gépmodul válasz (érvényes keret)
    auto hello = aog_frame(200, {56, 0, 0, 0});
    link.on_packet(hello.data(), hello.size(), 1000, send);
    CHECK(sent.size() == 1 && aog::valid_frame(sent[0].data(), sent[0].size()) && sent[0][3] == 0x7B);
    // PGN 254: 12,3 km/h
    auto steer = aog_frame(254, {123, 0, 0, 0, 0, 0, 0, 0});
    link.on_packet(steer.data(), steer.size(), 1100, send);
    CHECK(link.speed_valid(1200));
    CHECK_NEAR(link.speed_kmh(), 12.3, 1e-4);
    CHECK(!link.speed_valid(1100 + 2000));
    // PGN 239: szakaszok 1, 3 és 9
    std::vector<std::uint8_t> m(8, 0);
    m[1] = 80;          // sebesség (8,0 km/h)
    m[6] = 0b101;       // 1–8
    m[7] = 0b1;         // 9–16
    auto mach = aog_frame(239, m);
    link.on_packet(mach.data(), mach.size(), 1300, send);
    CHECK(link.sections_valid(1400));
    CHECK(link.sections() == 0x105);
    CHECK(link.connected(1400) && !link.connected(1300 + 2500));
    // hibás ellenőrzőösszeg: eldobva
    auto bad = aog_frame(254, {200, 0, 0, 0, 0, 0, 0, 0});
    bad.back() ^= 0xFF;
    link.on_packet(bad.data(), bad.size(), 1500, send);
    CHECK_NEAR(link.speed_kmh(), 12.3, 1e-4);
    CHECK(link.stats().rx_rejected == 1);
    // festés: munka közben kézi módban a bekapcsolt szakaszok (PGN 234), kiemeléskor KI
    sent.clear();
    aog::PaintState p;
    p.enabled = true;
    p.work = true;
    p.mode = 1;
    p.sections = 3;
    p.on_mask = 0b011;
    link.update(2000, p, send);
    CHECK(!sent.empty() && sent[0][3] == 0xEA && sent[0][5] == 0x01 && sent[0][9] == 0b011 && sent[0][10] == 0b100);
    sent.clear();
    p.work = false;
    link.update(2100, p, send);
    CHECK(!sent.empty() && sent[0][5] == 0x02);
}

TEST(aog_auto_mode_keeps_working_and_reports_manual_off) {
    aog::Link link;
    std::vector<std::vector<std::uint8_t>> sent;
    const aog::Link::Sender send = [&](const std::uint8_t *d, std::size_t n) {
        sent.emplace_back(d, d + n);
        return true;
    };
    auto hello = aog_frame(200, {56, 0, 0, 0});
    link.on_packet(hello.data(), hello.size(), 1000, send);
    sent.clear();
    // automata mód, főkapcsoló BE: főkapcsoló-bit BE, minden szakasz automata
    aog::PaintState p;
    p.enabled = true;
    p.work = true;
    p.mode = 0;
    p.sections = 4;
    link.update(2000, p, send);
    CHECK(!sent.empty() && sent[0][5] == 0x01 && sent[0][6] == 0x0F && sent[0][10] == 0);
    // a kezelő a permetezőn lekapcsolja a 2. szakaszt: az AOG-nak kézi KI, a többi automata
    sent.clear();
    p.manual_off = 0b0010;
    link.update(2100, p, send);
    CHECK(!sent.empty() && sent[0][5] == 0x01 && sent[0][6] == 0x0D && sent[0][10] == 0x02);
}

TEST(sprayer_paint_work_follows_master_not_main_valve) {
    // ha az AOG minden szakaszt lekapcsol, a főelzáró zár, de a főkapcsoló BE marad
    Sprayer s = make([](Settings &st) {
        st.speed_src = 3;
        st.sim_speed = 8.0f;
        st.sim_flow = 1;
    });
    s.set_master(true);
    run(s, 1.0f);
    CHECK(s.status().master);
    s.set_all_sections(false);
    run(s, 1.0f);
    CHECK(!s.status().main_open);
    CHECK(s.status().master);   // main.cpp ebből küldi a munkakapcsolót az AOG-nak
    CHECK(s.status().section_manual == 0);
}

TEST(light_droplet_and_nozzle_participation) {
    Sprayer s = make([](Settings &st) {
        st.light_out = 5;
        st.out_enable = 1;
        st.droplet = 3;
    });
    s.toggle_light();
    run(s, 0.2f);
    CHECK(s.status().light_on && s.outputs().light);
    ValveMap m = map_valves(s.settings(), s.outputs(), 8);
    CHECK(m.light_index == 4 && ((m.on >> 4) & 1u));
    s.toggle_light();
    run(s, 0.2f);
    CHECK(!s.outputs().light);
    s.droplet_step(+1);
    CHECK(s.settings().droplet == 4);
    for (int i = 0; i < 5; ++i) s.droplet_step(+1);
    CHECK(s.settings().droplet == 6);
    for (int i = 0; i < 9; ++i) s.droplet_step(-1);
    CHECK(s.settings().droplet == 1);
    // lámpa kimenet nélkül nem kapcsolható
    Sprayer s2 = make([](Settings &) {});
    s2.toggle_light();
    run(s2, 0.2f);
    CHECK(!s2.status().light_on);

    // quattro, a D fúvóka (pl. folyékony műtrágya) nem vesz részt az automatában
    Settings q = default_settings();
    q.holder_type = 2;
    q.nozzle_iso = 0;
    q.noz_iso_b = 2;
    q.noz_iso_c = 4;
    q.noz_iso_d = 8;
    q.noz_auto_d = 0;
    normalize(q);
    NozzleCombo c[COMBO_COUNT];
    const int n = usable_combos(q, c);
    CHECK(n >= 3);
    for (int i = 0; i < n; ++i) CHECK(!(c[i].mask & 0x8));
    // ha semmi nem vesz részt, az első engedett fúvóka (itt: senki → A)
    q.noz_auto_a = q.noz_auto_b = q.noz_auto_c = 0;
    q.noz_auto_d = 1;
    NozzleSelector sel;
    CHECK(sel.select(q, 1.0f) == 0x8);   // csak D maradt: egyedül D kombináció
}

TEST(nozzle_preview_when_not_spraying) {
    Sprayer s = make([](Settings &st) {
        st = tandem_settings();
        st.speed_src = 3;
        st.sim_flow = 1;
        st.sim_speed = 9.0f;   // 1,5 l/perc → B, akkor is, ha nem permetez
    });
    run(s, 2.0f);
    CHECK(!s.status().main_open);
    CHECK(s.status().noz_mask == 0x2);
    CHECK(s.outputs().rows == 0);   // a kimenet viszont nem kapcsol
}

TEST(hw_map_32_outputs) {
    Settings s = default_settings();
    s.out_enable = 1;
    s.main_out = 32;
    s.io_ext = 3;
    s.section_count = 16;
    normalize(s);
    CHECK(board_output_count(s, 8) == 32);
    s.io_ext = 2;
    CHECK(board_output_count(s, 8) == 24);
    s.io_ext = 3;
    Outputs o;
    o.main_valve = true;
    o.section_mask = 0xFFFF;
    ValveMap m = map_valves(s, o, 32);
    CHECK(m.main_index == 31 && ((m.on >> 31) & 1u));
    CHECK(m.sections_mapped == 16 && m.section_of[15] == 16);
}

TEST(no_circulation_keeps_sections_open) {
    Sprayer s = make([](Settings &st) {
        st.section_count = 3;
        st.circulation = 1;   // nincs cirkulációs kör
        st.edge_l_mode = 1;
    });
    s.toggle_edge(0);
    run(s, 0.5f);
    CHECK(!s.status().master && !s.outputs().main_valve);
    CHECK(s.outputs().section_mask == 0b111);   // a főkapcsoló KI sem zárja a kiválasztott szakaszokat
    CHECK(s.outputs().edge == 0x1);
    s.toggle_section(1);
    run(s, 0.5f);
    CHECK(s.outputs().section_mask == 0b101);   // a saját kiválasztásuk szerint mozognak
    // cirkulációs körrel: a főelzáróval együtt zárnak (mint eddig)
    Sprayer c = make([](Settings &st) { st.section_count = 3; });
    run(c, 0.5f);
    CHECK(c.outputs().section_mask == 0);
}

TEST(grease_follows_sections_not_main_valve) {
    // cirkulációs körrel: a szakaszok a főelzáróval zárnak → a zsírzó is áll; főkapcsoló BE → jár
    Sprayer s = make([](Settings &st) {
        st.section_count = 3;
        st.grease_out = 6;
        st.out_enable = 1;
    });
    run(s, 0.5f);
    CHECK(s.status().grease_used && s.status().grease_mode == 0);
    CHECK(s.outputs().section_mask == 0 && !s.outputs().grease);
    s.set_master(true);
    run(s, 1.0f);
    CHECK(s.outputs().section_mask != 0 && s.outputs().grease && s.status().grease_on);
    ValveMap m = map_valves(s.settings(), s.outputs(), 8);
    CHECK(m.grease_index == 5 && ((m.on >> 5) & 1u) && output_label(s.settings(), m, 5) == "Zsírzó");
    // a szakaszok egyenként: amíg egy is nyitva, jár; ha mind zárva, megáll
    s.set_section(0, false);
    s.set_section(1, false);
    run(s, 0.5f);
    CHECK(s.outputs().grease);
    s.set_section(2, false);
    run(s, 0.5f);
    CHECK(s.outputs().section_mask == 0 && !s.outputs().grease);
    s.set_section(1, true);
    run(s, 0.5f);
    CHECK(s.outputs().grease);
    // kézi BE: szakaszok nélkül is jár; kézi KI: szakaszokkal sem; újra automata
    s.set_all_sections(false);
    s.grease_cycle();
    run(s, 0.5f);
    CHECK(s.status().grease_mode == 1 && s.outputs().grease);
    s.set_all_sections(true);
    s.grease_cycle();
    run(s, 0.5f);
    CHECK(s.status().grease_mode == 2 && s.outputs().section_mask != 0 && !s.outputs().grease);
    s.grease_cycle();
    run(s, 0.5f);
    CHECK(s.status().grease_mode == 0 && s.outputs().grease);
    // cirkulációs kör nélkül a szakaszok a főkapcsolótól függetlenül nyitva → a zsírzó is jár
    Sprayer n = make([](Settings &st) {
        st.section_count = 2;
        st.circulation = 1;
        st.grease_out = 3;
    });
    run(n, 0.5f);
    CHECK(!n.status().master && n.outputs().section_mask == 0b11 && n.outputs().grease);
    // zsírzó kimenet nélkül: nincs gomb, nincs kimenet, a gomb nem vált módot
    Sprayer z = make([](Settings &st) { st.circulation = 1; });
    z.grease_cycle();
    run(z, 0.5f);
    CHECK(!z.status().grease_used && z.status().grease_mode == 0 && !z.outputs().grease);
    // a kimenet kivétele visszaállít automatára
    Sprayer k = make([](Settings &st) { st.grease_out = 4; });
    k.grease_cycle();
    CHECK(k.set_param(P_grease_out, 0.0f));
    run(k, 0.2f);
    CHECK(k.status().grease_mode == 0);
    // a zsírzó (és a lámpa) relékimenete polaritásváltás nélkül: 1. láb BE, 2. láb mindig GND
    bool a = true, b = true;
    plain_output_levels(false, a, b);
    CHECK(!a && !b);
    plain_output_levels(true, a, b);
    CHECK(a && !b);
    // ütköző kiosztás: a lámpával azonos kimenet nem kap zsírzót
    Settings c = default_settings();
    c.light_out = 2;
    c.grease_out = 2;
    ValveMap mc = map_valves(c, Outputs{}, 8);
    CHECK(mc.light_index == 1 && mc.grease_index == -1);
}

TEST(work_switch_no_nc_and_tc_condition) {
    auto mk = [](int mode, int tc) {
        return make([mode, tc](Settings &st) {
            st.speed_src = 3;
            st.sim_speed = 8.0f;
            st.sim_flow = 1;
            st.work_sw = mode;
            st.work_sw_tc = tc;
        });
    };
    TickInputs in;
    in.dt_s = 0.05f;
    in.work_input = true;
    // NO: munkában zár (szint = true)
    Sprayer s = mk(1, 1);
    s.set_master(true);
    in.work_level = false;
    for (int i = 0; i < 20; ++i) s.tick(in);
    CHECK(s.status().work_used && !s.status().work_down);
    CHECK(!s.status().main_open && s.status().block == BlockReason::WorkUp);
    in.work_level = true;
    for (int i = 0; i < 3; ++i) s.tick(in);   // 300 ms pergésszűrés: még nem
    CHECK(!s.status().main_open);
    for (int i = 0; i < 10; ++i) s.tick(in);
    CHECK(s.status().work_down && s.status().main_open);
    // NC: munkában bont
    Sprayer nc = mk(2, 1);
    nc.set_master(true);
    in.work_level = false;
    for (int i = 0; i < 20; ++i) nc.tick(in);
    CHECK(nc.status().work_down && nc.status().main_open);
    // nincs bemenet a panelen: nem feltétel
    Sprayer none = mk(1, 1);
    none.set_master(true);
    TickInputs in2;
    in2.dt_s = 0.05f;
    for (int i = 0; i < 20; ++i) none.tick(in2);
    CHECK(!none.status().work_used && none.status().main_open);
}

TEST(holder_sectioning_two_sections_tandem) {
    // a saját gép: tandem, 2 szakasz, nincs szakaszszelep – főelzáró + 1A, 1B, 2A, 2B
    Settings s = default_settings();
    s.out_enable = 1;
    s.holder_type = 1;
    s.section_ctrl = 1;
    s.section_count = 2;
    s.main_out = 1;
    s.light_out = 8;
    normalize(s);
    CHECK(holder_sectioning(s));
    Outputs o;
    o.main_valve = true;
    o.section_mask = 0b10;   // csak a 2. szakasz
    o.rows = 0x1;            // A sor
    ValveMap m = map_valves(s, o, 8);
    CHECK(m.sections_mapped == 2);
    CHECK(m.holder_of[1] == 1 && m.holder_of[2] == 2 && m.holder_of[3] == 5 && m.holder_of[4] == 6);
    CHECK(output_label(s, m, 0) == "Főelzáró");
    CHECK(output_label(s, m, 4) == "2B");
    CHECK(output_label(s, m, 7) == "Lámpa");
    CHECK(m.on == (1u | (1u << 3)));   // főelzáró + 2A
    o.rows = 0x3;                      // váltás közben átfedés: A és B is
    m = map_valves(s, o, 8);
    CHECK(m.on == (1u | (1u << 3) | (1u << 4)));
    // szakaszszelepes (mátrix) módban a régi kiosztás
    s.section_ctrl = 0;
    s.noz_out_a = 2;
    s.noz_out_b = 3;
    m = map_valves(s, o, 8);
    CHECK(m.row_index[0] == 1 && m.section_of[3] == 1 && m.holder_of[3] == 0);
}

TEST(parse_ipv4_and_settings) {
    std::uint8_t ip[4];
    CHECK(parse_ipv4("192.168.5.132", ip) && ip[0] == 192 && ip[3] == 132);
    CHECK(!parse_ipv4("192.168.5", ip));
    CHECK(!parse_ipv4("256.1.1.1", ip));
    CHECK(!parse_ipv4("1.2.3.4x", ip));
    Settings s = default_settings();
    CHECK(std::strcmp(s.aog_ip, "192.168.5.132") == 0);
    CHECK(!param_set_str(s, P_aog_ip, "x"));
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
