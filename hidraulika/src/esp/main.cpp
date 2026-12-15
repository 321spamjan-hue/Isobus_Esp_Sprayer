// Hidraulikamodul – Waveshare ESP32-S3-ETH-8DI-8RO-C
//
// 1. lépés: önálló működés. A gép hidraulikájának sémája a modul webes felületén állítható be
// (http://192.168.4.1, Wi-Fi: HIDRAULIKA-xxxx), a funkciók ott nyomva tartással kezelhetők; a sebesség a
// traktor ISOBUS-üzeneteiből jön (csak hallgatás). A permetezővezérlő (VT, AUX-N) a következő lépésben kapcsolódik.
#include "app.hpp"
#include "board.hpp"
#include "can_bus.hpp"
#include "io.hpp"
#include "storage.hpp"
#include "web.hpp"

#include "esp_log.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"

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
    }
    web::log("INFO", "Hidraulika beállítás mentve");
    return true;
}

} // namespace app

namespace {

void control_task(void *) {
    esp_task_wdt_add(nullptr);
    TickType_t last = xTaskGetTickCount();
    bool fault_prev = false;
    std::uint32_t beep_until = 0;
    auto &s = app::shared();
    for (;;) {
        vTaskDelayUntil(&last, pdMS_TO_TICKS(10));
        esp_task_wdt_reset();
        const std::uint32_t now = app::now_ms();
        const std::uint8_t di = io::read_inputs();
        float kmh = 0.0f;
        const bool speed_ok = can_bus::speed(kmh, now);
        std::uint16_t out = 0;
        bool guard = false, ext = false, fault = false;
        {
            std::lock_guard<std::mutex> g(s.lock);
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
        }
        if (fault && !fault_prev) beep_until = now + 300;
        fault_prev = fault;
        io::write_outputs(out, ext, now);
        // őrrelé: csak ha a relépanel valóban a kért állapotot kapta
        io::guard(guard && io::diag().relay_ok);
        io::buzzer(static_cast<std::int32_t>(beep_until - now) > 0);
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
    app::shared().ctl.configure(cfg);
    web::log("INFO", "Hidraulika: %s", cfg.enabled ? "bekapcsolva" : "nincs beállítva");

    can_bus::start();
    std::string pass;
    if (!storage::load_text("wifi", pass) || pass.size() < 8) pass = "12345678";
    if (!web::start(pass)) web::log("ERROR", "Wi-Fi / webszerver indítási hiba");

    xTaskCreatePinnedToCore(control_task, "hydro", 4096, nullptr, 10, nullptr, 1);
    vTaskDelay(pdMS_TO_TICKS(5000));
    web::confirm_running_firmware();
}
