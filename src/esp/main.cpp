// Folyadékkijuttató ISOBUS vezérlő – ESP32-S3
//
// Panelprofil: board.hpp. A gépkimeneteket (főelzáró, szakaszszelepek, szabályzó) csak kimenetekkel
// rendelkező panelen (RCv1.7) és csak a 'Kimenetek engedélyezése' beállítás mellett vezéreljük;
// a többi panelen a számított értékek a VT diagnosztikai oldalán és a weben látszanak.
#include "board.hpp"
#include "board_io.hpp"
#include "pulse_input.hpp"
#include "storage.hpp"
#include "web.hpp"

#include "sprayer_app.hpp"
#include "sprayer/vt_ids.hpp"

#include "isobus/hardware_integration/can_hardware_interface.hpp"
#include "isobus/hardware_integration/twai_plugin.hpp"
#include "isobus/isobus/can_stack_logger.hpp"

#include "driver/twai.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_system.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <cstdint>
#include <memory>

extern "C" const std::uint8_t pool_start[] asm("_binary_object_pool_iop_start");
extern "C" const std::uint8_t pool_end[] asm("_binary_object_pool_iop_end");

namespace {
class WebLogger final : public isobus::CANStackLogger {
public:
    void sink_CAN_stack_log(LoggingLevel level, const std::string &text) override {
        const char *lv = level >= LoggingLevel::Error ? "ERROR" : (level == LoggingLevel::Warning ? "WARN" : "INFO");
        web::log(lv, "ISOBUS: %.140s", text.c_str());
    }
};
WebLogger stack_logger;

app::Shared shared;
std::unique_ptr<app::SprayerApp> isobus_app;
hw::PulseInput flow_in, wheel_in;
hw::BoardIo board_io;

void outputs_off_on_shutdown() { board_io.all_off(); }

const char *twai_state_name(twai_state_t s) {
    switch (s) {
    case TWAI_STATE_STOPPED: return "STOPPED";
    case TWAI_STATE_RUNNING: return "RUNNING";
    case TWAI_STATE_BUS_OFF: return "BUS_OFF";
    case TWAI_STATE_RECOVERING: return "RECOVERING";
    default: return "UNKNOWN";
    }
}
} // namespace

