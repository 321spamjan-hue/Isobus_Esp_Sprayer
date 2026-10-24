#pragma once
// A folyadékkijuttató vezérlő magja. Hordozható (ESP32 + PC), nincs benne hardver- vagy
// ISOBUS-függés: a bemeneteket ciklusonként kapja (TickInputs), a kimeneteket (Outputs)
// és a kijelzendő állapotot (Status) visszaadja. A hívó gondoskodik a szálbiztonságról.
#include "sprayer/pulse.hpp"
#include "sprayer/regulator.hpp"
#include "sprayer/settings.hpp"

#include <array>
#include <cstdint>
#include <string>

namespace sprayer {

// ------------------------------------------------------------------------- sebesség
enum class SpeedSource : std::uint8_t { None, Wheel, IsobusGround, IsobusWheel, IsobusMachine, Nmea, Simulated };
const char *speed_source_label(SpeedSource s);

struct IsobusSpeedValue {
    bool valid = false;        ///< érkezett már ilyen üzenet
    float kmh = 0.0f;
    std::uint32_t age_ms = 0xFFFFFFFFu;
};
struct IsobusSpeeds {
    IsobusSpeedValue ground, wheel, machine, nmea;
};

struct SpeedResult {
    float kmh = 0.0f;
    SpeedSource used = SpeedSource::None;
    bool valid = false;        ///< van használható sebességjel
    bool fallback = false;     ///< ISOBUS kiesett, a kerékszenzor helyettesít
};

SpeedResult select_speed(const Settings &s, float wheel_kmh, const IsobusSpeeds &isobus);

// ------------------------------------------------------------------------- riasztások
enum class AlarmId : std::uint8_t {
    NoFlow,
    RateNotHeld,
    NoSpeed,
    SpeedFallback,
    TankLow,
    TankEmpty,
    FlowNotCalibrated,
    WheelNotCalibrated,
    SectionWidthSum,
    SimulationActive,
    TcLost,
    COUNT
};
enum class Severity : std::uint8_t { Info = 0, Warning = 1, Alarm = 2 };
struct AlarmInfo {
    const char *code;
    const char *text;
    Severity severity;
};
const AlarmInfo &alarm_info(AlarmId id);

class Alarms {
public:
    void set(AlarmId id, bool active);
    bool active(AlarmId id) const { return (active_ >> static_cast<unsigned>(id)) & 1u; }
    std::uint32_t active_mask() const { return active_; }
    std::uint32_t unacked_mask() const { return unacked_ & active_; }
    /// A legsúlyosabb nyugtázatlan riasztás (Alarm szint), vagy COUNT.
    AlarmId top_unacked_alarm() const;
    void ack_all() { unacked_ = 0; }
    void ack(AlarmId id) { unacked_ &= ~(1u << static_cast<unsigned>(id)); }

private:
    std::uint32_t active_ = 0, unacked_ = 0;
};

// ------------------------------------------------------------------------- kalibrálás
enum class CalState : std::uint8_t { Idle, Running, Stopped };

struct FlowCalibration {
    CalState state = CalState::Idle;
    std::uint32_t pulses = 0;
    float weight_before_kg = 0.0f;  ///< mérlegelés a kijuttatás előtt
    float weight_after_kg = 0.0f;   ///< mérlegelés utána
    float liters_entered = 0.0f;    ///< vagy közvetlenül a kijuttatott liter
    /// Eredmény: liter és imp/l. false + hibaüzenet, ha nem számolható.
    bool compute(float density, float &liters, float &ppl, const char **error) const;
};

struct WheelCalibration {
    CalState state = CalState::Idle;
    std::uint32_t pulses = 0;
    float distance_m = 100.0f;
    bool compute(float &pulses_per_100m, const char **error) const;
};

// ------------------------------------------------------------------------- számlálók
struct Totals {
    double area_m2 = 0.0;       ///< permetezett terület (aktív szélesség × út)
    double volume_l = 0.0;      ///< kijuttatott mennyiség
    double distance_m = 0.0;    ///< megtett út
    double work_time_s = 0.0;   ///< kijuttatással töltött idő
};

/// Tartósan mentendő állapot (NVS). Verzióváltáskor a magic/version alapján eldobható.
struct Persistent {
    static constexpr std::uint32_t MAGIC = 0x53505259u; // "SPRY"
    static constexpr std::uint32_t VERSION = 1;
    std::uint32_t magic = MAGIC;
    std::uint32_t version = VERSION;
    Totals day;
    Totals total;               ///< nem törölhető összesítő
    double tank_l = 0.0;
    float learned_duty = -1.0f;
    float learned_lpm = 0.0f;
    float motor_pos = 0.5f;
    std::uint32_t reserved[8] = {};
};

// ------------------------------------------------------------------------- szimulátor
/// Egyszerű folyamatmodell a próbapadi teszthez: a szabályzó kimenetéből átfolyást és
/// impulzusokat állít elő, valamint a szimulált sebességből kerékimpulzusokat.
class PlantSimulator {
public:
    void reset();
    /// @returns átfolyásmérő impulzusai ebben a ciklusban
    PulseSample step_flow(const Settings &s, float dt, bool main_open, float open_fraction,
                          const RegulatorOutput &reg);
    PulseSample step_wheel(const Settings &s, float dt, float speed_kmh);
    float true_flow_lpm() const { return flow_lpm_; }
    float valve_position() const { return valve_pos_; }

private:
    static PulseSample make_pulses(float hz, float dt, double &acc, double &since_us);
    float flow_lpm_ = 0.0f;
    float valve_pos_ = 0.5f;
    double flow_acc_ = 0.0, flow_since_us_ = 1e12;
    double wheel_acc_ = 0.0, wheel_since_us_ = 1e12;
};

// ------------------------------------------------------------------------- vezérlő
struct TickInputs {
    float dt_s = 0.05f;
    PulseSample flow;           ///< valódi átfolyásmérő (sim_flow esetén figyelmen kívül)
    PulseSample wheel;          ///< valódi kerékszenzor
    IsobusSpeeds isobus;
    bool tc_connected = false;
};

struct Outputs {
    bool main_valve = false;            ///< főelzáró: true = kijuttatás, false = visszakeringetés
    std::uint16_t section_mask = 0;     ///< szakaszszelepek (bit i = i+1. szakasz nyitva)
    float reg_pwm_pct = 0.0f;
    bool reg_dir_level = true;          ///< DIR kimenet szintje (motoros szelep)
    bool reg_dir_more = true;
    bool reg_active = false;
};

enum class BlockReason : std::uint8_t { None, MasterOff, NoSections, SpeedLow, NoSpeed };
const char *block_reason_label(BlockReason r);

enum class RateSource : std::uint8_t { Preset, TaskController };

struct Status {
    // sebesség
    float speed_kmh = 0.0f;
    SpeedSource speed_src = SpeedSource::None;
    bool speed_valid = false;
    bool speed_fallback = false;
    float wheel_hz = 0.0f;
    // átfolyás és kijuttatás
    float flow_hz = 0.0f;
    float flow_lpm = 0.0f;          ///< mért átfolyás (átfolyásmérő)
    float applied_lpm = 0.0f;       ///< ebből ténylegesen kijuttatott
    float returned_lpm = 0.0f;      ///< bypass: lekapcsolt szakaszokon visszavezetett
    float target_lpm = 0.0f;
    float base_rate = 0.0f;         ///< előírt érték (preset vagy TC), l/ha
    float target_rate = 0.0f;       ///< + a ±% eltolás, l/ha
    float actual_rate = 0.0f;       ///< mért, l/ha
    float rate_offset_pct = 0.0f;
    RateSource rate_source = RateSource::Preset;
    bool master = false;
    bool auto_mode = true;
    bool main_open = false;
    bool reg_hold = false;
    BlockReason block = BlockReason::MasterOff;
    // szakaszok
    int section_count = 0;
    std::uint16_t section_manual = 0;   ///< kézi előválasztás (VT/web gomb)
    std::uint16_t section_tc = 0;       ///< TC-SEC kérés
    std::uint16_t section_on = 0;       ///< eredő: bekapcsolt szakaszok
    bool tc_section_auto = false;       ///< a TC vezérli a szakaszokat
    float active_width_m = 0.0f;        ///< bekapcsolt szakaszok szélessége
    float reg_width_m = 0.0f;           ///< a szabályzás alapjául vett szélesség
    // tartály
    float tank_l = 0.0f;
    float tank_pct = 0.0f;
    float remaining_ha = 0.0f;
    float remaining_km = 0.0f;
    // szabályzó
    RegulatorOutput reg;
    float sim_true_flow_lpm = 0.0f;
    // kalibrálás
    FlowCalibration flow_cal;
    WheelCalibration wheel_cal;
    float flow_cal_liters = 0.0f;
    float flow_cal_ppl = 0.0f;
    bool flow_cal_ok = false;
    const char *flow_cal_error = "";
    float wheel_cal_ppm = 0.0f;
    bool wheel_cal_ok = false;
    const char *wheel_cal_error = "";
    // egyéb
    bool tc_connected = false;
    std::uint32_t alarms_active = 0;
    std::uint32_t alarms_unacked = 0;
    AlarmId top_alarm = AlarmId::COUNT;
    std::uint32_t uptime_s = 0;
};

class Sprayer {
public:
    Sprayer();

