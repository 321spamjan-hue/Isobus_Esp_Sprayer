// Hidraulikamodul – Waveshare ESP32-S3-ETH-8DI-8RO-C
//
// A gép hidraulikájának sémája a modul webes felületén állítható be (http://192.168.4.1, Wi-Fi:
// HIDRAULIKA-xxxx), a funkciók ott és a permetezővezérlőről (ISOBUS) kezelhetők nyomva tartással. A sebesség
// a traktor ISOBUS-üzeneteiből jön.
#include "app.hpp"
#include "board.hpp"
#include "io.hpp"
#include "module_link.hpp"
#include "storage.hpp"
#include "web.hpp"

#include "isobus/hardware_integration/can_hardware_interface.hpp"
#include "isobus/hardware_integration/twai_plugin.hpp"
#include "isobus/utility/system_timing.hpp"

#include "driver/twai.h"
#include "esp_log.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

#include <atomic>
#include <memory>

#ifndef HYDRO_MANUFACTURER_CODE
#define HYDRO_MANUFACTURER_CODE 0   // a permetezővezérlővel azonos kell legyen (SPRAYER_MANUFACTURER_CODE)
#endif

namespace {
std::unique_ptr<hydro::ModuleLink> bus;
std::atomic<bool> can_started{false};
} // namespace

namespace app {

Shared &shared() {
    static Shared s;
    return s;
}

std::uint32_t now_ms() { return static_cast<std::uint32_t>(esp_timer_get_time() / 1000); }

bool apply_config(const std::string &text, std::vector<std::string> &errors) {
    const hydro::Config c = hydro::config_from_text(text);
    errors = hydro::validate(c);
    if (!errors.empty()) return false;
    auto &s = shared();
    {
        std::lock_guard<std::mutex> g(s.lock);
        if (s.ctl.outputs() != 0) {
            errors.emplace_back("Mentés előtt állítsd le a mozgást");
            return false;
        }
    }
    if (!storage::save_text("cfg", hydro::config_to_text(c))) {
        errors.emplace_back("Mentési hiba (NVS)");
        return false;
    }
    {
        std::lock_guard<std::mutex> g(s.lock);
        s.ctl.configure(c);
        s.applier = hydro::link::CommandApplier{};
        s.cfg_ver = hydro::config_version(c);
    }
    web::log("INFO", "Hidraulika beállítás mentve");
    return true;
}

BusDiag bus_diag() {
    BusDiag d;
    d.started = can_started;
    if (d.started) {
        twai_status_info_t st{};
        if (twai_get_status_info(&st) == ESP_OK) {
            switch (st.state) {
            case TWAI_STATE_RUNNING: d.state = "működik"; break;
            case TWAI_STATE_BUS_OFF: d.state = "BUS OFF"; break;
            case TWAI_STATE_RECOVERING: d.state = "helyreáll"; break;
            default: d.state = "leállítva"; break;
            }
        }
    }
    if (bus) {
        d.address = bus->address();
        d.controller = bus->controller_seen(isobus::SystemTiming::get_timestamp_ms());
        d.commands = bus->commands_received();
    }
    return d;
}

} // namespace app

