#include "module_link.hpp"

#include "isobus/isobus/can_NAME.hpp"
#include "isobus/isobus/can_internal_control_function.hpp"
#include "isobus/isobus/can_message.hpp"
#include "isobus/isobus/can_network_manager.hpp"
#include "isobus/isobus/isobus_speed_distance_messages.hpp"
#include "isobus/utility/system_timing.hpp"

namespace hydro {

namespace {
// a permetezővezérlő NAME-je: mezőgazdasági, permetező (6), Rate Control (128)
bool from_controller(const isobus::CANMessage &m, std::uint16_t manufacturer) {
    auto cf = m.get_source_control_function();
    if (!cf) return false;
    const isobus::NAME n = cf->get_NAME();
    return n.get_manufacturer_code() == manufacturer && n.get_device_class() == 6 &&
           n.get_function_code() == static_cast<std::uint8_t>(isobus::NAME::Function::RateControl);
}
} // namespace

std::uint8_t config_version(const Config &c) {
    const std::string t = config_to_text(c);
    std::uint8_t h = 0x5A;
    for (char ch : t) h = static_cast<std::uint8_t>((h << 1 | h >> 7) ^ static_cast<std::uint8_t>(ch));
    return h;
}

ModuleLink::ModuleLink() = default;

ModuleLink::~ModuleLink() {
    if (started_) isobus::CANNetworkManager::CANNetwork.remove_global_parameter_group_number_callback(link::PGN_CMD, &ModuleLink::rx, this);
}

bool ModuleLink::start(const Options &o) {
    isobus::NAME name(0);
    name.set_arbitrary_address_capable(true);
    name.set_industry_group(2);   // mezőgazdasági
    name.set_device_class(6);     // permetezők
    name.set_function_code(static_cast<std::uint8_t>(isobus::NAME::Function::MachineControl));
    name.set_identity_number(o.identity_number + o.ecu_instance);
    name.set_ecu_instance(o.ecu_instance);
    name.set_function_instance(0);
    name.set_device_class_instance(0);
    name.set_manufacturer_code(o.manufacturer_code);
    manufacturer_ = o.manufacturer_code;
    ecu_ = isobus::CANNetworkManager::CANNetwork.create_internal_control_function(name, o.can_channel, o.preferred_address);
    if (!ecu_) return false;
    isobus::CANNetworkManager::CANNetwork.add_global_parameter_group_number_callback(link::PGN_CMD, &ModuleLink::rx, this);
    // sebesség: csak figyelünk
    speed_ = std::make_unique<isobus::SpeedMessagesInterface>(nullptr);
    speed_->initialize();
    started_ = true;
    return true;
}

void ModuleLink::rx(const isobus::CANMessage &m, void *self) {
    auto *l = static_cast<ModuleLink *>(self);
    if (!l || !from_controller(m, l->manufacturer_)) return;
    const auto &d = m.get_data();
    link::Command c;
    if (!link::decode_command(d.data(), d.size(), c)) return;
    const std::uint32_t now = isobus::SystemTiming::get_timestamp_ms();
    {
        std::lock_guard<std::mutex> g(l->lock_);
        l->last_cmd_ms_ = now;
        l->cmd_once_ = true;
        ++l->rx_count_;
        if (c.want_funclist) l->want_list_ = true;
    }
    if (l->on_command) l->on_command(c, now);
}

void ModuleLink::send(const link::Frame &f) {
    if (!ecu_ || !ecu_->get_address_valid()) return;
    isobus::CANNetworkManager::CANNetwork.send_can_message(link::PGN_STATUS, f.data(), 8, ecu_, nullptr,
                                                          isobus::CANIdentifier::CANPriority::PriorityDefault6);
}

void ModuleLink::update(std::uint32_t now_ms, const link::ModuleState &st, const Config &cfg, std::uint8_t cfg_ver) {
    if (!started_) return;
    if (speed_) speed_->update();
    if (!ecu_ || !ecu_->get_address_valid()) return;
    if (static_cast<std::uint32_t>(now_ms - last_state_ms_) >= link::STATUS_PERIOD_MS) {
        last_state_ms_ = now_ms;
        for (const auto &f : link::encode_state(st, ++seq_)) send(f);
    }
    bool want = false;
    {
        std::lock_guard<std::mutex> g(lock_);
        want = want_list_;
        want_list_ = false;
    }
    // funkciólista: induláskor és beállítás-változáskor kétszer, kérésre egyszer
    if (list_sent_ver_ != cfg_ver) {
        list_sent_ver_ = cfg_ver;
        list_repeats_ = 2;
    }
    if (want && list_repeats_ == 0) list_repeats_ = 1;
    if (list_repeats_ > 0 && static_cast<std::uint32_t>(now_ms - list_ms_) >= 300) {
        list_ms_ = now_ms;
        --list_repeats_;
        for (const auto &f : link::encode_funclist(cfg, cfg_ver)) send(f);
    }
}

bool ModuleLink::speed(float &kmh) const {
    kmh = 0.0f;
    if (!speed_) return false;
    const std::uint32_t now = isobus::SystemTiming::get_timestamp_ms();
    auto ok = [now](std::uint32_t ts) { return now >= ts && now - ts <= link::LINK_TIMEOUT_MS; };
    if (speed_->get_number_received_machine_selected_speed_sources() > 0) {
        auto m = speed_->get_received_machine_selected_speed(0);
        if (m && ok(m->get_timestamp_ms())) {
            kmh = m->get_machine_speed() * 0.0036f;
            return true;
        }
    }
    if (speed_->get_number_received_ground_based_speed_sources() > 0) {
        auto m = speed_->get_received_ground_based_speed(0);
        if (m && ok(m->get_timestamp_ms())) {
            kmh = m->get_machine_speed() * 0.0036f;
            return true;
        }
    }
    if (speed_->get_number_received_wheel_based_speed_sources() > 0) {
        auto m = speed_->get_received_wheel_based_speed(0);
        if (m && ok(m->get_timestamp_ms())) {
            kmh = m->get_machine_speed() * 0.0036f;
            return true;
        }
    }
    return false;
}

bool ModuleLink::address_claimed() const { return ecu_ && ecu_->get_address_valid(); }

int ModuleLink::address() const { return address_claimed() ? ecu_->get_address() : -1; }

bool ModuleLink::controller_seen(std::uint32_t now_ms) const {
    std::lock_guard<std::mutex> g(lock_);
    return cmd_once_ && static_cast<std::uint32_t>(now_ms - last_cmd_ms_) <= link::LINK_TIMEOUT_MS;
}

} // namespace hydro