    void load(const Settings &settings, const Persistent &persistent);
    const Settings &settings() const { return settings_; }
    /// Egy paraméter módosítása (VT, web). Igazat ad, ha változott.
    bool set_param(std::uint16_t id, float value);
    bool set_param_str(std::uint16_t id, const char *value);
    /// Teljes beállításkészlet cseréje (web import). Normalizál.
    void replace_settings(const Settings &s);

    void tick(const TickInputs &in);

    // --- kezelőparancsok (VT softkey, web, AUX) ---
    void set_master(bool on);
    void toggle_master() { set_master(!master_); }
    void set_auto(bool on);
    void toggle_auto() { set_auto(!auto_mode_); }
    void rate_step(int dir);              ///< +1 / -1: ± rate_step_pct
    void rate_offset_reset() { rate_offset_steps_ = 0; }
    void select_preset(int index);        ///< 0..2
    void cycle_preset();
    void toggle_section(int index);
    void set_section(int index, bool on);
    void set_all_sections(bool on);
    void manual_hold(int dir) { manual_hold_dir_ = dir; manual_hold_timer_ = 1.0f; }
    void manual_step(int dir) { manual_steps_ += dir; }

    // --- Task Controller felől ---
    void tc_set_section_setpoint(int index, bool on);
    void tc_set_section_auto(bool on) { tc_section_auto_ = on; }
    void tc_set_rate(float l_per_ha) { tc_rate_ = l_per_ha; tc_rate_valid_ = true; }
    void tc_clear_rate() { tc_rate_valid_ = false; }
    bool tc_section_auto() const { return tc_section_auto_; }

