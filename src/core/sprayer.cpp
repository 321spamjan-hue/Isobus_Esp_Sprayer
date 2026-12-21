#include "sprayer/sprayer.hpp"
#include "sprayer/hw_map.hpp"

#include <cmath>
#include <cstdio>
#include <cstring>

namespace sprayer {
namespace {
float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }

const AlarmInfo ALARMS[] = {
    {"NO_FLOW", "Nincs átfolyás", Severity::Alarm},
    {"RATE_NOT_HELD", "Előírt érték nem tartható", Severity::Alarm},
    {"NO_SPEED", "Nincs sebességjel", Severity::Alarm},
    {"SPEED_FALLBACK", "ISOBUS sebesség kiesett, kerékszenzor", Severity::Warning},
    {"TANK_LOW", "Tartály alacsony szint", Severity::Warning},
    {"TANK_EMPTY", "Tartály üres", Severity::Alarm},
    {"FLOW_NOT_CAL", "Átfolyásmérő nincs kalibrálva", Severity::Info},
    {"WHEEL_NOT_CAL", "Kerékszenzor nincs kalibrálva", Severity::Info},
    {"SECTION_WIDTH", "Szakaszszélességek összege eltér", Severity::Warning},
    {"SIMULATION", "Szimuláció aktív", Severity::Info},
    {"TC_LOST", "Task Controller kapcsolat megszakadt", Severity::Warning},
    {"PRESSURE_LOW", "Nyomás a minimum alatt", Severity::Warning},
    {"PRESSURE_HIGH", "Nyomás a maximum fölött", Severity::Alarm},
    {"PRESSURE_SENSOR", "Nyomásszenzor hiba (jel a tartományon kívül)", Severity::Warning},
    {"AOG_LOST", "AgOpenGPS kapcsolat megszakadt", Severity::Warning},
    {"OUTPUTS_OFF", "Kimenetek letiltva (Beállítások / Kimenetek)", Severity::Info},
    {"NOZZLE_RANGE", "A fúvóka a munkanyomás-tartományon kívül dolgozik", Severity::Warning},
};
static_assert(sizeof(ALARMS) / sizeof(ALARMS[0]) == static_cast<std::size_t>(AlarmId::COUNT), "alarm table");

void append_kv(std::string &o, const char *key, double v, int decimals) {
    char buf[64];
    std::snprintf(buf, sizeof(buf), "\"%s\":%.*f,", key, decimals, v);
    o += buf;
}
void append_kv(std::string &o, const char *key, bool v) {
    o += '"';
    o += key;
    o += "\":";
    o += v ? "true," : "false,";
}
void append_kv(std::string &o, const char *key, const char *v) {
    o += '"';
    o += key;
    o += "\":\"";
    o += json_escape(v);
    o += "\",";
}
void append_totals(std::string &o, const char *key, const Totals &t) {
    char buf[200];
    std::snprintf(buf, sizeof(buf),
                  "\"%s\":{\"ha\":%.3f,\"l\":%.1f,\"km\":%.3f,\"h\":%.2f},", key, t.area_m2 / 10000.0,
                  t.volume_l, t.distance_m / 1000.0, t.work_time_s / 3600.0);
    o += buf;
}
} // namespace

const char *speed_source_label(SpeedSource s) {
    switch (s) {
    case SpeedSource::Wheel: return "Kerékszenzor";
    case SpeedSource::IsobusGround: return "ISOBUS föld (radar/GPS)";
    case SpeedSource::IsobusWheel: return "ISOBUS traktor kerék";
    case SpeedSource::IsobusMachine: return "ISOBUS gép által választott";
    case SpeedSource::Nmea: return "NMEA GPS";
    case SpeedSource::Aog: return "AgOpenGPS";
    case SpeedSource::Simulated: return "Szimulált";
    default: return "Nincs";
    }
}

const char *block_reason_label(BlockReason r) {
    switch (r) {
    case BlockReason::None: return "Kijuttatás";
    case BlockReason::MasterOff: return "Főkapcsoló KI";
    case BlockReason::NoSections: return "Nincs bekapcsolt szakasz";
    case BlockReason::SpeedLow: return "Sebesség a küszöb alatt";
    case BlockReason::NoSpeed: return "Nincs sebességjel";
    case BlockReason::WorkUp: return "Munkakapcsoló: nincs munkában";
    }
    return "";
}

const AlarmInfo &alarm_info(AlarmId id) {
    const auto i = static_cast<std::size_t>(id);
    return ALARMS[i < static_cast<std::size_t>(AlarmId::COUNT) ? i : 0];
}

void Alarms::set(AlarmId id, bool on) {
    const std::uint32_t bit = 1u << static_cast<unsigned>(id);
    if (on && !(active_ & bit)) unacked_ |= bit; // felfutó él: új, nyugtázatlan
    if (on) active_ |= bit;
    else {
        active_ &= ~bit;
        unacked_ &= ~bit;
    }
}

AlarmId Alarms::top_unacked_alarm() const {
    const std::uint32_t m = unacked_mask();
    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(AlarmId::COUNT); ++i)
        if ((m >> i) & 1u && ALARMS[i].severity == Severity::Alarm) return static_cast<AlarmId>(i);
    return AlarmId::COUNT;
}

// ------------------------------------------------------------------------- nyomás
float nozzle_q3bar(int i) {
    static const float Q3[] = {0.4f, 0.6f, 0.8f, 1.0f, 1.2f, 1.4f, 1.6f, 2.0f, 2.4f, 3.2f, 4.0f};
    static_assert(sizeof(Q3) / sizeof(Q3[0]) == NOZZLE_ISO_COUNT, "ISO méretek");
    if (i < 0) i = 0;
    if (i < NOZZLE_ISO_COUNT) return Q3[i];
    const int k = i - NOZZLE_ISO_COUNT;   // TeeJet CP4916 lapka
    return CP4916_Q3[k < CP4916_COUNT ? k : CP4916_COUNT - 1];
}

bool nozzle_is_cp(int i) { return i >= NOZZLE_ISO_COUNT; }

float theoretical_pressure(float q, int iso) {
    if (!(q > 0.0f)) return 0.0f;
    const float r = q / nozzle_q3bar(iso);
    return 3.0f * r * r;
}

float theoretical_pressure_q3(float q, float q3, float density) {
    if (!(q > 0.0f) || !(q3 > 0.0f)) return 0.0f;
    // a táblázat vízre szól: sűrűbb folyadéknál ugyanahhoz az átfolyáshoz nagyobb nyomás kell (q ~ √(p/ρ))
    const float r = q / q3 * std::sqrt(density > 0.1f ? density : 1.0f);
    return 3.0f * r * r;
}

