#pragma once
// Wi-Fi hozzáférési pont (AP) + webes kezelőfelület + OTA + eseménynapló.
#include "sprayer_app.hpp"

#include "board_io.hpp"

#include <cstdint>
#include <string>

namespace web {

struct HwDiag {
    bool can_started = false;
    const char *can_state = "NOT_STARTED";
    unsigned tec = 0, rec = 0;
    std::uint32_t bus_errors = 0, tx_failed = 0, rx_missed = 0;
    std::uint32_t flow_pulses_total = 0, wheel_pulses_total = 0;
    std::uint32_t pool_size = 0;
    std::uint32_t free_heap = 0, min_free_heap = 0;
    std::uint32_t saves_settings = 0, saves_persistent = 0;
    hw::IoDiag io;
};

void init_log();
void log(const char *severity, const char *format, ...);
bool start(app::Shared *shared, app::SprayerApp *isobus_app, const char *wifi_password);
void attach_isobus(app::SprayerApp *isobus_app);
void update_hw(const HwDiag &d);
/// A beágyazott VT object pool (/api/pool – a Windows-program ezt rajzolja ki).
void set_pool(const std::uint8_t *pool, std::uint32_t size);
/// AgOpenGPS / Ethernet diagnosztika JSON-ja az /api/state-hez.
void set_aog_json_provider(std::string (*fn)());
void confirm_running_firmware();
/// a web felületről kért gyári visszaállítás / újraindítás jelzése a fő ciklusnak
bool factory_reset_requested();

} // namespace web
