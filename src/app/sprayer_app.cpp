#include "sprayer_app.hpp"

#include <cstring>
#include <vector>

#include "aux_n.hpp"
#include "aux_label_protocol.h"
#include "aux_vt_client.hpp"
#include "hydro_link.hpp"
#include "pool_scaler.hpp"
#include "vt_sink.hpp"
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
            t.aux_objects = vt->get_connected_vt_version() != isobus::VirtualTerminalClient::VTVersion::Version2OrOlder;
        }
        g_pool.target = t;
    }
    return scale_chunk(g_pool.pool, g_pool.size, g_pool.target, offset, n, buf);
}
// AUX-N hozzárendelések betöltése / mentése (a VT kliens hívja, context = AuxN)
using AuxFn = isobus::VirtualTerminalClient::AssignedAuxiliaryFunction;
std::vector<AuxFn> aux_load(std::uint64_t name, std::uint16_t model, void *ctx) {
    std::vector<AuxFn> r;
    if (!ctx) return r;
    for (const auto &a : static_cast<AuxN *>(ctx)->load(name, model))
        r.emplace_back(a.function, a.input, static_cast<isobus::VirtualTerminalClient::AuxiliaryTypeTwoFunctionType>(a.type));
    return r;
}
void aux_store(std::uint64_t name, std::uint16_t model, const std::vector<AuxFn> &list, void *ctx) {
    if (!ctx) return;
    std::vector<AuxAssignment> v;
    for (const auto &a : list)
        v.push_back({a.functionObjectID, a.inputObjectID, static_cast<std::uint8_t>(a.functionType)});
    static_cast<AuxN *>(ctx)->store(name, model, v);
}
} // namespace

SprayerApp::SprayerApp(Shared &shared) : shared_(shared) {
    auto screen = std::make_unique<VirtualScreen>(vt::DM_MAIN);
    vscreen_ = screen.get();
    vui_ = std::make_unique<VtUi>(shared_, std::move(screen));
    // AUX gomb → az azonos softkey művelete a valódi VT felületen (ha még nincs, a virtuálison)
    aux_ = std::make_unique<AuxN>([this](std::uint16_t key, std::uint8_t act) {
        VtUi *ui = ui_ ? ui_.get() : vui_.get();
        if (ui) ui->on_softkey(key, act);
    });
}

SprayerApp::~SprayerApp() {
    // a VT kliens leállításkor még menthet AUX hozzárendelést (aux_ legyen még élő)
    if (vt_) vt_->terminate();
    if (ui_) ui_->set_hydro(nullptr);
    if (vui_) vui_->set_hydro(nullptr);
}

void SprayerApp::set_aux_storage(std::function<std::vector<std::uint8_t>()> load,
                                 std::function<bool(const std::vector<std::uint8_t> &)> save) {
    aux_->set_storage(std::move(load), std::move(save));
}

std::string SprayerApp::aux_json() const { return aux_->json(); }

std::string SprayerApp::hydro_json() const { return hydro_ ? hydro_->json() : std::string("{\"link\":false}"); }

bool SprayerApp::hydro_hold(const std::string &key, int dir, bool release) {
    if (!hydro_) return false;
    for (int c = 0; c < hydro::CMD_COUNT; ++c) {
        if (key != hydro::func_key(c)) continue;
        if (release) hydro_->release(c, dir);
        else hydro_->hold(c, dir);
        return true;
    }
    return false;
}

void SprayerApp::hydro_stop() {
    if (hydro_) hydro_->stop();
}

std::string SprayerApp::virtual_vt_json() const {
    if (!vscreen_) return "{}";
    vscreen_->touch();   // a virtuális képernyő csak akkor él (és foglal RAM-ot), ha valaki nézi
    return vscreen_->json(vt::POOL_VERSION);
}

bool SprayerApp::virtual_vt_event(const std::string &kind, std::uint16_t id, std::uint8_t act, std::uint32_t value) {
    if (!vui_) return false;
    if (vscreen_) vscreen_->touch();
    if (kind == "key") vui_->on_softkey(id, act);
    else if (kind == "button") vui_->on_button(id, act);
    else if (kind == "num") vui_->on_numeric(id, value);
    else if (kind == "aux") return aux_->on_input(id, static_cast<std::uint16_t>(value));   // AUX-N próba
    else return false;
    return true;
}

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

    vt_ = std::make_shared<app::AuxVtClient>(vt_partner_, ecu_);   // + aktív AUX hozzárendelések a joystick címkékhez
    g_pool.pool = pool;
    g_pool.size = pool_size;
    g_pool.target = ScaleTarget{};
    // saját méretezés feltöltés közben (lásd pool_chunk)
    vt_->register_object_pool_data_chunk_callback(0, pool_size, &pool_chunk, vt::POOL_VERSION);
    ui_ = std::make_unique<VtUi>(shared_, make_real_vt_sink(vt_));
    ui_->attach(*vt_);
    // AUX-N: a terminál AUX menüjében a joystick / gombdoboz gombjai a pool AUX funkcióihoz köthetők
    vt_->set_auxiliary_assignment_callbacks(&aux_load, &aux_store, aux_.get());
    vt_->set_auxiliary_functions_enabled(true);
    vt_->get_auxiliary_function_event_dispatcher().add_listener(
        [this](const isobus::VirtualTerminalClient::AuxiliaryFunctionEvent &e) {
            aux_->on_input(e.function.functionObjectID, e.value1);
        });
    vt_->get_auxiliary_assignment_failure_event_dispatcher().add_listener(
        [this](const isobus::VirtualTerminalClient::AuxiliaryAssignmentFailureEvent &e) {
            aux_->failed(static_cast<unsigned>(e.reason));
        });
    vt_->initialize(true);

    tc_ = std::make_unique<TcLink>(shared_, tc_partner_, ecu_);
    hydro_ = std::make_unique<HydroLink>(ecu_, SPRAYER_MANUFACTURER_CODE);
    ui_->set_hydro(hydro_.get());
    if (vui_) vui_->set_hydro(hydro_.get());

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