float sensor_pressure(const Settings &s, float v) {
    const float span = s.press_v1 - s.press_v0;
    if (std::fabs(span) < 0.05f) return 0.0f;
    return (v - s.press_v0) / span * s.press_range + s.press_offset;
}

// ------------------------------------------------------------------------- sebesség
SpeedResult select_speed(const Settings &s, float wheel_kmh, const IsobusSpeeds &iso) {
    SpeedResult r;
    const std::uint32_t timeout = static_cast<std::uint32_t>(s.speed_timeout_ms);
    auto ok = [timeout](const IsobusSpeedValue &v) { return v.valid && v.age_ms <= timeout; };
    switch (s.speed_src) {
    case 0:
        r.kmh = wheel_kmh;
        r.used = SpeedSource::Wheel;
        r.valid = s.wheel_ppm >= 1.0f;
        return r;
    case 3:
        r.kmh = s.sim_speed;
        r.used = SpeedSource::Simulated;
        r.valid = true;
        return r;
    case 4:
        if (ok(iso.aog)) {
            r.kmh = iso.aog.kmh < 0.0f ? 0.0f : iso.aog.kmh;
            r.used = SpeedSource::Aog;
            r.valid = true;
        }
        return r;
    default: break;
    }
    struct Cand {
        const IsobusSpeedValue *v;
        SpeedSource src;
    };
    Cand order[4];
    int n = 0;
    switch (s.isobus_speed_pref) {
    case 1: order[n++] = {&iso.ground, SpeedSource::IsobusGround}; break;
    case 2: order[n++] = {&iso.wheel, SpeedSource::IsobusWheel}; break;
    case 3: order[n++] = {&iso.machine, SpeedSource::IsobusMachine}; break;
    case 4: order[n++] = {&iso.nmea, SpeedSource::Nmea}; break;
    default:
        order[n++] = {&iso.machine, SpeedSource::IsobusMachine};
        order[n++] = {&iso.ground, SpeedSource::IsobusGround};
        order[n++] = {&iso.nmea, SpeedSource::Nmea};
        order[n++] = {&iso.wheel, SpeedSource::IsobusWheel};
        break;
    }
    for (int i = 0; i < n; ++i) {
        if (ok(*order[i].v)) {
            r.kmh = order[i].v->kmh < 0.0f ? 0.0f : order[i].v->kmh;
            r.used = order[i].src;
            r.valid = true;
            return r;
        }
    }
    if (s.speed_src == 2) {
        r.kmh = wheel_kmh;
        r.used = SpeedSource::Wheel;
        r.valid = s.wheel_ppm >= 1.0f;
        r.fallback = true;
        return r;
    }
    return r; // nincs érvényes jel: 0 km/h, valid=false
}

// ------------------------------------------------------------------------- kalibrálás
bool FlowCalibration::compute(float density, float &liters, float &ppl, const char **error) const {
    const char *dummy = nullptr;
    const char **e = error ? error : &dummy;
    liters = 0.0f;
    ppl = 0.0f;
    if (pulses == 0) {
        *e = "Nincs számolt impulzus";
        return false;
    }
    if (weight_before_kg > 0.0f && weight_after_kg > 0.0f) {
        const float kg = weight_before_kg - weight_after_kg;
        if (kg <= 0.0f) {
            *e = "A második mérlegelés nem kisebb az elsőnél";
            return false;
        }
        liters = kg / (density > 0.1f ? density : 1.0f);
    } else if (liters_entered > 0.0f) {
        liters = liters_entered;
    } else {
        *e = "Add meg a két mérlegelt tömeget vagy a kijuttatott litert";
        return false;
    }
    ppl = static_cast<float>(pulses) / liters;
    if (ppl < 1.0f || ppl > 100000.0f) {
        *e = "Irreális eredmény (1-100000 imp/l)";
        return false;
    }
    *e = "";
    return true;
}

bool WheelCalibration::compute(float &ppm, const char **error) const {
    const char *dummy = nullptr;
    const char **e = error ? error : &dummy;
    ppm = 0.0f;
    if (pulses == 0) {
        *e = "Nincs számolt impulzus";
        return false;
    }
    if (distance_m < 10.0f) {
        *e = "A mérési távolság legalább 10 m legyen";
        return false;
    }
    ppm = static_cast<float>(pulses) * 100.0f / distance_m;
    if (ppm < 1.0f || ppm > 100000.0f) {
        *e = "Irreális eredmény";
        return false;
    }
    *e = "";
    return true;
}

// ------------------------------------------------------------------------- szimulátor
void PlantSimulator::reset() {
    flow_lpm_ = 0.0f;
    valve_pos_ = 0.5f;
    flow_acc_ = wheel_acc_ = 0.0;
    flow_since_us_ = wheel_since_us_ = 1e12;
}

PulseSample PlantSimulator::make_pulses(float hz, float dt, double &acc, double &since_us) {
    PulseSample p;
    since_us += static_cast<double>(dt) * 1e6;
    if (hz > 0.0f) {
        acc += static_cast<double>(hz) * dt;
        const double whole = std::floor(acc);
        if (whole >= 1.0) {
            p.count = static_cast<std::uint32_t>(whole);
            acc -= whole;
            since_us = acc / hz * 1e6;
        }
        p.last_period_us = static_cast<std::uint32_t>(1e6 / hz > 4e9 ? 4e9 : 1e6 / hz);
    }
    p.us_since_last = since_us > 4e9 ? 0xFFFFFFFFu : static_cast<std::uint32_t>(since_us);
    return p;
}

PulseSample PlantSimulator::step_flow(const Settings &s, float dt, bool main_open, float open_fraction,
                                      const RegulatorOutput &reg) {
    float q = 0.0f;
    if (static_cast<RegulatorType>(s.reg_type) == RegulatorType::ProportionalPump) {
        q = s.sim_max_lpm * clampf((reg.pwm_pct - 10.0f) / 90.0f, 0.0f, 1.0f);
    } else {
        // a "valódi" szelep kicsit lassabb, mint a firmware becslése (élethű eltérés)
        if (reg.active) {
            const float travel = s.motor_travel_s > 0.1f ? s.motor_travel_s : 0.1f;
            valve_pos_ += (reg.dir_more ? 1.0f : -1.0f) * (reg.pwm_pct / 100.0f) * dt / travel * 0.92f;
            valve_pos_ = clampf(valve_pos_, 0.0f, 1.0f);
        }
        q = s.sim_max_lpm * valve_pos_;
    }
    if (!main_open) q = 0.0f;
    // dinamikus szakaszolásnál a lezárt szakaszok miatt kevesebb fogy (nem arányosan)
    q *= 0.35f + 0.65f * clampf(open_fraction, 0.0f, 1.0f);
    flow_lpm_ += (q - flow_lpm_) * dt / (0.6f + dt);
    if (flow_lpm_ < 0.001f) flow_lpm_ = 0.0f;
    const float hz = flow_lpm_ / 60.0f * s.flow_ppl;
    return make_pulses(hz, dt, flow_acc_, flow_since_us_);
}

