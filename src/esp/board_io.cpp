#include "board_io.hpp"

#include "board.hpp"

#include <algorithm>
#include <cstring>

#if defined(SPRAYER_BOARD_RCV17)
#include "driver/gpio.h"
#include "driver/i2c_master.h"
#include "driver/ledc.h"
#include "esp_adc/adc_oneshot.h"
#endif

namespace hw {

#if defined(SPRAYER_BOARD_RCV17)
namespace {
i2c_master_bus_handle_t bus = nullptr;
i2c_master_dev_handle_t pca_dev[board::PCA9685_MAX] = {}, ads = nullptr;   // pca_dev[0] = 0x40 alap
adc_oneshot_unit_handle_t adc1 = nullptr, adc2 = nullptr;
constexpr int I2C_TIMEOUT_MS = 20;
constexpr ledc_channel_t CH_IN1 = LEDC_CHANNEL_0;
constexpr ledc_channel_t CH_IN2 = LEDC_CHANNEL_1;
constexpr ledc_timer_bit_t PWM_BITS = LEDC_TIMER_10_BIT;
constexpr int PWM_MAX = (1 << 10) - 1;

i2c_master_dev_handle_t add_dev(std::uint8_t addr) {
    i2c_device_config_t cfg{};
    cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    cfg.device_address = addr;
    cfg.scl_speed_hz = 400000;
    i2c_master_dev_handle_t h = nullptr;
    if (i2c_master_bus_add_device(bus, &cfg, &h) != ESP_OK) return nullptr;
    return h;
}

bool pca_init(i2c_master_dev_handle_t dev) {
    if (!dev) return false;
    const std::uint8_t mode1[] = {0x00, 0x20};   // auto-increment, ébren
    const std::uint8_t mode2[] = {0x01, 0x04};   // totem-pole kimenet
    return i2c_master_transmit(dev, mode1, 2, I2C_TIMEOUT_MS) == ESP_OK &&
           i2c_master_transmit(dev, mode2, 2, I2C_TIMEOUT_MS) == ESP_OK;
}

/// mind a 16 csatorna egyben: bit = 1 -> teljesen BE, 0 -> teljesen KI
bool pca_write(i2c_master_dev_handle_t dev, std::uint16_t levels) {
    std::uint8_t buf[1 + 16 * 4];
    buf[0] = 0x06;   // LED0_ON_L
    for (int ch = 0; ch < 16; ++ch) {
        const bool on = (levels >> ch) & 1u;
        std::uint8_t *p = buf + 1 + ch * 4;
        p[0] = 0;
        p[1] = on ? 0x10 : 0x00;   // ON_H bit4: teljesen be
        p[2] = 0;
        p[3] = on ? 0x00 : 0x10;   // OFF_H bit4: teljesen ki
    }
    return i2c_master_transmit(dev, buf, sizeof(buf), I2C_TIMEOUT_MS) == ESP_OK;
}

void set_duty(ledc_channel_t ch, float pct) {
    const int duty = static_cast<int>(std::clamp(pct, 0.0f, 100.0f) * PWM_MAX / 100.0f + 0.5f);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, ch, static_cast<std::uint32_t>(duty));
    ledc_update_duty(LEDC_LOW_SPEED_MODE, ch);
}

/// az eredeti RC firmware átszámítása: nyers 3000 -> 0 A, 500 -> 3,0 A
float current_from_raw(int raw) { return std::max(0.0f, (3000.0f - static_cast<float>(raw)) * 3.0f / 2500.0f); }
} // namespace
#endif

