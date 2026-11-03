#pragma once
// A panel kimenetei és analóg bemenetei (RCv1.7: PCA9685 szelepkimenetek, H-híd PWM a szabályzónak,
// Cytron engedélyezés, ADS1115 analóg bemenetek, áramszenzorok). Kimenet nélküli panelen üres.
#include "sprayer/hw_map.hpp"

#include <cstdint>

namespace hw {

struct IoDiag {
    bool has_outputs = false;
    bool i2c_ok = false;
    bool pca_found = false;
    bool pca2_found = false;         ///< bővítő PCA9685 (0x41)
    bool ext_enabled = false;        ///< a bővítő be van állítva
    int output_count = 0;            ///< használható szelepkimenetek (8 vagy 16)
    bool ads_found = false;
    bool pcf_found = false;
    std::uint32_t i2c_errors = 0;
    bool outputs_enabled = false;
    std::uint16_t valve_on = 0;      ///< bekapcsolt szelepkimenetek (bit k = k+1. kimenet)
    std::uint16_t valve_used = 0;
    int main_index = -1;
    int sections_mapped = 0;
    float in1_pct = 0.0f, in2_pct = 0.0f;
    bool driver_enable = false;
    float ain_v[4] = {0, 0, 0, 0};   ///< ADS1115 AIN0..3, V
    bool ain_valid[4] = {false, false, false, false};
    float current_sections_a = -1.0f; ///< áramszenzor (szakaszok), A; -1 = nincs
    float current_driver_a = -1.0f;   ///< áramszenzor (Cytron), A
};

class BoardIo {
public:
    bool begin();
    /// Vezérlési ciklusonként: számított kimenetek -> hardver; analóg bemenetek léptetése.
    void apply(const sprayer::Settings &s, const sprayer::Outputs &o);
    /// Minden kimenet azonnal ki (OTA, gyári visszaállítás, újraindítás előtt).
    void all_off();
    IoDiag diag() const { return diag_; }
    /// ADS1115 csatorna feszültsége (V); false, ha nincs érvényes mérés.
    bool ain(int ch, float &volts) const;

private:
    void write_valves(const sprayer::Settings &s, const sprayer::ValveMap &m, bool enabled);
    void poll_ads();
    void poll_currents();

    IoDiag diag_;
    std::uint16_t last_pca_[2] = {0xFFFF, 0xFFFF};
    bool last_pca_valid_[2] = {false, false};
    unsigned refresh_ = 0;
    int ads_ch_ = 0;
    bool ads_started_ = false;
    int pwm_freq_ = 0;
    unsigned probe_timer_ = 0;
    unsigned probe_timer2_ = 0;
};

} // namespace hw
