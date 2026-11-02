#include "tc_link.hpp"

#include "isobus/isobus/can_NAME.hpp"
#include "isobus/isobus/can_internal_control_function.hpp"
#include "isobus/isobus/can_partnered_control_function.hpp"
#include "isobus/isobus/isobus_device_descriptor_object_pool.hpp"
#include "isobus/isobus/isobus_standard_data_description_indices.hpp"
#include "isobus/isobus/isobus_task_controller_client.hpp"

#include <array>
#include <cmath>
#include <cstdio>

namespace app {
namespace {
using DDI = isobus::DataDescriptionIndex;
using PDO = isobus::task_controller_object::DeviceProcessDataObject;
using DEO = isobus::task_controller_object::DeviceElementObject;
constexpr std::uint16_t NUL = 0xFFFF;

// Elemszámok (process data címzés)
constexpr std::uint16_t EN_DEVICE = 0, EN_CONNECTOR = 1, EN_BOOM = 2, EN_BIN = 3, EN_SECTION0 = 4;

// Objektum azonosítók a DDOP-ban
enum : std::uint16_t {
    ID_DEVICE_EL = 100, ID_ACT_WORK, ID_REQ_DEFAULT, ID_TOTAL_TIME, ID_TOTAL_DIST,
    ID_CONNECTOR = 110, ID_CONN_X, ID_CONN_Y, ID_CONN_TYPE,
    ID_BOOM = 120, ID_BOOM_X, ID_BOOM_Y, ID_BOOM_Z, ID_WIDTH, ID_SET_WORK, ID_AREA, ID_SC_STATE, ID_TURN_ON,
    ID_TURN_OFF, ID_ACT_COND, ID_SET_COND,
    ID_BIN = 140, ID_TANK_CAP, ID_TANK_VOL, ID_LIFE_VOL, ID_RX_STATE, ID_SET_RATE, ID_ACT_RATE, ID_OPTYPE, ID_TOTAL_VOL,
    ID_SEC_EL = 200, ID_SEC_X = 220, ID_SEC_Y = 240, ID_SEC_W = 260,
    ID_VP_MM = 300, ID_VP_M, ID_VP_HA, ID_VP_L_ML, ID_VP_MIN, ID_VP_LHA, ID_VP_MS, ID_VP_L, ID_VP_KM,
};

constexpr std::uint8_t P_DEFAULT = static_cast<std::uint8_t>(PDO::PropertiesBit::MemberOfDefaultSet);
constexpr std::uint8_t P_SETTABLE = static_cast<std::uint8_t>(PDO::PropertiesBit::Settable);
constexpr std::uint8_t T_CHANGE = static_cast<std::uint8_t>(PDO::AvailableTriggerMethods::OnChange);
constexpr std::uint8_t T_TIME = static_cast<std::uint8_t>(PDO::AvailableTriggerMethods::TimeInterval);
constexpr std::uint8_t T_TOTAL = static_cast<std::uint8_t>(PDO::AvailableTriggerMethods::Total);
constexpr std::uint16_t d(DDI x) { return static_cast<std::uint16_t>(x); }

std::int32_t mm(float meters) { return static_cast<std::int32_t>(std::lround(meters * 1000.0f)); }
} // namespace

bool build_ddop(isobus::DeviceDescriptorObjectPool &p, const sprayer::Settings &s, std::uint64_t client_name) {
    p.clear();
    const int n = sprayer::section_count(s);
    const std::uint32_t hash = sprayer::ddop_relevant_hash(s);
    char label[8];
    std::snprintf(label, sizeof(label), "SP%05X", static_cast<unsigned>(hash & 0xFFFFFu));
    // magyar, tizedesvessző, 24 órás idő, metrikus mértékegységek
    const std::array<std::uint8_t, 7> loc = {'h', 'u', 0x00, 0x00, 0x00, 0x00, 0xFF};
    bool ok = p.add_device("Folyadekkijuttato ESP32", "0.1.0", "ESP32S3", label, loc, {}, client_name);

    // --- eszköz
    ok &= p.add_device_element("Permetezo", EN_DEVICE, 0, DEO::Type::Device, ID_DEVICE_EL);
    ok &= p.add_device_process_data("Munkaallapot", d(DDI::ActualWorkState), NUL, P_DEFAULT, T_CHANGE, ID_ACT_WORK);
    ok &= p.add_device_process_data("Alap PD keres", d(DDI::RequestDefaultProcessData), NUL, 0, T_TOTAL, ID_REQ_DEFAULT);
    ok &= p.add_device_process_data("Munkaido", d(DDI::EffectiveTotalTime), ID_VP_MIN, P_DEFAULT | P_SETTABLE, T_TOTAL,
                                    ID_TOTAL_TIME);
    ok &= p.add_device_process_data("Megtett ut", d(DDI::EffectiveTotalDistance), ID_VP_KM, P_DEFAULT | P_SETTABLE,
                                    T_TOTAL, ID_TOTAL_DIST);

    // --- geometria (ISO 11783-10: X előre +, Y jobbra +, minden eltolás a DRP-hez képest, mm)
    // Önjáró: DRP = a terminálban megadott referenciapont, első keret +X, hátsó keret -X.
    // Függesztett: DRP = hárompont. Vontatott: DRP = tengely, a vonópont előrébb van.
    std::int32_t conn_x = 0, boom_x = 0, conn_type = 3;
    switch (s.machine_type) {
    case 0: boom_x = mm(s.boom_x_m); conn_type = 9; break;   // önjáró, első keret
    case 1: boom_x = -mm(s.boom_x_m); conn_type = 9; break;  // önjáró, hátsó keret
    case 3: conn_x = mm(s.hitch_axle_m); boom_x = -mm(s.boom_x_m); conn_type = 1; break; // vontatott (vonórúd)
    default: boom_x = -mm(s.boom_x_m); conn_type = 3; break; // függesztett (hárompont)
    }
    const std::int32_t boom_y = mm(s.boom_y_m);
    ok &= p.add_device_element("Csatlakozo", EN_CONNECTOR, ID_DEVICE_EL, DEO::Type::Connector, ID_CONNECTOR);
    ok &= p.add_device_property("Csatl. X", conn_x, d(DDI::DeviceElementOffsetX), ID_VP_MM, ID_CONN_X);
    ok &= p.add_device_property("Csatl. Y", 0, d(DDI::DeviceElementOffsetY), ID_VP_MM, ID_CONN_Y);
    ok &= p.add_device_property("Csatl. tipus", conn_type, d(DDI::ConnectorType), NUL, ID_CONN_TYPE);

    // --- szórókeret
    ok &= p.add_device_element("Szorokeret", EN_BOOM, ID_DEVICE_EL, DEO::Type::Function, ID_BOOM);
    ok &= p.add_device_property("Keret X", boom_x, d(DDI::DeviceElementOffsetX), ID_VP_MM, ID_BOOM_X);
    ok &= p.add_device_property("Keret Y", boom_y, d(DDI::DeviceElementOffsetY), ID_VP_MM, ID_BOOM_Y);
    ok &= p.add_device_property("Keret Z", 0, d(DDI::DeviceElementOffsetZ), ID_VP_MM, ID_BOOM_Z);
    ok &= p.add_device_process_data("Munkaszelesseg", d(DDI::ActualWorkingWidth), ID_VP_M, P_DEFAULT, T_CHANGE, ID_WIDTH);
    ok &= p.add_device_process_data("Munkaallapot kert", d(DDI::SetpointWorkState), NUL, P_DEFAULT | P_SETTABLE,
                                    T_CHANGE, ID_SET_WORK);
    ok &= p.add_device_process_data("Terulet", d(DDI::TotalArea), ID_VP_HA, P_DEFAULT | P_SETTABLE, T_TOTAL, ID_AREA);
    if (s.tc_sec) {
        ok &= p.add_device_process_data("Szakaszvez. allapot", d(DDI::SectionControlState), NUL,
                                        P_DEFAULT | P_SETTABLE, T_CHANGE | T_TIME, ID_SC_STATE);
        ok &= p.add_device_property("Tehetetlenseg BE", s.delay_on_ms, d(DDI::SCSetpointTurnOnTime), ID_VP_MS, ID_TURN_ON);
        ok &= p.add_device_property("Tehetetlenseg KI", s.delay_off_ms, d(DDI::SCSetpointTurnOffTime), ID_VP_MS,
                                    ID_TURN_OFF);
    }
    ok &= p.add_device_process_data("Szakaszok 1-16", d(DDI::ActualCondensedWorkState1_16), NUL, P_DEFAULT, T_CHANGE,
                                    ID_ACT_COND);
    if (s.tc_sec) {
        ok &= p.add_device_process_data("Szakaszok kert 1-16", d(DDI::SetpointCondensedWorkState1_16), NUL,
                                        P_DEFAULT | P_SETTABLE, T_CHANGE, ID_SET_COND);
    }

    // --- termék / tartály
    ok &= p.add_device_element("Folyadek", EN_BIN, ID_BOOM, DEO::Type::Bin, ID_BIN);
    ok &= p.add_device_process_data("Tartalymeret", d(DDI::MaximumVolumeContent), ID_VP_L_ML, P_DEFAULT,
                                    T_CHANGE | T_TIME, ID_TANK_CAP);
    ok &= p.add_device_process_data("Tartalyszint", d(DDI::ActualVolumeContent), ID_VP_L_ML, P_DEFAULT | P_SETTABLE,
                                    T_CHANGE | T_TIME, ID_TANK_VOL);
    ok &= p.add_device_process_data("Kijuttatott", d(DDI::ApplicationTotalVolume_L), ID_VP_L, P_DEFAULT | P_SETTABLE,
                                    T_TOTAL, ID_TOTAL_VOL);
    ok &= p.add_device_process_data("Osszes kijuttatott", d(DDI::LifetimeApplicationTotalVolume), ID_VP_L, P_DEFAULT,
                                    T_TOTAL, ID_LIFE_VOL);
    if (s.tc_geo) {
        ok &= p.add_device_process_data("Terkep allapot", d(DDI::PrescriptionControlState), NUL,
                                        P_DEFAULT | P_SETTABLE, T_CHANGE | T_TIME, ID_RX_STATE);
    }
    ok &= p.add_device_process_data("Eloirt ertek", d(DDI::SetpointVolumePerAreaApplicationRate), ID_VP_LHA,
                                    P_DEFAULT | (s.tc_geo ? P_SETTABLE : 0), T_CHANGE, ID_SET_RATE);
    ok &= p.add_device_process_data("Tenyleges ertek", d(DDI::ActualVolumePerAreaApplicationRate), ID_VP_LHA,
                                    P_DEFAULT, T_CHANGE | T_TIME, ID_ACT_RATE);
    ok &= p.add_device_property("Muvelet", 3, d(DDI::ActualCulturalPractice), NUL, ID_OPTYPE); // 3 = permetezés

    // --- szakaszok (balról jobbra; Y a keret közepétől)
    float acc = 0.0f;
    for (int i = 0; i < n; ++i) {
        const float w = s.sec_w[i];
        const float center_y = s.boom_y_m - s.width_m / 2.0f + acc + w / 2.0f;
        acc += w;
        char name[16];
        std::snprintf(name, sizeof(name), "Szakasz %d", i + 1);
        ok &= p.add_device_element(name, static_cast<std::uint16_t>(EN_SECTION0 + i), ID_BOOM, DEO::Type::Section,
                                   static_cast<std::uint16_t>(ID_SEC_EL + i));
        // szakaszonkénti előre/hátra eltolás a keret vonalához képest (+ = menetirányban előre)
        ok &= p.add_device_property("X", boom_x + mm(s.sec_x[i]), d(DDI::DeviceElementOffsetX), ID_VP_MM,
                                    static_cast<std::uint16_t>(ID_SEC_X + i));
        ok &= p.add_device_property("Y", mm(center_y), d(DDI::DeviceElementOffsetY), ID_VP_MM,
                                    static_cast<std::uint16_t>(ID_SEC_Y + i));
        ok &= p.add_device_property("Szelesseg", mm(w), d(DDI::ActualWorkingWidth), ID_VP_M,
                                    static_cast<std::uint16_t>(ID_SEC_W + i));
    }

    // --- megjelenítések
    ok &= p.add_device_value_presentation("mm", 0, 1.0f, 0, ID_VP_MM);
    ok &= p.add_device_value_presentation("m", 0, 0.001f, 2, ID_VP_M);
    ok &= p.add_device_value_presentation("ha", 0, 0.0001f, 2, ID_VP_HA);
    ok &= p.add_device_value_presentation("l", 0, 0.001f, 0, ID_VP_L_ML);
    ok &= p.add_device_value_presentation("perc", 0, 1.0f / 60.0f, 0, ID_VP_MIN);
    ok &= p.add_device_value_presentation("l/ha", 0, 0.01f, 0, ID_VP_LHA);
    ok &= p.add_device_value_presentation("ms", 0, 1.0f, 0, ID_VP_MS);
    ok &= p.add_device_value_presentation("l", 0, 1.0f, 0, ID_VP_L);
    ok &= p.add_device_value_presentation("km", 0, 0.000001f, 2, ID_VP_KM);
    if (!ok) return false;

    // --- hierarchia
    auto el = [&p](std::uint16_t id) { return std::static_pointer_cast<DEO>(p.get_object_by_id(id)); };
    auto dev = el(ID_DEVICE_EL), con = el(ID_CONNECTOR), boom = el(ID_BOOM), bin = el(ID_BIN);
    if (!dev || !con || !boom || !bin) return false;
    for (auto id : {ID_ACT_WORK, ID_REQ_DEFAULT, ID_TOTAL_TIME, ID_TOTAL_DIST}) dev->add_reference_to_child_object(id);
    for (auto id : {ID_CONN_X, ID_CONN_Y, ID_CONN_TYPE}) con->add_reference_to_child_object(id);
    for (auto id : {ID_BOOM_X, ID_BOOM_Y, ID_BOOM_Z, ID_WIDTH, ID_SET_WORK, ID_AREA, ID_ACT_COND})
        boom->add_reference_to_child_object(id);
    if (s.tc_sec)
        for (auto id : {ID_SC_STATE, ID_TURN_ON, ID_TURN_OFF, ID_SET_COND}) boom->add_reference_to_child_object(id);
    for (auto id : {ID_TANK_CAP, ID_TANK_VOL, ID_TOTAL_VOL, ID_LIFE_VOL, ID_SET_RATE, ID_ACT_RATE, ID_OPTYPE})
        bin->add_reference_to_child_object(id);
    if (s.tc_geo) bin->add_reference_to_child_object(ID_RX_STATE);
    for (int i = 0; i < n; ++i) {
        auto sec = el(static_cast<std::uint16_t>(ID_SEC_EL + i));
        if (!sec) return false;
        sec->add_reference_to_child_object(static_cast<std::uint16_t>(ID_SEC_X + i));
        sec->add_reference_to_child_object(static_cast<std::uint16_t>(ID_SEC_Y + i));
        sec->add_reference_to_child_object(static_cast<std::uint16_t>(ID_SEC_W + i));
    }
    std::vector<std::uint8_t> bin_check;
    return p.generate_binary_object_pool(bin_check);
}

// ----------------------------------------------------------------------------- kliens
TcLink::TcLink(Shared &shared, std::shared_ptr<isobus::PartneredControlFunction> tc,
               std::shared_ptr<isobus::InternalControlFunction> ecu)
    : shared_(shared), ecu_(std::move(ecu)) {
    client_ = std::make_shared<isobus::TaskControllerClient>(tc, ecu_, nullptr);
    ddop_ = std::make_shared<isobus::DeviceDescriptorObjectPool>();
}

TcLink::~TcLink() {
    if (client_) client_->terminate();
}

bool TcLink::connected() const { return client_ && client_->get_is_connected(); }

void TcLink::update(const Snapshot &snap) {
    if (!snap.set.tc_enable) return; // TC kliens kikapcsolva: nem jelentkezünk be
    if (!started_) {
        if (!build_ddop(*ddop_, snap.set, ecu_->get_NAME().get_full_name())) return;
        ddop_hash_ = sprayer::ddop_relevant_hash(snap.set);
        // A képességeket a maximumra jelentjük; azt, hogy a TC-SEC/TC-GEO ténylegesen él-e,
        // a DDOP tartalma dönti el (a beállítás változásakor újratöltjük).
        client_->configure(ddop_, 1, sprayer::MAX_SECTIONS, 1, true, true, false, false, true);
        client_->add_request_value_callback(&TcLink::on_request_value, this);
        client_->add_value_command_callback(&TcLink::on_value_command, this);
        client_->initialize(false);
        started_ = true;
        ++uploads_;
    }
    const std::uint32_t h = sprayer::ddop_relevant_hash(snap.set);
    if (h != ddop_hash_) {
        pending_reupload_ = true;
        ddop_hash_ = h;
    }
    if (pending_reupload_ && client_->get_is_connected()) {
        auto fresh = std::make_shared<isobus::DeviceDescriptorObjectPool>();
        if (build_ddop(*fresh, snap.set, ecu_->get_NAME().get_full_name()) &&
            client_->reupload_device_descriptor_object_pool(fresh)) {
            ddop_ = fresh;
            pending_reupload_ = false;
            ++uploads_;
        }
    }
    client_->update();

    if (client_->get_is_connected()) {
        // OnChange értékek frissítése
        const auto &st = snap.st;
        if (st.section_on != last_sections_) {
            client_->on_value_changed_trigger(EN_BOOM, d(DDI::ActualCondensedWorkState1_16));
            last_sections_ = st.section_on;
        }
        if (st.main_open != last_work_) {
            client_->on_value_changed_trigger(EN_DEVICE, d(DDI::ActualWorkState));
            client_->on_value_changed_trigger(EN_BOOM, d(DDI::ActualWorkingWidth));
            last_work_ = st.main_open;
        }
        const std::int32_t tank_ml = static_cast<std::int32_t>(std::lround(st.tank_l)) * 1000;
        if (tank_ml != last_tank_ml_) {
            client_->on_value_changed_trigger(EN_BIN, d(DDI::ActualVolumeContent));
            last_tank_ml_ = tank_ml;
        }
        const std::int32_t rate = static_cast<std::int32_t>(std::lround(st.actual_rate));
        if (rate != last_rate_) {
            client_->on_value_changed_trigger(EN_BIN, d(DDI::ActualVolumePerAreaApplicationRate));
            last_rate_ = rate;
        }
    }
}

bool TcLink::on_request_value(std::uint16_t element, std::uint16_t ddi, std::int32_t &value, void *self_ptr) {
    auto *self = static_cast<TcLink *>(self_ptr);
    std::lock_guard<std::mutex> g(self->shared_.lock);
    const sprayer::Sprayer &c = self->shared_.core;
    const auto &st = c.status();
    const auto &per = c.persistent();
    const auto &s = c.settings();
    value = 0;
    switch (static_cast<DDI>(ddi)) {
    case DDI::ActualWorkState: value = st.main_open ? 1 : 0; break;
    case DDI::EffectiveTotalTime: value = static_cast<std::int32_t>(per.total.work_time_s); break;
    case DDI::EffectiveTotalDistance: value = static_cast<std::int32_t>(per.total.distance_m * 1000.0); break;
    case DDI::ActualWorkingWidth: value = mm(st.main_open ? st.active_width_m : s.width_m); break;
    case DDI::SetpointWorkState: value = st.master ? 1 : 0; break;
    case DDI::TotalArea: value = static_cast<std::int32_t>(per.total.area_m2); break;
    case DDI::SectionControlState: value = st.tc_section_auto ? 1 : 0; break;
    case DDI::ActualCondensedWorkState1_16:
    case DDI::SetpointCondensedWorkState1_16: {
        const std::uint16_t bits = static_cast<DDI>(ddi) == DDI::ActualCondensedWorkState1_16
                                       ? (st.main_open ? st.section_on : 0)
                                       : st.section_tc;
        std::uint32_t v = 0;
        for (int i = 0; i < 16; ++i) {
            const std::uint32_t code = i < st.section_count ? (((bits >> i) & 1u) ? 1u : 0u) : 3u;
            v |= code << (2 * i);
        }
        value = static_cast<std::int32_t>(v);
        break;
    }
    case DDI::MaximumVolumeContent: value = static_cast<std::int32_t>(std::lround(s.tank_size * 1000.0f)); break;
    case DDI::ActualVolumeContent: value = static_cast<std::int32_t>(std::lround(st.tank_l * 1000.0f)); break;
    case DDI::ApplicationTotalVolume_L:
    case DDI::LifetimeApplicationTotalVolume: value = static_cast<std::int32_t>(per.total.volume_l); break;
    case DDI::PrescriptionControlState: value = s.tc_geo ? 1 : 0; break;
    case DDI::SetpointVolumePerAreaApplicationRate: value = static_cast<std::int32_t>(std::lround(st.base_rate * 100.0f)); break;
    case DDI::ActualVolumePerAreaApplicationRate: value = static_cast<std::int32_t>(std::lround(st.actual_rate * 100.0f)); break;
    default: break;
    }
    (void)element;
    return true;
}

bool TcLink::on_value_command(std::uint16_t element, std::uint16_t ddi, std::int32_t value, void *self_ptr) {
    auto *self = static_cast<TcLink *>(self_ptr);
    std::lock_guard<std::mutex> g(self->shared_.lock);
    sprayer::Sprayer &c = self->shared_.core;
    const auto &s = c.settings();
    switch (static_cast<DDI>(ddi)) {
    case DDI::SetpointCondensedWorkState1_16:
        if (s.tc_sec) {
            for (int i = 0; i < 16; ++i) {
                const std::uint32_t code = (static_cast<std::uint32_t>(value) >> (2 * i)) & 3u;
                if (code <= 1u) c.tc_set_section_setpoint(i, code == 1u);
            }
        }
        break;
    case DDI::SectionControlState:
        c.tc_set_section_auto(s.tc_sec && value == 1);
        break;
    case DDI::SetpointVolumePerAreaApplicationRate:
        if (s.tc_geo) c.tc_set_rate(static_cast<float>(value) / 100.0f);
        break;
    case DDI::ActualVolumeContent:
        c.tank_set(static_cast<float>(value) / 1000.0f);
        break;
    default:
        // SetpointWorkState: biztonsági okból a TC nem kapcsolhatja be a főkapcsolót
        break;
    }
    (void)element;
    return true;
}

} // namespace app