bool BoardIo::begin() {
    diag_.has_outputs = board::HAS_OUTPUTS;
#if defined(SPRAYER_BOARD_RCV17)
    // Cytron engedélyező: induláskor tiltva, a regulátor PWM 0
    gpio_config_t g{};
    g.pin_bit_mask = 1ULL << board::CYTRON_EN_GPIO;
    g.mode = GPIO_MODE_OUTPUT;
    gpio_config(&g);
    gpio_set_level(static_cast<gpio_num_t>(board::CYTRON_EN_GPIO), 0);

    ledc_timer_config_t t{};
    t.speed_mode = LEDC_LOW_SPEED_MODE;
    t.duty_resolution = PWM_BITS;
    t.timer_num = LEDC_TIMER_0;
    t.freq_hz = 500;
    t.clk_cfg = LEDC_AUTO_CLK;
    ledc_timer_config(&t);
    pwm_freq_ = 500;
    const int pins[2] = {board::REG_IN1_GPIO, board::REG_IN2_GPIO};
    const ledc_channel_t chs[2] = {CH_IN1, CH_IN2};
    for (int i = 0; i < 2; ++i) {
        ledc_channel_config_t c{};
        c.gpio_num = pins[i];
        c.speed_mode = LEDC_LOW_SPEED_MODE;
        c.channel = chs[i];
        c.timer_sel = LEDC_TIMER_0;
        c.duty = 0;
        ledc_channel_config(&c);
    }
    // a második (nem használt) H-híd bemenetei alacsonyan
    gpio_config_t g2{};
    g2.pin_bit_mask = (1ULL << board::REG2_IN1_GPIO) | (1ULL << board::REG2_IN2_GPIO);
    g2.mode = GPIO_MODE_OUTPUT;
    gpio_config(&g2);
    gpio_set_level(static_cast<gpio_num_t>(board::REG2_IN1_GPIO), 0);
    gpio_set_level(static_cast<gpio_num_t>(board::REG2_IN2_GPIO), 0);

    i2c_master_bus_config_t bc{};
    bc.i2c_port = I2C_NUM_0;
    bc.sda_io_num = static_cast<gpio_num_t>(board::I2C_SDA_GPIO);
    bc.scl_io_num = static_cast<gpio_num_t>(board::I2C_SCL_GPIO);
    bc.clk_source = I2C_CLK_SRC_DEFAULT;
    bc.glitch_ignore_cnt = 7;
    bc.flags.enable_internal_pullup = true;
    diag_.i2c_ok = i2c_new_master_bus(&bc, &bus) == ESP_OK;
    if (diag_.i2c_ok) {
        diag_.pca_found = i2c_master_probe(bus, board::PCA9685_ADDR, I2C_TIMEOUT_MS) == ESP_OK;
        for (int c = 1; c < board::PCA9685_MAX; ++c) {
            const auto addr = static_cast<std::uint8_t>(board::PCA9685_ADDR + c);
            pca_dev[c] = add_dev(addr);
            if (i2c_master_probe(bus, addr, I2C_TIMEOUT_MS) == ESP_OK && pca_init(pca_dev[c]) && pca_write(pca_dev[c], 0))
                diag_.ext_found |= static_cast<std::uint8_t>(1u << (c - 1));
        }
        diag_.ads_found = i2c_master_probe(bus, board::ADS1115_ADDR, I2C_TIMEOUT_MS) == ESP_OK;
        diag_.pcf_found = i2c_master_probe(bus, board::PCF8574_ADDR, I2C_TIMEOUT_MS) == ESP_OK;
        pca_dev[0] = add_dev(board::PCA9685_ADDR);
        ads = add_dev(board::ADS1115_ADDR);
        if (diag_.pca_found) diag_.pca_found = pca_init(pca_dev[0]) && pca_write(pca_dev[0], 0);
    }

    adc_oneshot_unit_init_cfg_t u1{};
    u1.unit_id = ADC_UNIT_1;
    if (adc_oneshot_new_unit(&u1, &adc1) == ESP_OK) {
        adc_oneshot_chan_cfg_t cc{};
        cc.atten = ADC_ATTEN_DB_12;
        cc.bitwidth = ADC_BITWIDTH_12;
        adc_oneshot_config_channel(adc1, ADC_CHANNEL_5, &cc);   // GPIO6: szakaszok árama
    }
    adc_oneshot_unit_init_cfg_t u2{};
    u2.unit_id = ADC_UNIT_2;
    if (adc_oneshot_new_unit(&u2, &adc2) == ESP_OK) {
        adc_oneshot_chan_cfg_t cc{};
        cc.atten = ADC_ATTEN_DB_12;
        cc.bitwidth = ADC_BITWIDTH_12;
        adc_oneshot_config_channel(adc2, ADC_CHANNEL_3, &cc);   // GPIO14: Cytron árama
    }
    return diag_.i2c_ok;
#else
    return true;
#endif
}