extern "C" void app_main() {
    web::init_log();
    web::log("INFO", "Folyadékkijuttató vezérlő indul – %s", board::NAME);
    if (!board::HAS_OUTPUTS) web::log("WARN", "Ezen a panelen a gépkimenetek NINCSENEK vezérelve");
    // kimenetek: induláskor minden KI (a PCA9685 bekapcsoláskor is KI állásban van)
    const bool io_ok = board_io.begin();
    esp_register_shutdown_handler(&outputs_off_on_shutdown);
    if (board::HAS_OUTPUTS) {
        const hw::IoDiag io = board_io.diag();
        web::log(io_ok ? "INFO" : "ERROR", "I2C: %s · PCA9685: %s · ADS1115: %s · PCF8574: %s",
                 io.i2c_ok ? "OK" : "HIBA", io.pca_found ? "megvan" : "NINCS", io.ads_found ? "megvan" : "nincs",
                 io.pcf_found ? "megvan" : "nincs");
    }

    // --- beállítások és tartós adatok
    if (!storage::init()) web::log("ERROR", "NVS inicializálás sikertelen");
    sprayer::Settings settings;
    sprayer::Persistent persistent;
    const bool had_settings = storage::load_settings(settings);
    const bool had_persistent = storage::load_persistent(persistent);
    if (!had_settings && board::HAS_OUTPUTS) {
        // valódi átfolyásmérős panel: első indításkor nincs szimuláció
        settings.sim_flow = 0;
        settings.sim_wheel = 0;
    }
    web::log("INFO", "Beállítások: %s, számlálók: %s", had_settings ? "betöltve" : "alapértékek",
             had_persistent ? "betöltve" : "új");
    shared.core.load(settings, persistent);

    // --- Wi-Fi + web (a hálózati hiba nem állítja meg a vezérlést)
    const bool wifi_ok = web::start(&shared, nullptr, settings.wifi_pass);
    if (!wifi_ok) web::log("ERROR", "Wi-Fi / web indítás sikertelen");

    // --- impulzusbemenetek
    if (!flow_in.begin(board::FLOW_GPIO, board::FLOW_MIN_PERIOD_US, board::FLOW_RISING_EDGE))
        web::log("ERROR", "Átfolyásmérő bemenet (GPIO%d) hiba", board::FLOW_GPIO);
    if (!wheel_in.begin(board::WHEEL_GPIO, board::WHEEL_MIN_PERIOD_US)) web::log("ERROR", "DI2 (kerék) hiba");

    // --- CAN (250 kbit/s ISOBUS)
    twai_general_config_t general = TWAI_GENERAL_CONFIG_DEFAULT(
        static_cast<gpio_num_t>(board::CAN_TX_GPIO), static_cast<gpio_num_t>(board::CAN_RX_GPIO), TWAI_MODE_NORMAL);
    general.rx_queue_len = 64;
    general.tx_queue_len = 32;
    twai_timing_config_t timing = TWAI_TIMING_CONFIG_250KBITS();
    twai_filter_config_t filter = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    auto driver = std::make_shared<isobus::TWAIPlugin>(&general, &timing, &filter);
    isobus::CANStackLogger::set_can_stack_logger_sink(&stack_logger);
    isobus::CANStackLogger::set_log_level(isobus::CANStackLogger::LoggingLevel::Warning);
    isobus::CANHardwareInterface::set_number_of_can_channels(1);
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(0, driver);
    web::HwDiag hwd;
    hwd.can_started = isobus::CANHardwareInterface::start() && driver->get_is_valid();
    hwd.pool_size = static_cast<std::uint32_t>(pool_end - pool_start);
    web::log(hwd.can_started ? "INFO" : "ERROR", "CAN (TX GPIO%d, RX GPIO%d): %s", board::CAN_TX_GPIO,
             board::CAN_RX_GPIO, hwd.can_started ? "fut" : "NEM indult");
    web::log("INFO", "Object pool: %lu bájt, verzió %s", static_cast<unsigned long>(hwd.pool_size), vt::POOL_VERSION);

    isobus_app = std::make_unique<app::SprayerApp>(shared);
    if (hwd.can_started) {
        if (!isobus_app->start(0, pool_start, hwd.pool_size)) web::log("ERROR", "ISOBUS alkalmazás indítás hiba");
    }
    web::attach_isobus(isobus_app.get());
    if (wifi_ok) web::confirm_running_firmware();

    // --- vezérlési ciklus, 50 ms
    TickType_t wake = xTaskGetTickCount();
    float settings_save_timer = 0.0f;
    unsigned tick = 0;
    for (;;) {
        vTaskDelayUntil(&wake, pdMS_TO_TICKS(50));
        isobus_app->update(0.05f, flow_in.take(), wheel_in.take());
        {
            sprayer::Settings s_now;
            sprayer::Outputs o_now;
            {
                std::lock_guard<std::mutex> g(shared.lock);
                s_now = shared.core.settings();
                o_now = shared.core.outputs();
            }
            board_io.apply(s_now, o_now);
        }

        // mentések (beállítás: 2 s késleltetéssel, hogy a gyors egymás utáni módosítás egyszer íródjon)
        bool save_settings = false, save_persist = false;
        sprayer::Settings s_copy;
        sprayer::Persistent p_copy;
        {
            std::lock_guard<std::mutex> g(shared.lock);
            if (shared.core.settings_dirty) {
                settings_save_timer += 0.05f;
                if (settings_save_timer >= 2.0f) {
                    shared.core.settings_dirty = false;
                    settings_save_timer = 0.0f;
                    save_settings = true;
                    s_copy = shared.core.settings();
                }
            }
            if (shared.core.persistent_dirty) {
                shared.core.persistent_dirty = false;
                save_persist = true;
                p_copy = shared.core.persistent();
            }
            shared.core.tc_values_changed = false;
        }
        if (save_settings) {
            if (storage::save_settings(s_copy)) ++hwd.saves_settings;
            else web::log("ERROR", "Beállítások mentése sikertelen");
        }
        if (save_persist) {
            if (storage::save_persistent(p_copy)) ++hwd.saves_persistent;
            else web::log("ERROR", "Számlálók mentése sikertelen");
        }
        if (web::factory_reset_requested()) {
            board_io.all_off();
            storage::factory_reset();
            web::log("WARN", "Gyári beállítások visszaállítva, újraindítás");
            vTaskDelay(pdMS_TO_TICKS(500));
            esp_restart();
        }

        // diagnosztika másodpercenként
        if (++tick % 20 == 0) {
            twai_status_info_t st{};
            if (twai_get_status_info(&st) == ESP_OK) {
                hwd.can_state = twai_state_name(st.state);
                hwd.tec = st.tx_error_counter;
                hwd.rec = st.rx_error_counter;
                hwd.bus_errors = st.bus_error_count;
                hwd.tx_failed = st.tx_failed_count;
                hwd.rx_missed = st.rx_missed_count;
            }
            hwd.flow_pulses_total = flow_in.total();
            hwd.wheel_pulses_total = wheel_in.total();
            hwd.free_heap = heap_caps_get_free_size(MALLOC_CAP_8BIT);
            hwd.min_free_heap = heap_caps_get_minimum_free_size(MALLOC_CAP_8BIT);
            hwd.io = board_io.diag();
            web::update_hw(hwd);
        }
    }
}