void SprayerApp::update(float dt_s, const HwInputs &hw) {
    if (speed_) speed_->update();
    sprayer::TickInputs in;
    in.dt_s = dt_s;
    in.flow = hw.flow;
    in.wheel = hw.wheel;
    in.isobus = read_speeds();
    in.isobus.aog = hw.aog_speed;
    in.aog = hw.aog;
    in.pressure_valid = hw.pressure_valid;
    in.pressure_v = hw.pressure_v;
    in.hw = hw.hw;
    in.work_input = hw.work_input;
    in.work_level = hw.work_level;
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
    vui_timer_ += dt_s;
    if (vui_ && vui_timer_ >= 0.2f) {
        vui_timer_ = 0.0f;
        vui_->update(snap);
    }
    if (!started_) return;
    update_aux_labels(snap);
    if (tc_) tc_->update(snap);
    if (hydro_) {
        ui_->hydro_tick();   // nyomva tartott hidraulikagombok (VT softkey, AUX-N)
        if (vui_) vui_->hydro_tick();
        hydro_->update(isobus::SystemTiming::get_timestamp_ms());
    }
    ui_timer_ += dt_s;
    if (ui_timer_ >= 0.2f) {
        ui_timer_ = 0.0f;
        ui_->update(snap);
    }
}

// AUX-N funkció címkék a Touch Joysticknak (protocol/aux_label_protocol.h): melyik gombján melyik funkciónk
// van, és a kapcsolók állapota. Broadcast, a joystick a saját címére szóló sorokat veszi.
std::uint8_t SprayerApp::aux_label_state(const sprayer::Status &st, std::uint16_t fn) {
    auto onoff = [](bool b) { return static_cast<std::uint8_t>(b ? AUXL_STATE_ON : AUXL_STATE_OFF); };
    if (fn >= vt::AUX_SEC1 && fn <= vt::AUX_SEC16) {
        const int i = fn - vt::AUX_SEC1;   // a gomb a kézi előválasztást kapcsolja (mint a VT szakaszgombja)
        return i < st.section_count ? onoff((st.section_manual >> i) & 1u) : AUXL_STATE_NONE;
    }
    switch (fn) {
    case vt::AUX_MASTER: return onoff(st.master);
    case vt::AUX_SEC_AUTO: return onoff(st.sec_auto);
    case vt::AUX_LIGHT: return onoff(st.light_on);
    case vt::AUX_MODE: return onoff(st.auto_mode);
    case vt::AUX_EDGE_L: return onoff(st.edge_on & 1u);
    case vt::AUX_EDGE_R: return onoff(st.edge_on & 2u);
    case vt::AUX_NOZ_AUTO: return onoff(st.noz_auto);
    default: return AUXL_STATE_NONE;
    }
}

void SprayerApp::update_aux_labels(const Snapshot &snap) {
    if (!ecu_ || !ecu_->get_address_valid()) return;
    const sprayer::Status &st = snap.st;
    aux_->label_tick(
        isobus::SystemTiming::get_timestamp_ms(), vt_->active_aux_assignments(),
        [](std::uint64_t name) -> std::uint8_t {
            for (const auto &cf : isobus::CANNetworkManager::CANNetwork.get_control_functions(false))
                if (cf && cf->get_address_valid() && cf->get_NAME().get_full_name() == name) return cf->get_address();
            return 0xFE;
        },
        [&st](std::uint16_t fn) { return aux_label_state(st, fn); },
        [this](const std::uint8_t *f) {
            return isobus::CANNetworkManager::CANNetwork.send_can_message(AUXL_PGN, f, AUXL_FRAME_LEN, ecu_, nullptr,
                                                                         isobus::CANIdentifier::CANPriority::PriorityDefault6);
        });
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
        d.vt_key_pressed = ui_->key_pressed();
        d.vt_key_held = ui_->key_held();
        d.vt_key_released = ui_->key_released();
        d.page = ui_->page_name();
    }
    if (tc_) {
        d.tc_connected = tc_->connected();
        d.ddop_uploads = tc_->uploads();
    }
    return d;
}

} // namespace app
