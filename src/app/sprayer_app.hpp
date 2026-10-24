#pragma once
// ISOBUS alkalmazásréteg: összeköti a vezérlőmagot (sprayer::Sprayer) a VT-vel (kezelőfelület),
// a Task Controllerrel (TC-BAS/SEC/GEO) és az ISOBUS sebességüzenetekkel.
// Hordozható: ESP32-n (TWAI) és PC-n (virtuális CAN, szimuláció) is ugyanez a kód fut.
#include "sprayer/sprayer.hpp"

#include <cstdint>
#include <memory>
#include <mutex>
#include <string>

namespace isobus {
class InternalControlFunction;
class PartneredControlFunction;
class VirtualTerminalClient;
class TaskControllerClient;
class DeviceDescriptorObjectPool;
class SpeedMessagesInterface;
class NMEA2000MessageInterface;
class NAME;
} // namespace isobus

namespace app {

/// A vezérlőmag és zárja: minden szál (vezérlés, VT események, web) ezen keresztül éri el.
struct Shared {
    std::mutex lock;
    sprayer::Sprayer core;
};

/// Pillanatkép a kijelzéshez (zár nélkül dolgozható fel).
struct Snapshot {
    sprayer::Status st;
    sprayer::Settings set;
    sprayer::Persistent per;
    sprayer::Outputs out;
};

struct IsobusDiag {
    bool address_claimed = false;
    int address = -1;
    bool vt_found = false;
    bool vt_connected = false;
    unsigned vt_width = 0, vt_height = 0;
    unsigned vt_softkey_w = 0, vt_softkey_h = 0;
    unsigned vt_phys_keys = 0, vt_virt_keys = 0;
    int vt_version = 0;
    bool tc_found = false;
    bool tc_connected = false;
    unsigned ddop_uploads = 0;
    unsigned vt_cmd_sent = 0, vt_cmd_failed = 0;
    std::string page = "-";
};

class VtUi;
class TcLink;

class SprayerApp {
public:
    explicit SprayerApp(Shared &shared);
    ~SprayerApp();

    /// Indítás a CAN hardver elindítása után.
    /// @param pool  a beágyazott object pool (élettartama végig érvényes kell legyen)
    bool start(std::uint8_t can_channel, const std::uint8_t *pool, std::uint32_t pool_size);

    /// Vezérlési ciklus (pl. 50 ms). Bemenet: a hardver impulzusai. Zárolja a magot.
    void update(float dt_s, const sprayer::PulseSample &flow, const sprayer::PulseSample &wheel);

    IsobusDiag diag() const;

private:
    sprayer::IsobusSpeeds read_speeds();

    Shared &shared_;
    std::shared_ptr<isobus::InternalControlFunction> ecu_;
    std::shared_ptr<isobus::PartneredControlFunction> vt_partner_;
    std::shared_ptr<isobus::PartneredControlFunction> tc_partner_;
    std::shared_ptr<isobus::VirtualTerminalClient> vt_;
    std::unique_ptr<VtUi> ui_;
    std::unique_ptr<TcLink> tc_;
    std::unique_ptr<isobus::SpeedMessagesInterface> speed_;
    std::unique_ptr<isobus::NMEA2000MessageInterface> nmea_;
    float ui_timer_ = 0.0f;
    bool started_ = false;
};

} // namespace app
