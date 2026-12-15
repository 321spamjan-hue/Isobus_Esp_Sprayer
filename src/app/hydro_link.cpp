#include "hydro_link.hpp"

#include "isobus/isobus/can_NAME.hpp"
#include "isobus/isobus/can_internal_control_function.hpp"
#include "isobus/isobus/can_message.hpp"
#include "isobus/isobus/can_network_manager.hpp"
#include "isobus/utility/system_timing.hpp"

#include <cstdio>

namespace app {

namespace {
std::uint32_t now() { return isobus::SystemTiming::get_timestamp_ms(); }
} // namespace

HydroLink::HydroLink(std::shared_ptr<isobus::InternalControlFunction> ecu, std::uint16_t manufacturer_code)
    : ecu_(std::move(ecu)), manufacturer_(manufacturer_code) {
    isobus::CANNetworkManager::CANNetwork.add_global_parameter_group_number_callback(hydro::link::PGN_STATUS,
                                                                                    &HydroLink::rx, this);
}

HydroLink::~HydroLink() {
    isobus::CANNetworkManager::CANNetwork.remove_global_parameter_group_number_callback(hydro::link::PGN_STATUS,
                                                                                       &HydroLink::rx, this);
}

void HydroLink::rx(const isobus::CANMessage &m, void *self) {
    auto *l = static_cast<HydroLink *>(self);
    auto cf = m.get_source_control_function();
    if (!l || !cf) return;
    // csak a saját hidraulikamodulunk: azonos gyártókód, permetező (6), Machine Control (132)
    const isobus::NAME n = cf->get_NAME();
    if (n.get_manufacturer_code() != l->manufacturer_ || n.get_device_class() != 6 ||
        n.get_function_code() != static_cast<std::uint8_t>(isobus::NAME::Function::MachineControl))
        return;
    const auto &d = m.get_data();
    std::lock_guard<std::mutex> g(l->lock_);
    l->client_.on_frame(d.data(), d.size(), now());
    l->module_address_ = cf->get_address();
}

void HydroLink::update(std::uint32_t now_ms) {
    if (!ecu_ || !ecu_->get_address_valid()) return;
    hydro::link::Frame f;
    bool send = false;
    {
        std::lock_guard<std::mutex> g(lock_);
        send = client_.poll_command(now_ms, f);
    }
    if (send)
        isobus::CANNetworkManager::CANNetwork.send_can_message(hydro::link::PGN_CMD, f.data(), 8, ecu_, nullptr,
                                                              isobus::CANIdentifier::CANPriority::Priority3);
}

void HydroLink::hold(int cmd, int dir) {
    std::lock_guard<std::mutex> g(lock_);
    client_.hold(cmd, dir, now());
}

void HydroLink::release(int cmd, int dir) {
    std::lock_guard<std::mutex> g(lock_);
    client_.release(cmd, dir);
}

void HydroLink::stop() {
    std::lock_guard<std::mutex> g(lock_);
    client_.stop(now());
}

bool HydroLink::connected() const {
    std::lock_guard<std::mutex> g(lock_);
    return client_.connected(now());
}

HydroView HydroLink::view() const {
    std::lock_guard<std::mutex> g(lock_);
    HydroView v;
    const std::uint32_t t = now();
    v.link = client_.connected(t);
    v.list = client_.funclist_complete();
    v.seen = module_address_ >= 0;
    v.cfg = client_.config();
    v.st = client_.state();
    return v;
}

std::string HydroLink::json() const {
    std::lock_guard<std::mutex> g(lock_);
    std::string j = client_.json(now());
    char buf[32];
    std::snprintf(buf, sizeof(buf), ",\"addr\":%d}", client_.connected(now()) ? module_address_ : -1);
    j.pop_back();
    return j + buf;
}

} // namespace app