PulseSample PlantSimulator::step_wheel(const Settings &s, float dt, float speed_kmh) {
    const float hz = speed_kmh / 3.6f * s.wheel_ppm / 100.0f;
    return make_pulses(hz, dt, wheel_acc_, wheel_since_us_);
}

// ------------------------------------------------------------------------- vezérlő
Sprayer::Sprayer() : settings_(default_settings()) {
    persistent_.tank_l = 0.0;
}

void Sprayer::load(const Settings &settings, const Persistent &persistent) {
    settings_ = settings;
    normalize(settings_);
    if (persistent.magic == Persistent::MAGIC && persistent.version == Persistent::VERSION) persistent_ = persistent;
    else persistent_ = Persistent{};
    if (persistent_.tank_l < 0.0) persistent_.tank_l = 0.0;
    if (persistent_.tank_l > settings_.tank_size) persistent_.tank_l = settings_.tank_size;
    regulator_.reset();
    regulator_.restore(persistent_.learned_duty, persistent_.learned_lpm, persistent_.motor_pos);
    sim_.reset();
    flow_rate_.reset();
    wheel_rate_.reset();
    master_ = false; // indításkor mindig KI: hiba ne okozzon automatikus kijuttatást
}

bool Sprayer::set_param(std::uint16_t id, float value) {
    const bool changed = apply_param(settings_, id, value);
    if (changed) {
        settings_dirty = true;
        if (persistent_.tank_l > settings_.tank_size) {
            persistent_.tank_l = settings_.tank_size;
            persistent_dirty = true;
        }
        if (id == P_reg_type || id == P_reg_is_main) regulator_.reset();
    }
    return changed;
}

bool Sprayer::set_param_str(std::uint16_t id, const char *value) {
    if (!param_set_str(settings_, id, value)) return false;
    settings_dirty = true;
    return true;
}

void Sprayer::replace_settings(const Settings &s) {
    const int old_type = settings_.reg_type;
    settings_ = s;
    normalize(settings_);
    if (old_type != settings_.reg_type) regulator_.reset();
    settings_dirty = true;
}

float Sprayer::rate_offset_pct() const { return static_cast<float>(rate_offset_steps_) * settings_.rate_step_pct; }

void Sprayer::set_master(bool on) {
    if (master_ && !on) persistent_dirty = true;
    master_ = on;
    tc_values_changed = true;
}

void Sprayer::set_auto(bool on) { auto_mode_ = on; }

void Sprayer::rate_step(int dir) {
    const int next = rate_offset_steps_ + (dir > 0 ? 1 : -1);
    if (std::fabs(static_cast<float>(next) * settings_.rate_step_pct) <= 90.0f) rate_offset_steps_ = next;
}

void Sprayer::select_preset(int index) {
    if (index >= 0 && index < 3) set_param(P_rate_preset, static_cast<float>(index));
}

void Sprayer::cycle_preset() { select_preset((settings_.rate_preset + 1) % 3); }

void Sprayer::toggle_section(int i) {
    if (i < 0 || i >= section_count(settings_)) return;
    section_manual_ ^= static_cast<std::uint16_t>(1u << i);
}

void Sprayer::set_section(int i, bool on) {
    if (i < 0 || i >= MAX_SECTIONS) return;
    if (on) section_manual_ |= static_cast<std::uint16_t>(1u << i);
    else section_manual_ &= static_cast<std::uint16_t>(~(1u << i));
}

void Sprayer::set_all_sections(bool on) { section_manual_ = on ? 0xFFFF : 0; }

void Sprayer::sections_from_left(bool close) {
    const int n = section_count(settings_);
    std::uint16_t m = section_manual_;
    int first_on = -1;
    for (int i = 0; i < n; ++i)
        if ((m >> i) & 1u) {
            first_on = i;
            break;
        }
    if (close) {
        if (first_on >= 0) m &= static_cast<std::uint16_t>(~(1u << first_on));   // a bal szélső nyitott zár
    } else {
        // nyitás kifelé: a legbelső zárt szakasz a bal szélső nyitott előtt (ha mind zárt: a jobb szélső)
        const int k = first_on < 0 ? n - 1 : first_on - 1;
        if (k >= 0) m |= static_cast<std::uint16_t>(1u << k);
    }
    section_manual_ = static_cast<std::uint16_t>((section_manual_ & ~((1u << n) - 1u)) | (m & ((1u << n) - 1u)));
}

void Sprayer::sections_from_right(bool close) {
    const int n = section_count(settings_);
    std::uint16_t m = section_manual_;
    int last_on = -1;
    for (int i = n - 1; i >= 0; --i)
        if ((m >> i) & 1u) {
            last_on = i;
            break;
        }
    if (close) {
        if (last_on >= 0) m &= static_cast<std::uint16_t>(~(1u << last_on));
    } else {
        const int k = last_on < 0 ? 0 : last_on + 1;
        if (k < n) m |= static_cast<std::uint16_t>(1u << k);
    }
    section_manual_ = static_cast<std::uint16_t>((section_manual_ & ~((1u << n) - 1u)) | (m & ((1u << n) - 1u)));
}

void Sprayer::toggle_edge(int side) {
    if (side < 0 || side > 1) return;
    edge_manual_ ^= static_cast<std::uint8_t>(1u << side);
}

void Sprayer::nozzle_toggle(int row) {
    if (row < 0 || row >= holder_rows(settings_)) return;
    if (!settings_.noz_mode) {
        noz_manual_ = noz_sel_.current() ? noz_sel_.current() : 0x1;   // a kézi mód az automatából indul
        set_param(P_noz_mode, 1.0f);
    }
    const std::uint8_t m = static_cast<std::uint8_t>(noz_manual_ ^ (1u << row));
    if (m) noz_manual_ = m;   // legalább egy fúvóka maradjon
}

void Sprayer::nozzle_auto() { set_param(P_noz_mode, 0.0f); }

void Sprayer::droplet_step(int delta) {
    const int v = std::max(1, std::min(6, static_cast<int>(settings_.droplet) + (delta > 0 ? 1 : -1)));
    set_param(P_droplet, static_cast<float>(v));
}

void Sprayer::toggle_light() {
    if (settings_.light_out > 0) light_ = !light_;
}

void Sprayer::grease_cycle() {
    if (settings_.grease_out > 0) grease_mode_ = static_cast<std::uint8_t>((grease_mode_ + 1) % 3);
}

