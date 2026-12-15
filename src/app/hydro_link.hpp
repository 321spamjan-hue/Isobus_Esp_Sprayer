#pragma once
// Kapcsolat a hidraulikamodullal (Waveshare) az ISOBUS-on – a permetezővezérlő oldala.
// A web (és később a VT, AUX-N) nyomva tartott parancsait gyűjti, 100 ms-onként elküldi, és tárolja a
// modul állapotát / funkciólistáját.
#include "hydro/link.hpp"

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

namespace isobus {
class InternalControlFunction;
class CANMessage;
} // namespace isobus

namespace app {

/// a modul állapota egy pillanatképben (a VT kezelőfelülethez)
struct HydroView {
    bool link = false;   ///< 1 s-on belül jött állapot a modultól
    bool list = false;   ///< a funkciólista teljes
    bool seen = false;   ///< indulás óta volt már kapcsolat
    hydro::Config cfg;   ///< a funkciólistából (nevek, vezérlés, végállás van-e, nyitási változat)
    hydro::link::ModuleState st;
};

class HydroLink {
public:
    explicit HydroLink(std::shared_ptr<isobus::InternalControlFunction> ecu, std::uint16_t manufacturer_code);
    ~HydroLink();
    void update(std::uint32_t now_ms);   ///< ciklikusan (≤ 50 ms)
    void hold(int cmd, int dir);
    void release(int cmd, int dir);
    void stop();
    std::string json() const;
    bool connected() const;
    HydroView view() const;

private:
    static void rx(const isobus::CANMessage &m, void *self);
    std::shared_ptr<isobus::InternalControlFunction> ecu_;
    std::uint16_t manufacturer_;
    mutable std::mutex lock_;
    hydro::link::Client client_;
    int module_address_ = -1;
};

} // namespace app