    // --- tartály ---
    void tank_set(float liters);
    void tank_fill_full() { tank_set(settings_.tank_size); }
    void tank_add(float liters) { tank_set(static_cast<float>(persistent_.tank_l) + liters); }

    // --- számlálók ---
    void reset_day();

    // --- kalibrálás ---
    void flow_cal_start();
    void flow_cal_stop();
    void flow_cal_cancel();
    void flow_cal_set_weights(float before_kg, float after_kg);
    void flow_cal_set_liters(float liters);
    bool flow_cal_save();                 ///< imp/l mentése a beállításokba
    void wheel_cal_start();
    void wheel_cal_stop();
    void wheel_cal_cancel();
    void wheel_cal_set_pulses(std::uint32_t pulses);
    void wheel_cal_set_distance(float meters);
    bool wheel_cal_save();

    void ack_alarms() { alarms_.ack_all(); }

    const Outputs &outputs() const { return outputs_; }
    const Status &status() const { return status_; }
    const Persistent &persistent() const { return persistent_; }

    // módosítás-jelzők a mentéshez / DDOP frissítéshez (a hívó törli)
    bool settings_dirty = false;
    bool persistent_dirty = false;
    bool tc_values_changed = false;

    std::string status_json() const;

private:
    void update_persistent_from_regulator();
    float rate_offset_pct() const;

    Settings settings_;
    Persistent persistent_;
    Regulator regulator_;
    PlantSimulator sim_;
    PulseRate flow_rate_{0.5f, 0.2f};
    PulseRate wheel_rate_{1.5f, 0.3f};
    Alarms alarms_;
    Outputs outputs_;
    Status status_;

    bool master_ = false;
    bool auto_mode_ = true;
    int rate_offset_steps_ = 0;
    std::uint16_t section_manual_ = 0xFFFF;
    std::uint16_t section_tc_ = 0xFFFF;
    bool tc_section_auto_ = false;
    float tc_rate_ = 0.0f;
    bool tc_rate_valid_ = false;
    int manual_hold_dir_ = 0;
    float manual_hold_timer_ = 0.0f;
    int manual_steps_ = 0;

    FlowCalibration flow_cal_;
    WheelCalibration wheel_cal_;

    float no_flow_timer_ = 0.0f;
    float saturation_timer_ = 0.0f;
    float persist_timer_ = 0.0f;
    double uptime_s_ = 0.0;
    double last_tank_reported_ = -1.0;
    RegulatorOutput last_reg_;
};

} // namespace sprayer

namespace sprayer {
/// Egyszerű lapos JSON mezőolvasók (web API-hoz).
bool json_get_string(const char *json, const char *key, std::string &out);
bool json_get_number(const char *json, const char *key, double &out);

/// Webes/külső parancs végrehajtása a vezérlőn (a hívó zárol).
/// Parancsok: master, auto, rate_step, rate_reset, preset, section, all_sections, manual_step,
/// tank_set, tank_add, tank_full, reset_day, ack, equalize, flow_cal_start|stop|cancel|save,
/// flow_cal_before, flow_cal_after, flow_cal_liters, wheel_cal_start|stop|cancel|save,
/// wheel_cal_pulses, wheel_cal_distance
bool apply_command(Sprayer &s, const std::string &cmd, double value, std::string &error);
} // namespace sprayer