bool Sprayer::pressure_zero() {
    if (!press_raw_valid_ || settings_.press_src != 1) return false;
    return set_param(P_press_offset, -(press_raw_bar_ - settings_.press_offset));
}

void Sprayer::tc_set_section_setpoint(int i, bool on) {
    if (i < 0 || i >= MAX_SECTIONS) return;
    if (on) section_tc_ |= static_cast<std::uint16_t>(1u << i);
    else section_tc_ &= static_cast<std::uint16_t>(~(1u << i));
}

void Sprayer::tank_set(float liters) {
    persistent_.tank_l = clampf(liters, 0.0f, settings_.tank_size);
    persistent_dirty = true;
    tc_values_changed = true;
}

void Sprayer::reset_day() {
    persistent_.day = Totals{};
    persistent_dirty = true;
}

void Sprayer::flow_cal_start() {
    flow_cal_.state = CalState::Running;
    flow_cal_.pulses = 0;
}
void Sprayer::flow_cal_stop() {
    if (flow_cal_.state == CalState::Running) flow_cal_.state = CalState::Stopped;
}
void Sprayer::flow_cal_cancel() { flow_cal_ = FlowCalibration{}; }
void Sprayer::flow_cal_set_weights(float before_kg, float after_kg) {
    flow_cal_.weight_before_kg = before_kg < 0.0f ? 0.0f : before_kg;
    flow_cal_.weight_after_kg = after_kg < 0.0f ? 0.0f : after_kg;
}
void Sprayer::flow_cal_set_liters(float liters) { flow_cal_.liters_entered = liters < 0.0f ? 0.0f : liters; }
bool Sprayer::flow_cal_save() {
    if (flow_cal_.state != CalState::Stopped) return false;
    float liters = 0.0f, ppl = 0.0f;
    if (!flow_cal_.compute(settings_.calib_density, liters, ppl, nullptr)) return false;
    set_param(P_flow_ppl, ppl);
    flow_cal_ = FlowCalibration{};
    return true;
}

void Sprayer::wheel_cal_start() {
    const float d = wheel_cal_.distance_m;
    wheel_cal_ = WheelCalibration{};
    wheel_cal_.distance_m = d;
    wheel_cal_.state = CalState::Running;
}
void Sprayer::wheel_cal_stop() {
    if (wheel_cal_.state == CalState::Running) wheel_cal_.state = CalState::Stopped;
}
void Sprayer::wheel_cal_cancel() {
    const float d = wheel_cal_.distance_m;
    wheel_cal_ = WheelCalibration{};
    wheel_cal_.distance_m = d;
}
void Sprayer::wheel_cal_set_pulses(std::uint32_t pulses) {
    if (wheel_cal_.state == CalState::Stopped) wheel_cal_.pulses = pulses;
}
void Sprayer::wheel_cal_set_distance(float m) { wheel_cal_.distance_m = clampf(m, 10.0f, 1000.0f); }
bool Sprayer::wheel_cal_save() {
    if (wheel_cal_.state != CalState::Stopped) return false;
    float ppm = 0.0f;
    if (!wheel_cal_.compute(ppm, nullptr)) return false;
    set_param(P_wheel_ppm, ppm);
    wheel_cal_cancel();
    return true;
}

void Sprayer::update_persistent_from_regulator() {
    persistent_.learned_duty = regulator_.learned_duty();
    persistent_.learned_lpm = regulator_.learned_lpm();
    persistent_.motor_pos = regulator_.motor_position();
}

