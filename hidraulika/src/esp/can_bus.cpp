#include "can_bus.hpp"

#include "board.hpp"
#include "web.hpp"

#include "driver/twai.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <atomic>

namespace can_bus {
namespace {
// ISO 11783-7: sebességüzenetek (PDU2), adat 0–1. bájt: mm/s, little endian; > 0xFAFF = érvénytelen / hiba
constexpr std::uint32_t PGN_MACHINE_SPEED = 0xF022;   // Machine Selected Speed (a traktor által választott)
constexpr std::uint32_t PGN_GROUND_SPEED = 0xFE49;    // Ground-based Speed (radar / GNSS)
constexpr std::uint32_t PGN_WHEEL_SPEED = 0xFE48;     // Wheel-based Speed
constexpr std::uint32_t VALID_MS = 1000;
const char *const SRC_NAME[3] = {"Machine Selected Speed", "Ground-based Speed", "Wheel-based Speed"};

std::atomic<std::uint32_t> mm_s[3];
std::atomic<std::uint32_t> at_ms[3];
std::atomic<std::uint32_t> frames{0}, speed_frames{0};
std::atomic<bool> started{false};

std::uint32_t ms_now() { return static_cast<std::uint32_t>(esp_timer_get_time() / 1000); }

void rx_task(void *) {
    twai_message_t m;
    for (;;) {
        if (twai_receive(&m, pdMS_TO_TICKS(200)) != ESP_OK) continue;
        ++frames;
        if (!m.extd || m.rtr || m.data_length_code < 2) continue;
        const std::uint32_t pf = (m.identifier >> 16) & 0xFF;
        std::uint32_t pgn = (m.identifier >> 8) & 0x3FFFF;
        if (pf < 240) pgn &= 0x3FF00;   // PDU1: a cél cím nem része a PGN-nek
        int src = -1;
        if (pgn == PGN_MACHINE_SPEED) src = 0;
        else if (pgn == PGN_GROUND_SPEED) src = 1;
        else if (pgn == PGN_WHEEL_SPEED) src = 2;
        if (src < 0) continue;
        const std::uint32_t v = static_cast<std::uint32_t>(m.data[0]) | (static_cast<std::uint32_t>(m.data[1]) << 8);
        if (v > 0xFAFF) continue;
        mm_s[src] = v;
        at_ms[src] = ms_now();
        ++speed_frames;
    }
}
} // namespace

bool start() {
    twai_general_config_t g = TWAI_GENERAL_CONFIG_DEFAULT(static_cast<gpio_num_t>(board::CAN_TX_GPIO),
                                                          static_cast<gpio_num_t>(board::CAN_RX_GPIO), TWAI_MODE_LISTEN_ONLY);
    g.rx_queue_len = 64;
    twai_timing_config_t t = TWAI_TIMING_CONFIG_250KBITS();
    twai_filter_config_t f = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    if (twai_driver_install(&g, &t, &f) != ESP_OK || twai_start() != ESP_OK) {
        web::log("ERROR", "CAN (TWAI) indítási hiba");
        return false;
    }
    for (auto &a : at_ms) a = 0;
    started = true;
    xTaskCreatePinnedToCore(rx_task, "can_rx", 3072, nullptr, 5, nullptr, 0);
    web::log("INFO", "CAN: hallgatás 250 kbit/s (sebességüzenetek)");
    return true;
}

bool speed(float &kmh, std::uint32_t now_ms) {
    for (int i = 0; i < 3; ++i) {
        const std::uint32_t t = at_ms[i].load();
        if (t != 0 && static_cast<std::uint32_t>(now_ms - t) <= VALID_MS) {
            kmh = static_cast<float>(mm_s[i].load()) * 0.0036f;
            return true;
        }
    }
    kmh = 0.0f;
    return false;
}

Diag diag() {
    Diag d;
    d.started = started;
    d.frames = frames;
    d.speed_frames = speed_frames;
    const std::uint32_t now = ms_now();
    for (int i = 0; i < 3; ++i) {
        const std::uint32_t t = at_ms[i].load();
        if (t != 0 && static_cast<std::uint32_t>(now - t) <= VALID_MS) {
            d.speed_src = SRC_NAME[i];
            break;
        }
    }
    if (started) {
        twai_status_info_t s;
        if (twai_get_status_info(&s) == ESP_OK) {
            switch (s.state) {
            case TWAI_STATE_RUNNING: d.state = "működik"; break;
            case TWAI_STATE_BUS_OFF: d.state = "BUS OFF"; break;
            case TWAI_STATE_RECOVERING: d.state = "helyreáll"; break;
            default: d.state = "leállítva"; break;
            }
        }
    }
    return d;
}

} // namespace can_bus
