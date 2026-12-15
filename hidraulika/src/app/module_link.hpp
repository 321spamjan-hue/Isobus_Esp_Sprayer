#pragma once
// A hidraulikamodul ISOBUS-oldala (AgIsoStack++): saját cím, sebesség a traktortól, parancsok a
// permetezővezérlőtől, állapot és funkciólista küldése. Platformfüggetlen (ESP32 és PC-s szimuláció).
#include "hydro/link.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>

namespace isobus {
class InternalControlFunction;
class SpeedMessagesInterface;
class CANMessage;
} // namespace isobus

namespace hydro {

class ModuleLink {
public:
    /// a permetezővezérlővel azonos gyártókód kell (így ismerik fel egymást)
    struct Options {
        std::uint8_t can_channel = 0;
        std::uint16_t manufacturer_code = 0;
        std::uint32_t identity_number = 0x1A6E1;
        std::uint8_t ecu_instance = 0;
        std::uint8_t preferred_address = 0x8C;
    };
    ModuleLink();
    ~ModuleLink();
    bool start(const Options &o);

    /// új parancskeret a vezérlőtől (a hálózati szálból hívódik!)
    std::function<void(const link::Command &, std::uint32_t now_ms)> on_command;

    /// ciklikusan (10–50 ms): állapot 100 ms-onként, funkciólista kérésre / változáskor
    void update(std::uint32_t now_ms, const link::ModuleState &st, const Config &cfg, std::uint8_t cfg_ver);

    bool speed(float &kmh) const;   ///< sebesség a traktortól (gép által választott > föld > kerék)
    bool address_claimed() const;
    int address() const;
    bool controller_seen(std::uint32_t now_ms) const;   ///< 1 s-on belül jött parancs a vezérlőtől
    std::uint32_t commands_received() const { return rx_count_; }

private:
    static void rx(const isobus::CANMessage &m, void *self);
    void send(const link::Frame &f);

    std::shared_ptr<isobus::InternalControlFunction> ecu_;
    std::unique_ptr<isobus::SpeedMessagesInterface> speed_;
    std::uint16_t manufacturer_ = 0;
    mutable std::mutex lock_;
    bool want_list_ = false;
    std::uint32_t last_cmd_ms_ = 0;
    bool cmd_once_ = false;
    std::uint32_t rx_count_ = 0;
    std::uint32_t last_state_ms_ = 0;
    std::uint8_t seq_ = 0;
    int list_sent_ver_ = -1;
    int list_repeats_ = 0;
    std::uint32_t list_ms_ = 0;
    bool started_ = false;
};

/// a beállítás „verziója”: a szövegéből képzett 8 bites ellenőrzőösszeg (újraindítás után is ugyanaz)
std::uint8_t config_version(const Config &c);

} // namespace hydro