bool BoardIo::ain(int ch, float &volts) const {
    if (ch < 0 || ch > 3 || !diag_.ain_valid[ch]) return false;
    volts = diag_.ain_v[ch];
    return true;
}

void BoardIo::write_valves(const sprayer::Settings &s, const sprayer::ValveMap &m, bool enabled) {
#if defined(SPRAYER_BOARD_RCV17)
    // PCA9685-ök: az alap (kimenet 1–8) és a bővítők (9–16, 17–24, 25–32), mindegyiken kimenetenként 2 csatorna
    std::uint16_t levels[board::PCA9685_MAX] = {};
    if (enabled) {
        for (int k = 0; k < diag_.output_count; ++k) {
            if (!((m.used >> k) & 1u)) continue;   // hozzárendelés nélküli kimenet: nincs meghajtás
            bool a = false, b = false;
            const bool on = (m.on >> k) & 1u;
            if (k == m.main_index) sprayer::main_valve_levels(s, on, a, b);
            else if (k == m.light_index || k == m.grease_index) sprayer::plain_output_levels(on, a, b);
            else sprayer::valve_channel_levels(s, on, a, b);
            const int chip = k / board::OUTPUT_COUNT, j = k % board::OUTPUT_COUNT;
            if (a) levels[chip] |= static_cast<std::uint16_t>(1u << (2 * j));
            if (b) levels[chip] |= static_cast<std::uint16_t>(1u << (2 * j + 1));
        }
    }
    // változáskor azonnal, egyébként másodpercenként frissítünk (I2C zavar ellen)
    const bool periodic = ++refresh_ >= 20;
    if (periodic) refresh_ = 0;
    for (int chip = 0; chip <= diag_.ext_count; ++chip) {
        const bool found = chip ? ((diag_.ext_found >> (chip - 1)) & 1u) : diag_.pca_found;
        if (!periodic && last_pca_valid_[chip] && levels[chip] == last_pca_[chip]) continue;
        if (pca_dev[chip] && found && pca_write(pca_dev[chip], levels[chip])) {
            last_pca_[chip] = levels[chip];
            last_pca_valid_[chip] = true;
        } else {
            ++diag_.i2c_errors;
            last_pca_valid_[chip] = false;
        }
    }
#else
    (void)s;
    (void)m;
    (void)enabled;
#endif
}

void BoardIo::apply(const sprayer::Settings &s, const sprayer::Outputs &o) {
    const bool enabled = board::HAS_OUTPUTS && s.out_enable;
    diag_.outputs_enabled = enabled;
    diag_.ext_count = board::HAS_OUTPUTS ? std::clamp(static_cast<int>(s.io_ext), 0, 3) : 0;   // legfeljebb 3 bővítő (0x41–0x43)
    diag_.output_count = board::HAS_OUTPUTS ? sprayer::board_output_count(s, board::OUTPUT_COUNT) : 0;
    const sprayer::ValveMap m = sprayer::map_valves(s, o, board::HAS_OUTPUTS ? diag_.output_count : 16);
    diag_.valve_on = m.on;
    diag_.valve_used = m.used;
    diag_.main_index = m.main_index;
    diag_.sections_mapped = m.sections_mapped;
    const sprayer::RegulatorDrive d = sprayer::regulator_drive(s, o);
    diag_.in1_pct = d.in1_pct;
    diag_.in2_pct = d.in2_pct;
    diag_.driver_enable = d.enable && enabled;
#if defined(SPRAYER_BOARD_RCV17)
    // PCA9685 újrakeresése, ha induláskor nem válaszolt
    if (diag_.i2c_ok && !diag_.pca_found && ++probe_timer_ >= 40) {
        probe_timer_ = 0;
        if (i2c_master_probe(bus, board::PCA9685_ADDR, I2C_TIMEOUT_MS) == ESP_OK) diag_.pca_found = pca_init(pca_dev[0]);
    }
    // a beállított, de nem válaszoló bővítők újrakeresése (2 s-onként egy)
    const std::uint8_t want = static_cast<std::uint8_t>((1u << diag_.ext_count) - 1u);
    if (diag_.i2c_ok && (diag_.ext_found & want) != want && ++probe_timer2_ >= 40) {
        probe_timer2_ = 0;
        for (int t = 0; t < board::PCA9685_MAX - 1; ++t) {
            const int c = probe_next_;
            probe_next_ = probe_next_ % (board::PCA9685_MAX - 1) + 1;
            if (c > diag_.ext_count || ((diag_.ext_found >> (c - 1)) & 1u)) continue;
            const auto addr = static_cast<std::uint8_t>(board::PCA9685_ADDR + c);
            if (i2c_master_probe(bus, addr, I2C_TIMEOUT_MS) == ESP_OK && pca_init(pca_dev[c]))
                diag_.ext_found |= static_cast<std::uint8_t>(1u << (c - 1));
            break;
        }
    }
    diag_.ext_ok = (diag_.ext_found & want) == want;
    write_valves(s, m, enabled);
    const int f = std::clamp(static_cast<int>(s.pwm_freq_hz), 20, 5000);
    if (f != pwm_freq_ && ledc_set_freq(LEDC_LOW_SPEED_MODE, LEDC_TIMER_0, static_cast<std::uint32_t>(f)) == ESP_OK)
        pwm_freq_ = f;
    set_duty(CH_IN1, enabled ? d.in1_pct : 0.0f);
    set_duty(CH_IN2, enabled ? d.in2_pct : 0.0f);
    gpio_set_level(static_cast<gpio_num_t>(board::CYTRON_EN_GPIO), diag_.driver_enable ? 1 : 0);
    poll_ads();
    poll_currents();
#endif
}