void Sprayer::tick(const TickInputs &in) {
    const float dt = clampf(in.dt_s, 0.001f, 0.5f);
    const Settings &S = settings_;
    uptime_s_ += dt;
    const int n = section_count(S);
    const std::uint16_t all = static_cast<std::uint16_t>((1u << n) - 1u);
    const bool bypass = S.section_mode == 0;
    const bool cal_running = flow_cal_.state == CalState::Running;

    // --- sebesség
    PulseSample wheel = in.wheel;
    if (S.sim_wheel) wheel = sim_.step_wheel(S, dt, S.sim_speed);
    if (wheel_cal_.state == CalState::Running) wheel_cal_.pulses += wheel.count;
    const float wheel_hz = wheel_rate_.update(dt, wheel, 4.0f);
    const float wheel_kmh = S.wheel_ppm >= 1.0f ? wheel_hz / S.wheel_ppm * 100.0f * 3.6f : 0.0f;
    const SpeedResult sp = select_speed(S, wheel_kmh, in.isobus);

    // --- szakaszok (automatika: ISOBUS TC-SEC vagy AgOpenGPS; a kézi előválasztás mindig korlátoz)
    const bool tc_auto = S.sec_src == 0 && S.tc_enable && S.tc_sec && tc_section_auto_ && in.tc_connected && !cal_running;
    const bool aog_auto = S.sec_src == 1 && S.aog_enable && S.tc_sec && in.aog.connected && in.aog.sections_valid &&
                          !cal_running;
    const std::uint16_t selected = section_manual_ & all;
    const std::uint16_t on = tc_auto    ? static_cast<std::uint16_t>(selected & section_tc_)
                             : aog_auto ? static_cast<std::uint16_t>(selected & in.aog.sections)
                                        : selected;
    float active_w = 0.0f;
    for (int i = 0; i < n; ++i)
        if ((on >> i) & 1u) active_w += S.sec_w[i];
    const float total_w = S.width_m;

    // --- főelzáró (kalibrálás közben álló helyzetben is lehet kijuttatni)
    // --- munkakapcsoló (mint a vetőgépen): NO = munkában zár, NC = munkában bont; TC / AgOpenGPS automatában csak
    // akkor feltétel, ha így állították be
    const bool work_used = S.work_sw > 0 && in.work_input;
    const bool work_raw = !work_used || (S.work_sw == 1 ? in.work_level : !in.work_level);
    if (!work_used || work_raw == work_down_) {   // 300 ms pergésszűrés (mint a vetőgépen)
        if (!work_used) work_down_ = true;
        work_timer_ = 0.0f;
    } else if ((work_timer_ += dt) >= 0.3f) {
        work_down_ = work_raw;
        work_timer_ = 0.0f;
    }
    const bool work_down = work_down_;
    const bool work_ok = ((tc_auto || aog_auto) && !S.work_sw_tc) ? true : work_down;
    BlockReason block = BlockReason::None;
    if (!master_) block = BlockReason::MasterOff;
    else if (!work_ok) block = BlockReason::WorkUp;
    else if (on == 0) block = BlockReason::NoSections;
    else if (!cal_running && S.spray_min_speed > 0.0f) {
        if (!sp.valid) block = BlockReason::NoSpeed;
        else if (sp.kmh < S.spray_min_speed) block = BlockReason::SpeedLow;
    }
    const bool main_open = block == BlockReason::None;

    // --- előírt érték
    const bool use_tc_rate = S.tc_enable && S.tc_geo && tc_rate_valid_ && in.tc_connected;
    const float base_rate = use_tc_rate ? tc_rate_ : preset_rate(S);
    const float target_rate = base_rate * (1.0f + rate_offset_pct() / 100.0f);
    const float reg_w = bypass ? total_w : active_w;
    const float target_lpm = main_open ? target_rate * sp.kmh * reg_w / 600.0f : 0.0f;
    const bool hold = main_open && !cal_running && S.reg_min_speed > 0.0f && sp.kmh < S.reg_min_speed;

    // --- átfolyásmérés (szimulációnál az előző ciklus szabályzó-kimenetéből)
    const float open_fraction = bypass ? 1.0f : (total_w > 0.0f ? active_w / total_w : 0.0f);
    const PulseSample flow = S.sim_flow ? sim_.step_flow(S, dt, main_open, open_fraction, last_reg_) : in.flow;
    if (cal_running) flow_cal_.pulses += flow.count;
    const float flow_hz = flow_rate_.update(dt, flow, 3.0f);
    const float flow_lpm = S.flow_ppl >= 1.0f ? flow_hz * 60.0f / S.flow_ppl : 0.0f;
    const double dv = S.flow_ppl >= 1.0f ? static_cast<double>(flow.count) / S.flow_ppl : 0.0;

    // --- szabályzó
    if (manual_hold_timer_ > 0.0f) {
        manual_hold_timer_ -= dt;
        if (manual_hold_timer_ <= 0.0f) manual_hold_dir_ = 0;
    }
    RegulatorInputs ri;
    ri.dt_s = dt;
    ri.main_open = main_open;
    ri.hold = hold;
    ri.auto_mode = auto_mode_;
    ri.target_lpm = target_lpm;
    ri.actual_lpm = flow_lpm;
    ri.manual_hold_dir = manual_hold_dir_;
    ri.manual_steps = manual_steps_;
    manual_steps_ = 0;
    const RegulatorOutput reg = regulator_.step(S, ri);
    last_reg_ = reg;

    // --- elszámolás
    const double dist = static_cast<double>(sp.kmh) / 3.6 * dt;
    persistent_.day.distance_m += dist;
    persistent_.total.distance_m += dist;
    float applied_fraction = 0.0f;
    if (main_open) {
        applied_fraction = bypass ? (total_w > 0.0f ? clampf(active_w / total_w, 0.0f, 1.0f) : 0.0f) : 1.0f;
        const double dva = dv * applied_fraction; // bypass: a lekapcsolt szakaszok része visszamegy a tartályba
        persistent_.day.volume_l += dva;
        persistent_.total.volume_l += dva;
        persistent_.tank_l -= dva;
        if (persistent_.tank_l < 0.0) persistent_.tank_l = 0.0;
        persistent_.day.area_m2 += dist * active_w;
        persistent_.total.area_m2 += dist * active_w;
        persistent_.day.work_time_s += dt;
        persistent_.total.work_time_s += dt;
    }
    const float applied_lpm = flow_lpm * applied_fraction;
    const float actual_rate = (sp.kmh > 0.1f && reg_w > 0.0f) ? flow_lpm * 600.0f / (sp.kmh * reg_w) : 0.0f;

    // --- nyomás: elméleti a fúvókaméretből, vagy mért (szenzor)
    const float spacing = S.nozzle_spacing > 0.05f ? S.nozzle_spacing : 0.5f;
    const float nozzles_on = active_w / spacing;
    const float nozzle_lpm = (main_open && nozzles_on >= 0.5f) ? applied_lpm / nozzles_on : 0.0f;
    const float target_nozzle = (main_open && nozzles_on >= 0.5f)
                                    ? target_lpm * (bypass && total_w > 0.0f ? active_w / total_w : 1.0f) / nozzles_on
                                    : 0.0f;
    // --- több fúvókás tartó: kombináció választás (automata: a cél-átfolyásból), átfedés váltáskor
    const int rows = holder_rows(S);
    std::uint8_t noz = 0x1;
    if (rows > 1) {
        const std::uint8_t row_mask = static_cast<std::uint8_t>((1u << rows) - 1u);
        if (S.noz_mode == 0) {
            // nem permetezve is azt mutatja, amit a gép a mostani sebességnél és l/ha-nál választana
            const float preview_q = sp.valid && sp.kmh > 0.5f ? target_rate * sp.kmh * spacing / 600.0f : 0.0f;
            if (main_open && !hold && target_nozzle > 0.0f) noz = noz_sel_.select(S, target_nozzle);
            else if (!main_open && preview_q > 0.0f) noz = noz_sel_.select(S, preview_q);
            else noz = noz_sel_.current() ? noz_sel_.current() : noz_sel_.select(S, target_nozzle);
        } else {
            noz = static_cast<std::uint8_t>(noz_manual_ & row_mask);
            if (!noz) noz = 0x1;
            noz_sel_.force(noz);
        }
        if (noz != status_.noz_mask && status_.noz_mask) {
            noz_prev_ = status_.noz_mask;   // előbb az új BE, a régi csak az átfedési idő után KI
            noz_overlap_left_ = static_cast<float>(S.noz_overlap_ms) / 1000.0f;
        }
        if (noz_overlap_left_ > 0.0f) noz_overlap_left_ -= dt;
    } else {
        noz_overlap_left_ = 0.0f;
    }
    const std::uint8_t rows_out = rows > 1 ? static_cast<std::uint8_t>(noz | (noz_overlap_left_ > 0.0f ? noz_prev_ : 0))
                                           : 0;
    const float noz_q3 = rows > 1 ? mask_q3(S, noz) : nozzle_q3bar(S.nozzle_iso);
    const float p_theory = theoretical_pressure_q3(nozzle_lpm, noz_q3, S.liquid_density);
    const float p_target = theoretical_pressure_q3(target_nozzle, noz_q3, S.liquid_density);
    float rng_min = S.p_work_min, rng_max = S.p_work_max;
    combo_pressure_range(S, rows > 1 ? noz : 0x1, rng_min, rng_max);
    noz_range_timer_ = (rows > 1 && main_open && !hold && target_nozzle > 0.0f &&
                        (p_target < rng_min * 0.97f || p_target > rng_max * 1.03f))
                           ? noz_range_timer_ + dt
                           : 0.0f;
    float pressure = p_theory;
    bool p_measured = false, p_valid = main_open;
    bool sensor_fault = false;
    press_raw_valid_ = false;
    if (S.press_src == 1) {
        p_valid = false;
        if (in.pressure_valid) {
            const float lo = std::fmin(S.press_v0, S.press_v1) - 0.25f;
            const float hi = std::fmax(S.press_v0, S.press_v1) + 0.25f;
            sensor_fault = in.pressure_v < lo || in.pressure_v > hi;
            press_raw_bar_ = sensor_pressure(S, in.pressure_v);
            press_raw_valid_ = !sensor_fault;
            if (!sensor_fault) {
                pressure = press_raw_bar_ < 0.0f ? 0.0f : press_raw_bar_;
                p_measured = true;
                p_valid = true;
            }
        } else {
            sensor_fault = true;
        }
    }
    press_fault_timer_ = sensor_fault ? press_fault_timer_ + dt : 0.0f;
    const bool spraying = main_open && !hold;
    press_low_timer_ = (spraying && p_valid && S.press_min > 0.0f && pressure < S.press_min) ? press_low_timer_ + dt : 0.0f;
    press_high_timer_ = (p_valid && S.press_max > 0.0f && pressure > S.press_max && (p_measured || main_open))
                            ? press_high_timer_ + dt
                            : 0.0f;

    // --- szélszóró fúvókák
    std::uint8_t edge = 0, edge_armed = 0, edge_keep = 0;   // edge_keep: cirkuláció nélküli kimeneti állapot
    const int edge_mode[2] = {S.edge_l_mode, S.edge_r_mode};
    const int edge_sec[2] = {S.edge_l_sec, S.edge_r_sec};
    for (int side = 0; side < 2; ++side) {
        bool e = false;
        if (edge_mode[side] == 1) e = main_open && ((edge_manual_ >> side) & 1u);
        else if (edge_mode[side] == 2) {
            const int sec = edge_sec[side] - 1;
            e = main_open && sec >= 0 && sec < n && ((on >> sec) & 1u);
        }
        if (e) edge |= static_cast<std::uint8_t>(1u << side);
        const bool armed = (edge_mode[side] == 1 && ((edge_manual_ >> side) & 1u)) ||
                           (edge_mode[side] == 2 && edge_sec[side] >= 1 && edge_sec[side] <= n &&
                            ((section_manual_ >> (edge_sec[side] - 1)) & 1u));
        if (armed) edge_armed |= static_cast<std::uint8_t>(1u << side);
        const bool k = (edge_mode[side] == 1 && ((edge_manual_ >> side) & 1u)) ||
                       (edge_mode[side] == 2 && edge_sec[side] >= 1 && edge_sec[side] <= n &&
                        ((on >> (edge_sec[side] - 1)) & 1u));
        if (k) edge_keep |= static_cast<std::uint8_t>(1u << side);
    }
    if (S.light_out <= 0) light_ = false;
    if (S.grease_out <= 0) grease_mode_ = 0;

    // --- riasztások
    if (main_open && target_lpm > 0.2f && flow_lpm < 0.05f * target_lpm) no_flow_timer_ += dt;
    else no_flow_timer_ = 0.0f;
    alarms_.set(AlarmId::NoFlow, no_flow_timer_ >= S.no_flow_timeout_s);
    if (main_open && auto_mode_ && !hold && (reg.saturated_high || reg.saturated_low)) saturation_timer_ += dt;
    else saturation_timer_ = 0.0f;
    alarms_.set(AlarmId::RateNotHeld, saturation_timer_ >= 5.0f);
    alarms_.set(AlarmId::NoSpeed, master_ && !sp.valid);
    alarms_.set(AlarmId::SpeedFallback, sp.fallback && master_);
    alarms_.set(AlarmId::TankLow, persistent_.tank_l > 0.5 && persistent_.tank_l < S.tank_warn);
    alarms_.set(AlarmId::TankEmpty, master_ && persistent_.tank_l <= 0.5);
    alarms_.set(AlarmId::FlowNotCalibrated, !S.sim_flow && S.flow_ppl == PARAMS[P_flow_ppl].def);
    const bool wheel_used = S.speed_src == 0 || sp.used == SpeedSource::Wheel;
    alarms_.set(AlarmId::WheelNotCalibrated, wheel_used && S.wheel_ppm == PARAMS[P_wheel_ppm].def);
    alarms_.set(AlarmId::SectionWidthSum, !section_widths_ok(S));
    alarms_.set(AlarmId::SimulationActive, S.sim_flow || S.sim_wheel || S.speed_src == 3);
    alarms_.set(AlarmId::TcLost, S.sec_src == 0 && S.tc_enable && S.tc_sec && tc_section_auto_ && !in.tc_connected);
    alarms_.set(AlarmId::PressureLow, press_low_timer_ >= 3.0f);
    alarms_.set(AlarmId::PressureHigh, press_high_timer_ >= 2.0f);
    alarms_.set(AlarmId::PressureSensor, S.press_src == 1 && press_fault_timer_ >= 2.0f);
    alarms_.set(AlarmId::AogLost, S.sec_src == 1 && S.aog_enable && S.tc_sec && master_ && !in.aog.connected);
    alarms_.set(AlarmId::OutputsDisabled, in.hw.has_outputs && !S.out_enable);
    alarms_.set(AlarmId::NozzleRange, noz_range_timer_ >= 3.0f);

    // --- tartós mentés jelzése (30 s-onként munka közben)
    persist_timer_ += dt;
    if (persist_timer_ >= 30.0f && (main_open || dist > 0.0)) {
        persist_timer_ = 0.0f;
        persistent_dirty = true;
    }
    update_persistent_from_regulator();
    if (status_.section_on != on || status_.main_open != main_open ||
        std::fabs(persistent_.tank_l - last_tank_reported_) >= 1.0) {
        tc_values_changed = true;
        last_tank_reported_ = persistent_.tank_l;
    }

    // --- kimenetek
    outputs_.main_valve = main_open;
    // cirkuláció nélkül a szakaszok (fúvókasorok, szélszórók) nem zárnak a főelzáróval / főkapcsolóval
    const bool keep_open = S.circulation == 1;
    outputs_.section_mask = (main_open || keep_open) ? on : 0;
    outputs_.reg_pwm_pct = reg.pwm_pct;
    outputs_.reg_dir_level = reg.dir_level;
    outputs_.reg_dir_more = reg.dir_more;
    outputs_.reg_active = reg.active;
    outputs_.edge = main_open ? edge : (keep_open ? edge_keep : 0);
    outputs_.rows = (main_open || keep_open) ? rows_out : 0;
    outputs_.light = light_;
    // automata zsírzó: a szakaszokra épül (nem a főelzáróra) – jár, ha legalább egy szakasz nyitva van
    const bool grease_auto = outputs_.section_mask != 0;
    outputs_.grease = S.grease_out > 0 && (grease_mode_ == 1 || (grease_mode_ == 0 && grease_auto));

    // --- állapot
    Status &st = status_;
    st.speed_kmh = sp.kmh;
    st.speed_src = sp.used;
    st.speed_valid = sp.valid;
    st.speed_fallback = sp.fallback;
    st.wheel_hz = wheel_hz;
    st.flow_hz = flow_hz;
    st.flow_lpm = flow_lpm;
    st.applied_lpm = applied_lpm;
    st.returned_lpm = main_open ? flow_lpm - applied_lpm : 0.0f;
    st.target_lpm = target_lpm;
    st.base_rate = base_rate;
    st.target_rate = target_rate;
    st.actual_rate = actual_rate;
    st.rate_offset_pct = rate_offset_pct();
    st.rate_source = use_tc_rate ? RateSource::TaskController : RateSource::Preset;
    st.master = master_;
    st.auto_mode = auto_mode_;
    st.main_open = main_open;
    st.reg_hold = hold;
    st.block = block;
    st.section_count = n;
    st.section_manual = selected;
    st.section_tc = static_cast<std::uint16_t>(section_tc_ & all);
    st.section_on = on;
    st.tc_section_auto = tc_auto;
    st.aog_section_auto = aog_auto;
    st.sec_auto = tc_auto || aog_auto;
    st.aog_connected = in.aog.connected;
    st.aog_sections = in.aog.sections;
    st.aog_kmh = (in.isobus.aog.valid && in.isobus.aog.age_ms <= static_cast<std::uint32_t>(S.speed_timeout_ms))
                     ? in.isobus.aog.kmh
                     : -1.0f;
    st.pressure_bar = pressure;
    st.pressure_measured = p_measured;
    st.pressure_valid = p_valid;
    st.pressure_theory_bar = p_theory;
    st.pressure_target_bar = p_target;
    st.nozzle_lpm = nozzle_lpm;
    st.pressure_v = in.pressure_valid ? in.pressure_v : 0.0f;
    st.edge_on = edge;
    st.edge_armed = edge_armed;
    st.light_on = light_;
    st.grease_used = S.grease_out > 0;
    st.grease_on = outputs_.grease;
    st.grease_mode = grease_mode_;
    st.work_used = work_used;
    st.work_down = work_down;
    st.work_level = in.work_level;
    st.noz_mask = rows > 1 ? noz : 0x1;
    st.noz_rows_out = outputs_.rows;
    st.noz_auto = S.noz_mode == 0;
    st.noz_q3 = noz_q3;
    st.edge_manual = edge_manual_;
    st.hw = in.hw;
    st.active_width_m = active_w;
    st.reg_width_m = reg_w;
    st.tank_l = static_cast<float>(persistent_.tank_l);
    st.tank_pct = S.tank_size > 0.0f ? st.tank_l / S.tank_size * 100.0f : 0.0f;
    st.remaining_ha = target_rate > 0.1f ? st.tank_l / target_rate : 0.0f;
    st.remaining_km = active_w > 0.0f ? st.remaining_ha * 10000.0f / active_w / 1000.0f : 0.0f;
    st.reg = reg;
    st.sim_true_flow_lpm = S.sim_flow ? sim_.true_flow_lpm() : 0.0f;
    st.flow_cal = flow_cal_;
    st.wheel_cal = wheel_cal_;
    st.flow_cal_ok = flow_cal_.compute(S.calib_density, st.flow_cal_liters, st.flow_cal_ppl, &st.flow_cal_error);
    st.wheel_cal_ok = wheel_cal_.compute(st.wheel_cal_ppm, &st.wheel_cal_error);
    st.tc_connected = in.tc_connected;
    st.alarms_active = alarms_.active_mask();
    st.alarms_unacked = alarms_.unacked_mask();
    st.top_alarm = alarms_.top_unacked_alarm();
    st.uptime_s = static_cast<std::uint32_t>(uptime_s_);
}

