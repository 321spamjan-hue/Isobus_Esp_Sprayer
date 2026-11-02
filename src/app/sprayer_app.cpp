#include "sprayer_app.hpp"

#include <cstring>
#include <vector>

#include "pool_scaler.hpp"
#include "tc_link.hpp"
#include "vt_ui.hpp"

#include "sprayer/vt_ids.hpp"

#include "isobus/isobus/can_NAME.hpp"
#include "isobus/isobus/can_NAME_filter.hpp"
#include "isobus/isobus/can_network_manager.hpp"
#include "isobus/isobus/can_partnered_control_function.hpp"
#include "isobus/isobus/isobus_speed_distance_messages.hpp"
#include "isobus/isobus/isobus_virtual_terminal_client.hpp"
#include "isobus/isobus/nmea2000_message_interface.hpp"
#include "isobus/utility/system_timing.hpp"

namespace app {

#ifndef SPRAYER_IDENTITY_NUMBER
#define SPRAYER_IDENTITY_NUMBER 0x1A5E1
#endif
// Gyártókód 0: kizárólag fejlesztési/kísérleti célra (a vetőgép-monitorral a Müller terminál elfogadta).
#ifndef SPRAYER_MANUFACTURER_CODE
#define SPRAYER_MANUFACTURER_CODE 0
#endif

namespace {
// A pool feltöltése darabokban: minden darabot a flash-ben lévő poolból másolunk, és közben a terminál
// maszk- és softkey-méretére méretezzük (pool_scaler). Teljes másolat nincs (PSRAM nélküli panelen
// a ~150 kB nem férne el). A könyvtár saját méretezése a softkey-képeket a maszk arányában nagyítja,
// ami nem négyzetes / eltérő arányú softkey-knél (pl. Dammann HD12 / Touch1200) kilógó ikonokat ad.
struct PoolSource {
    const std::uint8_t *pool = nullptr;
    std::uint32_t size = 0;
    ScaleTarget target;
};
PoolSource g_pool;

bool pool_chunk(std::uint32_t, std::uint32_t offset, std::uint32_t n, std::uint8_t *buf, void *parent) {
    if (!g_pool.pool) return false;
    if (offset == 0) {
        ScaleTarget t;
        if (auto *vt = static_cast<isobus::VirtualTerminalClient *>(parent)) {
            t.mask_px = vt->get_number_x_pixels();
            t.key_w = vt->get_softkey_x_axis_pixels();
            t.key_h = vt->get_softkey_y_axis_pixels();
            // a támogatott fontok bitmaszkja (a hívás olcsó, de darabonként sokszor kellene)
            std::uint16_t fonts = 0;
            for (std::uint8_t c = 0; c < 15; ++c)
                if (vt->get_font_size_supported(static_cast<isobus::VirtualTerminalClient::FontSize>(c)))
                    fonts |= static_cast<std::uint16_t>(1u << c);
            t.font_supported = [fonts](std::uint8_t c) { return c < 15 && ((fonts >> c) & 1u); };
        }
        g_pool.target = t;
    }
    return scale_chunk(g_pool.pool, g_pool.size, g_pool.target, offset, n, buf);
}
} // namespace

SprayerApp::SprayerApp(Shared &shared) : shared_(shared) {}
SprayerApp::~SprayerApp() = default;

bool SprayerApp::start(std::uint8_t can_channel, const std::uint8_t *pool, std::uint32_t pool_size) {
    int ecu_instance = 0;
    {
        std::lock_guard<std::mutex> g(shared_.lock);
        ecu_instance = shared_.core.settings().ecu_instance;
    }
    isobus::NAME name(0);
    name.set_arbitrary_address_capable(true);
    name.set_industry_group(2);   // mezőgazdasági
    name.set_device_class(6);     // permetezők
    name.set_function_code(static_cast<std::uint8_t>(isobus::NAME::Function::RateControl));
    name.set_identity_number(SPRAYER_IDENTITY_NUMBER + static_cast<unsigned>(ecu_instance));
    name.set_ecu_instance(static_cast<std::uint8_t>(ecu_instance));
    name.set_function_instance(0);
    name.set_device_class_instance(0);
    name.set_manufacturer_code(SPRAYER_MANUFACTURER_CODE);

    ecu_ = isobus::CANNetworkManager::CANNetwork.create_internal_control_function(name, can_channel);
    const std::vector<isobus::NAMEFilter> vt_filter = {
        isobus::NAMEFilter(isobus::NAME::NAMEParameters::FunctionCode,
                           static_cast<std::uint8_t>(isobus::NAME::Function::VirtualTerminal))};
    const std::vector<isobus::NAMEFilter> tc_filter = {
        isobus::NAMEFilter(isobus::NAME::NAMEParameters::FunctionCode,
                           static_cast<std::uint8_t>(isobus::NAME::Function::TaskController)),
        isobus::NAMEFilter(isobus::NAME::NAMEParameters::FunctionInstance, 0)};
    vt_partner_ = isobus::CANNetworkManager::CANNetwork.create_partnered_control_function(can_channel, vt_filter);
    tc_partner_ = isobus::CANNetworkManager::CANNetwork.create_partnered_control_function(can_channel, tc_filter);
    if (!ecu_ || !vt_partner_ || !tc_partner_ || !pool || pool_size < 256) return false;

    vt_ = std::make_shared<isobus::VirtualTerminalClient>(vt_partner_, ecu_);
    g_pool.pool = pool;
    g_pool.size = pool_size;
    g_pool.target = ScaleTarget{};
    // saját méretezés feltöltés közben (lásd pool_chunk)
    vt_->register_object_pool_data_chunk_callback(0, pool_size, &pool_chunk, vt::POOL_VERSION);
    ui_ = std::make_unique<VtUi>(shared_, vt_);
    vt_->initialize(true);

    tc_ = std::make_unique<TcLink>(shared_, tc_partner_, ecu_);

    // sebesség: csak figyelünk (nem küldünk sebességüzenetet)
    speed_ = std::make_unique<isobus::SpeedMessagesInterface>(nullptr);
    speed_->initialize();
    nmea_ = std::make_unique<isobus::NMEA2000MessageInterface>(nullptr, false, false, false, false, false, false, false);
    nmea_->initialize();
    started_ = true;
    return true;
}

sprayer::IsobusSpeeds SprayerApp::read_speeds() {
    sprayer::IsobusSpeeds r;
    if (!speed_) return r;
    const std::uint32_t now = isobus::SystemTiming::get_timestamp_ms();
    auto age = [now](std::uint32_t ts) { return now >= ts ? now - ts : 0u; };
    if (speed_->get_number_received_ground_based_speed_sources() > 0) {
        auto m = speed_->get_received_ground_based_speed(0);
        if (m) r.ground = {true, m->get_machine_speed() * 0.0036f, age(m->get_timestamp_ms())};
    }
    if (speed_->get_number_received_wheel_based_speed_sources() > 0) {
        auto m = speed_->get_received_wheel_based_speed(0);
        if (m) r.wheel = {true, m->get_machine_speed() * 0.0036f, age(m->get_timestamp_ms())};
    }
    if (speed_->get_number_received_machine_selected_speed_sources() > 0) {
        auto m = speed_->get_received_machine_selected_speed(0);
        if (m) r.machine = {true, m->get_machine_speed() * 0.0036f, age(m->get_timestamp_ms())};
    }
    if (nmea_ && nmea_->get_number_received_course_speed_over_ground_message_sources() > 0) {
        auto m = nmea_->get_received_course_speed_over_ground_message(0);
        if (m) r.nmea = {true, m->get_speed_over_ground() * 3.6f, age(m->get_timestamp())};
    }
    return r;
}

void SprayerApp::update(float dt_s, const sprayer::PulseSample &flow, const sprayer::PulseSample &wheel) {
    if (speed_) speed_->update();
    sprayer::TickInputs in;
    in.dt_s = dt_s;
    in.flow = flow;
    in.wheel = wheel;
    in.isobus = read_speeds();
    in.tc_connected = tc_ && tc_->connected();
    Snapshot snap;
    {
        std::lock_guard<std::mutex> g(shared_.lock);
        shared_.core.tick(in);
        snap.st = shared_.core.status();
        snap.set = shared_.core.settings();
        snap.per = shared_.core.persistent();
        snap.out = shared_.core.outputs();
    }
    if (!started_) return;
    if (tc_) tc_->update(snap);
    ui_timer_ += dt_s;
    if (ui_timer_ >= 0.2f) {
        ui_timer_ = 0.0f;
        ui_->update(snap);
    }
}

IsobusDiag SprayerApp::diag() const {
    IsobusDiag d;
    if (ecu_) {
        d.address_claimed = ecu_->get_address_valid();
        d.address = d.address_claimed ? ecu_->get_address() : -1;
    }
    d.vt_found = vt_partner_ && vt_partner_->get_address_valid();
    d.tc_found = tc_partner_ && tc_partner_->get_address_valid();
    if (vt_) {
        d.vt_connected = vt_->get_is_connected();
        if (d.vt_connected) {
            d.vt_width = vt_->get_number_x_pixels();
            d.vt_height = vt_->get_number_y_pixels();
            d.vt_softkey_w = vt_->get_softkey_x_axis_pixels();
            d.vt_softkey_h = vt_->get_softkey_y_axis_pixels();
            d.vt_phys_keys = vt_->get_number_physical_softkeys();
            d.vt_virt_keys = vt_->get_number_virtual_softkeys();
            d.vt_version = static_cast<int>(vt_->get_connected_vt_version());
        }
    }
    if (ui_) {
        d.vt_cmd_sent = ui_->sent();
        d.vt_cmd_failed = ui_->failed();
        d.page = ui_->page_name();
    }
    if (tc_) {
        d.tc_connected = tc_->connected();
        d.ddop_uploads = tc_->uploads();
    }
    return d;
}

} // namespace app