namespace {

void control_task(void *) {
    esp_task_wdt_add(nullptr);
    TickType_t last = xTaskGetTickCount();
    bool fault_prev = false, ctrl_prev = false;
    std::uint32_t beep_until = 0;
    auto &s = app::shared();
    for (;;) {
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
        esp_task_wdt_reset();
        const std::uint32_t now = app::now_ms();
        const std::uint32_t bus_now = isobus::SystemTiming::get_timestamp_ms();
        const std::uint8_t di = io::read_inputs();
        float kmh = 0.0f;
        const bool speed_ok = bus && bus->speed(kmh);
        const bool ctrl = bus && bus->controller_seen(bus_now);
        if (ctrl != ctrl_prev) web::log(ctrl ? "INFO" : "WARN", "Permetezővezérlő %s", ctrl ? "csatlakozott" : "nem válaszol");
        ctrl_prev = ctrl;
        std::uint16_t out = 0;
        bool guard = false, ext = false, fault = false;
        hydro::link::ModuleState ms;
        hydro::Config cfg;
        std::uint8_t ver = 0;
        {
            std::lock_guard<std::mutex> g(s.lock);
            if (!ctrl) s.applier.link_lost(s.ctl);   // amit a vezérlő nyomott, az elenged
            s.in.di_raw = di;
            s.in.speed_valid = speed_ok;
            s.in.speed_kmh = kmh;
            s.ctl.tick(now, s.in);
            out = s.ctl.outputs();
            guard = s.ctl.guard();
            ext = s.ctl.config().ext_relays != 0;
            for (int f = 0; f < hydro::FUNC_COUNT; ++f) {
                if (!s.ctl.state(f).fault) continue;
                if (!fault_prev)
                    web::log("ERROR", "%s: nem érte el a végállást a megadott időn belül",
                             hydro::func_name(s.ctl.config(), f).c_str());
                fault = true;
            }
            ms = hydro::link::state_of(s.ctl, speed_ok, io::diag().relay_ok, ctrl, s.cfg_ver);
            cfg = s.ctl.config();
            ver = s.cfg_ver;
        }
        if (fault && !fault_prev) beep_until = now + 300;
        fault_prev = fault;
        io::write_outputs(out, ext, now);
        // őrrelé: csak ha a relépanel valóban a kért állapotot kapta
        io::guard(guard && io::diag().relay_ok);
        io::buzzer(static_cast<std::int32_t>(beep_until - now) > 0);
        if (bus) bus->update(bus_now, ms, cfg, ver);
    }
}

} // namespace

extern "C" void app_main() {
    web::init_log();
    if (!storage::init()) web::log("ERROR", "NVS indítási hiba");
    // a relék a lehető leghamarabb elengednek
    io::init();

    std::string text;
    hydro::Config cfg = hydro::default_config();
    if (storage::load_text("cfg", text)) {
        cfg = hydro::config_from_text(text);
        const auto errors = hydro::validate(cfg);
        if (!errors.empty()) {
            web::log("ERROR", "A mentett beállítás hibás (%s) – a hidraulika kikapcsolva", errors.front().c_str());
            cfg.enabled = 0;
        }
    }
    {
        auto &s = app::shared();
        std::lock_guard<std::mutex> g(s.lock);
        s.ctl.configure(cfg);
        s.cfg_ver = hydro::config_version(cfg);
    }
    web::log("INFO", "Hidraulika: %s", cfg.enabled ? "bekapcsolva" : "nincs beállítva");

    // --- CAN (250 kbit/s ISOBUS), AgIsoStack++
    twai_general_config_t general = TWAI_GENERAL_CONFIG_DEFAULT(
        static_cast<gpio_num_t>(board::CAN_TX_GPIO), static_cast<gpio_num_t>(board::CAN_RX_GPIO), TWAI_MODE_NORMAL);
    general.rx_queue_len = 64;
    general.tx_queue_len = 32;
    twai_timing_config_t timing = TWAI_TIMING_CONFIG_250KBITS();
    twai_filter_config_t filter = TWAI_FILTER_CONFIG_ACCEPT_ALL();
    auto driver = std::make_shared<isobus::TWAIPlugin>(&general, &timing, &filter);
    isobus::CANHardwareInterface::set_number_of_can_channels(1);
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(0, driver);
    can_started = isobus::CANHardwareInterface::start() && driver->get_is_valid();
    web::log(can_started ? "INFO" : "ERROR", "CAN (TX GPIO%d, RX GPIO%d): %s", board::CAN_TX_GPIO, board::CAN_RX_GPIO,
             can_started ? "fut" : "NEM indult");
    if (can_started) {
        auto link = std::make_unique<hydro::ModuleLink>();
        link->on_command = [](const hydro::link::Command &c, std::uint32_t) {
            auto &s = app::shared();
            std::lock_guard<std::mutex> g(s.lock);
            s.applier.apply(s.ctl, c, app::now_ms());
        };
        hydro::ModuleLink::Options o;
        o.manufacturer_code = HYDRO_MANUFACTURER_CODE;
        if (link->start(o)) bus = std::move(link);
        else web::log("ERROR", "ISOBUS: a modul címének létrehozása sikertelen");
    }

    std::string pass;
    if (!storage::load_text("wifi", pass) || pass.size() < 8) pass = "12345678";
    if (!web::start(pass)) web::log("ERROR", "Wi-Fi / webszerver indítási hiba");

    xTaskCreatePinnedToCore(control_task, "hydro", 6144, nullptr, 10, nullptr, 1);
    vTaskDelay(pdMS_TO_TICKS(5000));
    web::confirm_running_firmware();
}