std::string Sprayer::status_json() const {
    const Status &st = status_;
    std::string o;
    o.reserve(2048);
    o += '{';
    append_kv(o, "speed", st.speed_kmh, 2);
    append_kv(o, "speed_src", speed_source_label(st.speed_src));
    append_kv(o, "speed_valid", st.speed_valid);
    append_kv(o, "speed_fallback", st.speed_fallback);
    append_kv(o, "wheel_hz", st.wheel_hz, 2);
    append_kv(o, "flow_hz", st.flow_hz, 1);
    append_kv(o, "flow_lpm", st.flow_lpm, 2);
    append_kv(o, "applied_lpm", st.applied_lpm, 2);
    append_kv(o, "returned_lpm", st.returned_lpm, 2);
    append_kv(o, "target_lpm", st.target_lpm, 2);
    append_kv(o, "base_rate", st.base_rate, 1);
    append_kv(o, "target_rate", st.target_rate, 1);
    append_kv(o, "actual_rate", st.actual_rate, 1);
    append_kv(o, "rate_offset", st.rate_offset_pct, 0);
    append_kv(o, "rate_src", st.rate_source == RateSource::TaskController ? "TC" : "KÉZI");
    append_kv(o, "preset", static_cast<double>(settings_.rate_preset), 0);
    append_kv(o, "master", st.master);
    append_kv(o, "auto", st.auto_mode);
    append_kv(o, "main_open", st.main_open);
    append_kv(o, "reg_hold", st.reg_hold);
    append_kv(o, "block", block_reason_label(st.block));
    append_kv(o, "sections", static_cast<double>(st.section_count), 0);
    append_kv(o, "sec_manual", static_cast<double>(st.section_manual), 0);
    append_kv(o, "sec_tc", static_cast<double>(st.section_tc), 0);
    append_kv(o, "sec_on", static_cast<double>(st.section_on), 0);
    append_kv(o, "sec_auto", st.tc_section_auto);
    append_kv(o, "active_w", st.active_width_m, 2);
    append_kv(o, "reg_w", st.reg_width_m, 2);
    append_kv(o, "tank_l", st.tank_l, 1);
    append_kv(o, "tank_pct", st.tank_pct, 1);
    append_kv(o, "remain_ha", st.remaining_ha, 2);
    append_kv(o, "remain_km", st.remaining_km, 2);
    append_kv(o, "pwm", st.reg.pwm_pct, 1);
    append_kv(o, "dir_more", st.reg.dir_more);
    append_kv(o, "dir_level", st.reg.dir_level);
    append_kv(o, "reg_active", st.reg.active);
    append_kv(o, "reg_pos", st.reg.position_est * 100.0f, 1);
    append_kv(o, "reg_err", st.reg.error_pct, 1);
    append_kv(o, "reg_state", st.reg.state);
    append_kv(o, "sim_flow", st.sim_true_flow_lpm, 2);
    append_kv(o, "main_valve", outputs_.main_valve);
    append_kv(o, "out_sections", static_cast<double>(outputs_.section_mask), 0);
    append_kv(o, "tc", st.tc_connected);
    append_kv(o, "aog_sec_auto", st.aog_section_auto);
    append_kv(o, "sec_any_auto", st.sec_auto);
    append_kv(o, "aog", st.aog_connected);
    append_kv(o, "aog_sections", static_cast<double>(st.aog_sections), 0);
    append_kv(o, "aog_kmh", st.aog_kmh, 1);
    append_kv(o, "pressure", st.pressure_bar, 2);
    append_kv(o, "p_measured", st.pressure_measured);
    append_kv(o, "p_valid", st.pressure_valid);
    append_kv(o, "p_theory", st.pressure_theory_bar, 2);
    append_kv(o, "p_target", st.pressure_target_bar, 2);
    append_kv(o, "nozzle_lpm", st.nozzle_lpm, 3);
    append_kv(o, "p_volts", st.pressure_v, 3);
    append_kv(o, "edge", static_cast<double>(st.edge_on), 0);
    append_kv(o, "edge_armed", static_cast<double>(st.edge_armed), 0);
    append_kv(o, "light", st.light_on);
    append_kv(o, "grease_used", st.grease_used);
    append_kv(o, "grease", st.grease_on);
    append_kv(o, "grease_mode", static_cast<double>(st.grease_mode), 0);
    append_kv(o, "work_used", st.work_used);
    append_kv(o, "work_down", st.work_down);
    {   // a kimenetek funkciója (diagnosztika: „Főelzáró”, „2B” …)
        const int outs = st.hw.has_outputs ? st.hw.output_count : board_output_count(settings_, 8);
        const ValveMap m = map_valves(settings_, outputs_, outs);
        o += "\"out_labels\":[";
        for (int k = 0; k < outs; ++k) {
            if (k) o += ',';
            o += '"';
            o += output_label(settings_, m, k);
            o += '"';
        }
        o += "],";
    }
    append_kv(o, "noz", static_cast<double>(st.noz_mask), 0);
    append_kv(o, "noz_name", combo_name(st.noz_mask));
    append_kv(o, "noz_out", static_cast<double>(st.noz_rows_out), 0);
    append_kv(o, "noz_auto", st.noz_auto);
    append_kv(o, "noz_q3", st.noz_q3, 2);
    append_kv(o, "edge_manual", static_cast<double>(st.edge_manual), 0);
    o += "\"hw\":{";
    append_kv(o, "has", st.hw.has_outputs);
    append_kv(o, "en", st.hw.outputs_enabled);
    append_kv(o, "io_ok", st.hw.io_ok);
    append_kv(o, "outs", static_cast<double>(st.hw.output_count), 0);
    append_kv(o, "ext_ok", st.hw.ext_ok);
    append_kv(o, "valves", static_cast<double>(st.hw.valve_on), 0);
    append_kv(o, "used", static_cast<double>(st.hw.valve_used), 0);
    append_kv(o, "in1", st.hw.in1_pct, 1);
    append_kv(o, "in2", st.hw.in2_pct, 1);
    append_kv(o, "drv", st.hw.driver_enable);
    char ain[96];
    std::snprintf(ain, sizeof(ain), "\"ain\":[%.3f,%.3f,%.3f,%.3f],", st.hw.ain_v[0], st.hw.ain_v[1], st.hw.ain_v[2],
                  st.hw.ain_v[3]);
    o += ain;
    append_kv(o, "ain_ok", static_cast<double>(st.hw.ain_ok), 0);
    append_kv(o, "i_sec", st.hw.current_sections_a, 2);
    append_kv(o, "i_drv", st.hw.current_driver_a, 2);
    append_kv(o, "flow_total", static_cast<double>(st.hw.flow_total), 0);
    append_kv(o, "wheel_total", static_cast<double>(st.hw.wheel_total), 0);
    append_kv(o, "io_err", static_cast<double>(st.hw.io_errors), 0);
    o.back() = '}';
    o += ',';
    append_kv(o, "alarms", static_cast<double>(st.alarms_active), 0);
    append_kv(o, "alarms_new", static_cast<double>(st.alarms_unacked), 0);
    static const char *const cal_states[] = {"Idle", "Running", "Stopped"};
    o += "\"flow_cal\":{";
    append_kv(o, "state", cal_states[static_cast<int>(st.flow_cal.state)]);
    append_kv(o, "pulses", static_cast<double>(st.flow_cal.pulses), 0);
    append_kv(o, "before", st.flow_cal.weight_before_kg, 1);
    append_kv(o, "after", st.flow_cal.weight_after_kg, 1);
    append_kv(o, "liters_in", st.flow_cal.liters_entered, 1);
    append_kv(o, "liters", st.flow_cal_liters, 2);
    append_kv(o, "ppl", st.flow_cal_ppl, 2);
    append_kv(o, "ok", st.flow_cal_ok);
    append_kv(o, "error", st.flow_cal_error);
    o.back() = '}';
    o += ",\"wheel_cal\":{";
    append_kv(o, "state", cal_states[static_cast<int>(st.wheel_cal.state)]);
    append_kv(o, "pulses", static_cast<double>(st.wheel_cal.pulses), 0);
    append_kv(o, "distance", st.wheel_cal.distance_m, 1);
    append_kv(o, "ppm", st.wheel_cal_ppm, 1);
    append_kv(o, "ok", st.wheel_cal_ok);
    append_kv(o, "error", st.wheel_cal_error);
    o.back() = '}';
    o += ',';
    append_totals(o, "day", persistent_.day);
    append_totals(o, "total", persistent_.total);
    o += "\"alarm_list\":[";
    bool first = true;
    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(AlarmId::COUNT); ++i) {
        if (!((st.alarms_active >> i) & 1u)) continue;
        const AlarmInfo &a = alarm_info(static_cast<AlarmId>(i));
        char buf[200];
        std::snprintf(buf, sizeof(buf), "%s{\"code\":\"%s\",\"text\":\"%s\",\"sev\":%d,\"new\":%s}",
                      first ? "" : ",", a.code, json_escape(a.text).c_str(), static_cast<int>(a.severity),
                      ((st.alarms_unacked >> i) & 1u) ? "true" : "false");
        o += buf;
        first = false;
    }
    o += "],";
    append_kv(o, "uptime", static_cast<double>(st.uptime_s), 0);
    o.back() = '}';
    return o;
}

} // namespace sprayer