void BoardIo::all_off() {
#if defined(SPRAYER_BOARD_RCV17)
    set_duty(CH_IN1, 0.0f);
    set_duty(CH_IN2, 0.0f);
    gpio_set_level(static_cast<gpio_num_t>(board::CYTRON_EN_GPIO), 0);
    for (int c = 0; c < board::PCA9685_MAX; ++c) {
        const bool found = c ? ((diag_.ext_found >> (c - 1)) & 1u) : diag_.pca_found;
        if (pca_dev[c] && found) pca_write(pca_dev[c], 0);
        last_pca_valid_[c] = false;
    }
#endif
}

void BoardIo::poll_ads() {
#if defined(SPRAYER_BOARD_RCV17)
    if (!ads || !diag_.ads_found) return;
    if (ads_started_) {
        // az előző konverzió eredménye (128 SPS: ~8 ms, a ciklus 50 ms)
        const std::uint8_t reg = 0x00;
        std::uint8_t rx[2] = {0, 0};
        if (i2c_master_transmit_receive(ads, &reg, 1, rx, 2, I2C_TIMEOUT_MS) == ESP_OK) {
            const std::int16_t raw = static_cast<std::int16_t>((rx[0] << 8) | rx[1]);
            diag_.ain_v[ads_ch_] = static_cast<float>(raw) * 6.144f / 32768.0f;
            diag_.ain_valid[ads_ch_] = true;
        } else {
            ++diag_.i2c_errors;
            diag_.ain_valid[ads_ch_] = false;
        }
        ads_ch_ = (ads_ch_ + 1) & 3;
    }
    // egyszeri konverzió: OS=1, MUX=100+ch (egyvégű), PGA ±6,144 V, egylövéses, 128 SPS, komparátor ki
    const std::uint8_t cfg[3] = {0x01, static_cast<std::uint8_t>(0x80 | ((4 + ads_ch_) << 4) | 0x01), 0x83};
    ads_started_ = i2c_master_transmit(ads, cfg, 3, I2C_TIMEOUT_MS) == ESP_OK;
    if (!ads_started_) ++diag_.i2c_errors;
#endif
}

void BoardIo::poll_currents() {
#if defined(SPRAYER_BOARD_RCV17)
    int raw = 0;
    if (adc1 && adc_oneshot_read(adc1, ADC_CHANNEL_5, &raw) == ESP_OK) diag_.current_sections_a = current_from_raw(raw);
    if (adc2 && adc_oneshot_read(adc2, ADC_CHANNEL_3, &raw) == ESP_OK) diag_.current_driver_a = current_from_raw(raw);
#endif
}

} // namespace hw
