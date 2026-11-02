#include "pulse_input.hpp"

#include "driver/gpio.h"
#include "esp_attr.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"

namespace hw {
namespace {
portMUX_TYPE mux = portMUX_INITIALIZER_UNLOCKED;
bool isr_service_installed = false;

void IRAM_ATTR isr_trampoline(void *arg) { static_cast<PulseInput *>(arg)->on_edge(); }
} // namespace

void IRAM_ATTR PulseInput::on_edge() {
    const std::int64_t now = esp_timer_get_time();
    const std::int64_t dt = now - last_edge_us_;
    if (last_edge_us_ != 0 && dt < static_cast<std::int64_t>(min_period_us_)) return; // pergés
    portENTER_CRITICAL_ISR(&mux);
    if (last_edge_us_ != 0) last_period_us_ = dt > 0xFFFFFFFF ? 0xFFFFFFFFu : static_cast<std::uint32_t>(dt);
    last_edge_us_ = now;
    count_ = count_ + 1;
    total_ = total_ + 1;
    portEXIT_CRITICAL_ISR(&mux);
}

bool PulseInput::begin(int gpio, std::uint32_t min_period_us, bool rising_edge) {
    gpio_ = gpio;
    min_period_us_ = min_period_us;
    if (gpio < 0) return true; // ezen a panelen nincs bekötve
    gpio_config_t cfg{};
    cfg.pin_bit_mask = 1ULL << gpio;
    cfg.mode = GPIO_MODE_INPUT;
    cfg.pull_up_en = GPIO_PULLUP_ENABLE;
    cfg.pull_down_en = GPIO_PULLDOWN_DISABLE;
    cfg.intr_type = rising_edge ? GPIO_INTR_POSEDGE : GPIO_INTR_NEGEDGE; // optocsatoló: aktív alacsony
    if (gpio_config(&cfg) != ESP_OK) return false;
    if (!isr_service_installed) {
        const esp_err_t e = gpio_install_isr_service(0);
        if (e != ESP_OK && e != ESP_ERR_INVALID_STATE) return false;
        isr_service_installed = true;
    }
    return gpio_isr_handler_add(static_cast<gpio_num_t>(gpio), isr_trampoline, this) == ESP_OK;
}

sprayer::PulseSample PulseInput::take() {
    sprayer::PulseSample s;
    std::int64_t last = 0;
    portENTER_CRITICAL(&mux);
    s.count = count_;
    count_ = 0;
    s.last_period_us = last_period_us_;
    last = last_edge_us_;
    portEXIT_CRITICAL(&mux);
    if (last != 0) {
        const std::int64_t since = esp_timer_get_time() - last;
        s.us_since_last = since > 0xFFFFFFFE ? 0xFFFFFFFEu : static_cast<std::uint32_t>(since);
    }
    return s;
}

} // namespace hw
