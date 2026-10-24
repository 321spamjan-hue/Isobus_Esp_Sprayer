#include "sprayer/regulator.hpp"

#include <cmath>

namespace sprayer {
namespace {
float clampf(float v, float lo, float hi) { return v < lo ? lo : (v > hi ? hi : v); }
constexpr float MIN_TARGET_LPM = 0.05f;
constexpr float MANUAL_STEP_PCT = 2.0f;      // arányos szelep, egy kézi gombnyomás
constexpr float MANUAL_HOLD_PCT_S = 10.0f;   // arányos szelep, nyomva tartott gomb
constexpr float MANUAL_PULSE_S = 0.30f;      // motoros szelep, egy kézi gombnyomás
constexpr float LEARN_AFTER_S = 2.0f;

/// Mennyi ideig kell hajtani a motort, hogy a PWM×idő terület (%·s) elérje az `area`-t,
/// ha a kitöltés `mn`-ről `rate` %/s-mal fut fel `mx`-ig (felfutási rámpa figyelembevétele).
float pulse_time_for_area(float area, float mn, float mx, float rate) {
    if (area <= 0.0f || mx <= 0.0f) return 0.0f;
    if (rate <= 0.0f || mx <= mn) return area / mx;
    const float t_r = (mx - mn) / rate;
    const float a_r = 0.5f * (mn + mx) * t_r;
    if (area <= a_r) return (-mn + std::sqrt(mn * mn + 2.0f * rate * area)) / rate;
    return t_r + (area - a_r) / mx;
}
} // namespace

void Regulator::reset() {
    duty_target_ = duty_out_ = 0.0f;
    prev_target_lpm_ = 0.0f;
    in_tol_time_ = 0.0f;
    was_open_ = false;
    mstate_ = MState::Idle;
    timer_ = 0.0f;
    drive_cmd_ = drive_out_ = 0.0f;
    drive_dir_ = 0;
    shut_done_ = false;
    pending_steps_ = 0;
    motor_was_open_ = false;
}

void Regulator::restore(float learned_duty, float learned_lpm, float motor_pos) {
    learned_duty_ = learned_duty;
    learned_lpm_ = learned_lpm;
    pos_ = clampf(motor_pos, 0.0f, 1.0f);
    restore_pos_ = pos_;
}

float Regulator::ramp(float current, float target, float up_per_s, float down_per_s, float dt) {
    if (target > current) {
        const float n = current + up_per_s * dt;
        return n > target ? target : n;
    }
    const float n = current - down_per_s * dt;
    return n < target ? target : n;
}

RegulatorOutput Regulator::step(const Settings &s, const RegulatorInputs &in) {
    if (static_cast<RegulatorType>(s.reg_type) == RegulatorType::ProportionalPump) return step_prop(s, in);
    return step_motor(s, in);
}

// ----------------------------------------------------------------------------- arányos szelep
RegulatorOutput Regulator::step_prop(const Settings &s, const RegulatorInputs &in) {
    RegulatorOutput out;
    const float mn = s.pwm_min_pct, mx = s.pwm_max_pct;
    const float dt = in.dt_s;
    const float err = in.target_lpm > MIN_TARGET_LPM ? (in.target_lpm - in.actual_lpm) / in.target_lpm * 100.0f : 0.0f;
    const bool in_tol = std::fabs(err) <= s.tolerance_pct;
    out.error_pct = err;
    out.in_tolerance = in_tol;

    if (!in.main_open) {
        duty_target_ = 0.0f;
        duty_out_ = ramp(duty_out_, 0.0f, s.ramp_up_pct_s, s.ramp_down_pct_s, dt);
        was_open_ = false;
        in_tol_time_ = 0.0f;
        out.pwm_pct = duty_out_;
        out.active = duty_out_ > 0.01f;
        out.state = "ZÁRVA";
        return out;
    }
    if (!was_open_) {
        // indulás: tanult érték az aktuális cél-átfolyásra arányosítva, különben kezdő PWM
        float start = s.prop_start_pct;
        if (learned_duty_ >= 0.0f && learned_lpm_ > MIN_TARGET_LPM && in.target_lpm > MIN_TARGET_LPM)
            start = mn + (learned_duty_ - mn) * in.target_lpm / learned_lpm_;
        duty_target_ = clampf(start, mn, mx);
        prev_target_lpm_ = in.target_lpm;
        was_open_ = true;
    }

    if (!in.auto_mode) {
        duty_target_ += in.manual_steps * MANUAL_STEP_PCT + in.manual_hold_dir * MANUAL_HOLD_PCT_S * dt;
        duty_target_ = clampf(duty_target_, mn, mx);
        out.state = "KÉZI";
    } else if (in.hold || in.target_lpm <= MIN_TARGET_LPM) {
        out.state = "TART";
    } else {
        if (prev_target_lpm_ > MIN_TARGET_LPM && std::fabs(in.target_lpm / prev_target_lpm_ - 1.0f) > 0.03f) {
            // előrecsatolás: a cél-átfolyás arányában azonnal korrigál (pl. sebességváltozás)
            duty_target_ = mn + (duty_target_ - mn) * in.target_lpm / prev_target_lpm_;
            prev_target_lpm_ = in.target_lpm;
        } else if (prev_target_lpm_ <= MIN_TARGET_LPM) {
            prev_target_lpm_ = in.target_lpm;
        }
        if (!in_tol) {
            // integráló korrekció: hibával arányos, de korlátozott sebességű (a mérés késik)
            const float e = clampf(err, -50.0f, 50.0f);
            const float rate = clampf(0.03f * static_cast<float>(s.reg_gain) * e, -15.0f, 15.0f); // %/s
            duty_target_ += rate * dt;
        }
        duty_target_ = clampf(duty_target_, mn, mx);
        if (in_tol) {
            in_tol_time_ += dt;
            if (in_tol_time_ >= LEARN_AFTER_S) {
                learned_duty_ = duty_target_;
                learned_lpm_ = in.target_lpm;
            }
        } else {
            in_tol_time_ = 0.0f;
        }
        out.saturated_high = duty_target_ >= mx - 0.01f && err > s.tolerance_pct;
        out.saturated_low = duty_target_ <= mn + 0.01f && err < -s.tolerance_pct;
        out.state = "AUTO";
    }
    duty_out_ = ramp(duty_out_, duty_target_, s.ramp_up_pct_s, s.ramp_down_pct_s, dt);
    out.pwm_pct = duty_out_;
    out.active = duty_out_ > 0.01f;
    out.dir_more = true;
    out.dir_level = !s.dir_invert;
    return out;
}

// ----------------------------------------------------------------------------- motoros szelep
RegulatorOutput Regulator::step_motor(const Settings &s, const RegulatorInputs &in) {
    RegulatorOutput out;
    const float mn = s.pwm_min_pct, mx = s.pwm_max_pct;
    const float dt = in.dt_s;
    const float travel = s.motor_travel_s > 0.1f ? s.motor_travel_s : 0.1f;
    const float err = in.target_lpm > MIN_TARGET_LPM ? (in.target_lpm - in.actual_lpm) / in.target_lpm * 100.0f : 0.0f;
    const bool in_tol = std::fabs(err) <= s.tolerance_pct;
    const bool reg_main = s.reg_is_main != 0;
    out.error_pct = err;
    out.in_tolerance = in_tol;

    auto drive = [&](int dir, float pwm) {
        if (dir != drive_dir_) drive_out_ = 0.0f; // irányváltás: újraindul a rámpa
        drive_dir_ = dir;
        drive_cmd_ = clampf(pwm, mn, mx);
    };
    auto stop = [&]() { drive_cmd_ = 0.0f; };

    const char *state = "";
    if (!in.main_open) {
        pending_steps_ = 0;
        if (reg_main) {
            if (!shut_done_) {
                if (mstate_ != MState::ShutOff) {
                    restore_pos_ = pos_;
                    mstate_ = MState::ShutOff;
                    timer_ = 0.0f;
                }
                drive(-1, mx);
                timer_ += dt;
                if (timer_ >= travel * 1.25f) {
                    pos_ = 0.0f;
                    shut_done_ = true;
                    stop();
                    mstate_ = MState::Idle;
                }
                state = "LEZÁRÁS";
            } else {
                stop();
                state = "ZÁRVA";
            }
        } else {
            stop();
            mstate_ = MState::Idle;
            state = "ZÁRVA";
        }
    } else {
        if (reg_main && (shut_done_ || mstate_ == MState::ShutOff)) {
            mstate_ = MState::Restore;
            shut_done_ = false;
        } else if (!motor_was_open_) {
            // nyitás után megvárjuk, míg az átfolyásmérés beáll, csak utána korrigálunk
            mstate_ = MState::Pause;
            timer_ = 1.0f;
        }
        if (mstate_ == MState::Restore) {
            drive(+1, mx);
            state = "VISSZAÁLLÁS";
            if (pos_ >= restore_pos_ - 0.005f) {
                stop();
                drive_out_ = 0.0f; // végállás-visszaállításnál nincs kifutás
                mstate_ = MState::Pause;
                timer_ = 1.0f;
            }
        } else if (!in.auto_mode) {
            pending_steps_ += in.manual_steps;
            state = "KÉZI";
            if (in.manual_hold_dir != 0) {
                drive(in.manual_hold_dir > 0 ? +1 : -1, mx);
                mstate_ = MState::Manual;
                pending_steps_ = 0;
            } else if (mstate_ == MState::Pulse) {
                timer_ -= dt;
                if (timer_ <= 0.0f) {
                    stop();
                    mstate_ = MState::Idle;
                }
            } else if (pending_steps_ != 0) {
                const int dir = pending_steps_ > 0 ? +1 : -1;
                pending_steps_ -= dir;
                drive(dir, mx);
                mstate_ = MState::Pulse;
                timer_ = MANUAL_PULSE_S;
            } else {
                stop();
                mstate_ = MState::Idle;
            }
        } else if (in.hold || in.target_lpm <= MIN_TARGET_LPM) {
            stop();
            mstate_ = MState::Idle;
            pending_steps_ = 0;
            state = "TART";
        } else {
            state = "AUTO";
            pending_steps_ = 0;
            const float gain = static_cast<float>(s.reg_gain);
            switch (mstate_) {
            case MState::Pulse:
                timer_ -= dt;
                if (timer_ <= 0.0f) {
                    stop();
                    mstate_ = MState::Pause;
                    // mérés beállására várunk; nagy eltérésnél rövidebb szünet
                    timer_ = 1.4f - 0.06f * gain;
                }
                break;
            case MState::Pause:
                timer_ -= dt;
                if (timer_ <= 0.0f) mstate_ = MState::Idle;
                break;
            default:
                if (!in_tol) {
                    // Feltételezés: az átfolyás nagyjából arányos a szelepállással, így a szükséges
                    // elmozdulás ≈ helyzet × relatív hiba. A szabályzási állandó (1..10) ennek
                    // 10..100%-át hajtja végre egy lépésben (10 = egy lépésben próbál beállni).
                    const float k_corr = 0.1f * gain;
                    const float rel = clampf(err / 100.0f, -0.8f, 1.5f);
                    const float base = pos_ > 0.05f ? pos_ : 0.05f;
                    const float dpos = std::fabs(base * rel * k_corr);
                    drive(err > 0.0f ? +1 : -1, mx);
                    mstate_ = MState::Pulse;
                    timer_ = clampf(pulse_time_for_area(dpos * travel * 100.0f, mn, mx, s.ramp_up_pct_s), 0.05f, 2.0f);
                } else {
                    stop();
                    mstate_ = MState::Idle;
                }
                break;
            }
            out.saturated_high = pos_ >= 0.999f && err > s.tolerance_pct;
            out.saturated_low = pos_ <= 0.001f && err < -s.tolerance_pct;
        }
    }

    // rámpa és helyzetbecslés
    if (drive_cmd_ > 0.0f && drive_dir_ != 0) {
        if (drive_out_ < mn) drive_out_ = mn;
        drive_out_ = ramp(drive_out_, drive_cmd_, s.ramp_up_pct_s, s.ramp_down_pct_s, dt);
    } else {
        drive_out_ = ramp(drive_out_, 0.0f, s.ramp_up_pct_s, s.ramp_down_pct_s, dt);
        if (drive_out_ < mn) drive_out_ = 0.0f;
    }
    if (drive_out_ > 0.0f && drive_dir_ != 0) {
        pos_ += static_cast<float>(drive_dir_) * (drive_out_ / 100.0f) * dt / travel;
        pos_ = clampf(pos_, 0.0f, 1.0f);
    }
    motor_was_open_ = in.main_open;
    out.pwm_pct = drive_out_;
    out.active = drive_out_ > 0.0f;
    out.dir_more = drive_dir_ >= 0;
    out.dir_level = out.dir_more != (s.dir_invert != 0);
    out.position_est = pos_;
    out.state = state;
    return out;
}

} // namespace sprayer
