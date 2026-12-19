#pragma once
// ISOBUS alkalmazásréteg: összeköti a vezérlőmagot (sprayer::Sprayer) a VT-vel (kezelőfelület),
// a Task Controllerrel (TC-BAS/SEC/GEO) és az ISOBUS sebességüzenetekkel.
// Hordozható: ESP32-n (TWAI) és PC-n (virtuális CAN, szimuláció) is ugyanez a kód fut.
#include "sprayer/sprayer.hpp"

#include <cstdint>
#include <functional>
#include <memory>
#include <mutex>
#include <string>
#include <vector>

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
class AuxVtClient;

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

/// A hardverréteg bemenetei ciklusonként.
struct HwInputs {
    sprayer::PulseSample flow;
    sprayer::PulseSample wheel;
    bool pressure_valid = false;
    float pressure_v = 0.0f;
    sprayer::AogInput aog;
    sprayer::IsobusSpeedValue aog_speed;
    sprayer::HwStatus hw;
    bool work_input = false;     ///< van munkakapcsoló-bemenet
    bool work_level = false;     ///< zárt érintkező / aktív optó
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
    unsigned vt_key_pressed = 0, vt_key_held = 0, vt_key_released = 0;
    std::string page = "-";
};

class VtUi;
class TcLink;
class AuxN;
class VirtualScreen;
class HydroLink;

class SprayerApp {
public:
    explicit SprayerApp(Shared &shared);
    ~SprayerApp();

    /// Indítás a CAN hardver elindítása után.
    /// @param pool  a beágyazott object pool (élettartama végig érvényes kell legyen)
    bool start(std::uint8_t can_channel, const std::uint8_t *pool, std::uint32_t pool_size);

    /// Vezérlési ciklus (pl. 50 ms). Bemenet: a hardver jelei. Zárolja a magot.
    void update(float dt_s, const HwInputs &hw);

    IsobusDiag diag() const;

    /// AUX-N hozzárendelések tárolója (NVS blob).
    void set_aux_storage(std::function<std::vector<std::uint8_t>()> load,
                         std::function<bool(const std::vector<std::uint8_t> &)> save);
    std::string aux_json() const;
    /// AUX-N címke (Touch Joystick) kapcsoló-állapota egy funkcióhoz: AUXL_STATE_* (tesztelhető, tiszta függvény)
    static std::uint8_t aux_label_state(const sprayer::Status &st, std::uint16_t fn);

    /// Hidraulikamodul (ISOBUS): állapot JSON, nyomva tartás (100 ms-onként ismételni), felengedés, STOP
    std::string hydro_json() const;
    bool hydro_hold(const std::string &key, int dir, bool release);
    void hydro_stop();

    /// Virtuális terminál (Windows-program): a képernyő állapota JSON-ban és a kezelői események.
    std::string virtual_vt_json() const;
    /// kind: "key" | "button" | "num" | "aux"; act: 0 elengedve, 1 lenyomva, 2 tartva, 3 megszakítva
    bool virtual_vt_event(const std::string &kind, std::uint16_t id, std::uint8_t act, std::uint32_t value);

private:
    void update_aux_labels(const Snapshot &snap);
    sprayer::IsobusSpeeds read_speeds();

    Shared &shared_;
    std::shared_ptr<isobus::InternalControlFunction> ecu_;
    std::shared_ptr<isobus::PartneredControlFunction> vt_partner_;
    std::shared_ptr<isobus::PartneredControlFunction> tc_partner_;
    std::shared_ptr<app::AuxVtClient> vt_;
    std::unique_ptr<VtUi> ui_;
    std::unique_ptr<VtUi> vui_;            ///< a virtuális képernyő kezelőfelülete (Windows-program)
    VirtualScreen *vscreen_ = nullptr;
    std::unique_ptr<AuxN> aux_;
    std::unique_ptr<TcLink> tc_;
    std::unique_ptr<HydroLink> hydro_;
    std::unique_ptr<isobus::SpeedMessagesInterface> speed_;
    std::unique_ptr<isobus::NMEA2000MessageInterface> nmea_;
    float ui_timer_ = 0.0f;
    float vui_timer_ = 0.0f;
    bool started_ = false;
};

} // namespace app
