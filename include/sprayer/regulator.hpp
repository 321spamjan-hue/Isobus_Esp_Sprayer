#pragma once
// Kijuttatás-szabályzó: két hardverváltozat közös felülettel.
//  * Motoros szabályzószelep (PWM + DIR): inkrementális, impulzus–szünet szabályzás.
//    A PWM itt a motor mozgatási ereje/sebessége, nem a szelepállás.
//  * Arányos szelep hidromotoros szivattyúhoz (PWM): a kitöltési tényező adja az átfolyást,
//    PI jellegű szabályzás előrecsatolással és tanult kezdőértékkel.
// Mindkettőnél: PWM min/max, felfutás/lefutás (rámpa), tolerancia, szabályzási állandó.
#include "sprayer/params_gen.hpp"

#include <cstdint>

namespace sprayer {

enum class RegulatorType : std::uint8_t { MotorValve = 0, ProportionalPump = 1 };

struct RegulatorInputs {
    float dt_s = 0.05f;
    bool main_open = false;      ///< a főelzáró nyitva (kijuttatás engedélyezett)
    bool hold = false;           ///< "Szabályzás ez alatt ki": nincs korrekció
    bool auto_mode = true;
    float target_lpm = 0.0f;
    float actual_lpm = 0.0f;
    int manual_hold_dir = 0;     ///< kézi mód, nyomva tartott gomb: +1 több, -1 kevesebb
    int manual_steps = 0;        ///< kézi mód, gombnyomások száma (+/-) ebben a ciklusban
};

struct RegulatorOutput {
    float pwm_pct = 0.0f;        ///< kimenő kitöltési tényező
    bool dir_more = true;        ///< logikai irány: több átfolyás felé
    bool dir_level = true;       ///< DIR kimenet fizikai szintje (dir_invert figyelembevételével)
    bool active = false;         ///< kimenet aktív (motor mozog / PWM > 0)
    float position_est = 0.5f;   ///< motoros szelep becsült helyzete 0 (min) .. 1 (max)
    bool saturated_high = false; ///< végálláson, mégis több kellene
    bool saturated_low = false;  ///< végálláson, mégis kevesebb kellene
    bool in_tolerance = false;
    float error_pct = 0.0f;
    const char *state = "";
};

class Regulator {
public:
    void reset();
    RegulatorOutput step(const Settings &s, const RegulatorInputs &in);

    // tanult értékek (tartósan menthetők)
    float learned_duty() const { return learned_duty_; }
    float learned_lpm() const { return learned_lpm_; }
    float motor_position() const { return pos_; }
    void restore(float learned_duty, float learned_lpm, float motor_pos);

private:
    RegulatorOutput step_prop(const Settings &s, const RegulatorInputs &in);
    RegulatorOutput step_motor(const Settings &s, const RegulatorInputs &in);
    static float ramp(float current, float target, float up_per_s, float down_per_s, float dt);

    // arányos szelep
    float duty_target_ = 0.0f;
    float duty_out_ = 0.0f;
    float prev_target_lpm_ = 0.0f;
    float learned_duty_ = -1.0f;
    float learned_lpm_ = 0.0f;
    float in_tol_time_ = 0.0f;
    bool was_open_ = false;

    // motoros szelep
    enum class MState : std::uint8_t { Idle, Pulse, Pause, ShutOff, Restore, Manual };
    MState mstate_ = MState::Idle;
    float pos_ = 0.5f;
    float restore_pos_ = 0.5f;
    float timer_ = 0.0f;
    float drive_cmd_ = 0.0f;     ///< kívánt motor PWM az aktuális mozgáshoz
    float drive_out_ = 0.0f;     ///< rámpázott tényleges motor PWM
    int drive_dir_ = 0;          ///< +1 több, -1 kevesebb, 0 áll
    bool shut_done_ = false;
    bool motor_was_open_ = false;
    int pending_steps_ = 0;
};

} // namespace sprayer
