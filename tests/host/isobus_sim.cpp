// Teljes ISOBUS-szimuláció PC-n, virtuális CAN-buszon, hardver nélkül:
//   0. csatorna: a saját folyadékkijuttató ECU (SprayerApp – ugyanaz a kód, mint az ESP32-n)
//   1. csatorna: egy VT-szerver és egy TC-szerver (AgIsoStack++)
// Ellenőrzi: címfoglalás, object pool feltöltés (+ átméretezés más VT felbontásra), VT értékfrissítés,
// softkey és beviteli események, DDOP feltöltés, TC-SEC szakaszparancs, TC-GEO előírt érték.
//
// Használat: isobus_sim <object_pool.iop> [vt_szélesség=480] [softkey_szél=80] [softkey_mag=80]
#include "sprayer_app.hpp"

#include "sprayer/vt_ids.hpp"

#include "isobus/hardware_integration/can_hardware_interface.hpp"
#include "isobus/hardware_integration/virtual_can_plugin.hpp"
#include "isobus/isobus/can_network_manager.hpp"
#include "isobus/isobus/can_stack_logger.hpp"
#include "isobus/isobus/isobus_device_descriptor_object_pool.hpp"
#include "isobus/isobus/isobus_standard_data_description_indices.hpp"
#include "isobus/isobus/isobus_task_controller_server.hpp"
#include "isobus/isobus/isobus_virtual_terminal_objects.hpp"
#include "isobus/isobus/isobus_virtual_terminal_server.hpp"
#include "isobus/isobus/isobus_virtual_terminal_server_managed_working_set.hpp"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <iterator>
#include <thread>

using namespace std::chrono_literals;

namespace {
int failures = 0;
void check(bool ok, const char *what) {
    std::printf("%s %s\n", ok ? "[ OK ]" : "[HIBA]", what);
    if (!ok) ++failures;
}

class QuietLogger : public isobus::CANStackLogger {
public:
    void sink_CAN_stack_log(LoggingLevel level, const std::string &text) override {
        if (level >= LoggingLevel::Warning) std::cout << "  [stack] " << text << "\n";
    }
};

// ------------------------------------------------------------------ minimális VT szerver
class SimVT : public isobus::VirtualTerminalServer {
public:
    SimVT(std::shared_ptr<isobus::InternalControlFunction> cf, std::uint16_t px, std::uint8_t skw, std::uint8_t skh)
        : VirtualTerminalServer(cf), px_(px), skw_(skw), skh_(skh) {}
    using VirtualTerminalServer::update; // a könyvtárban protected
    bool get_is_enough_memory(std::uint32_t) const override { return true; }
    VTVersion get_version() const override { return VTVersion::Version4; }
    std::uint8_t get_number_of_navigation_soft_keys() const override { return 0; }
    std::uint8_t get_soft_key_descriptor_x_pixel_width() const override { return skw_; }
    std::uint8_t get_soft_key_descriptor_y_pixel_height() const override { return skh_; }
    std::uint8_t get_number_of_possible_virtual_soft_keys_in_soft_key_mask() const override { return 64; }
    std::uint8_t get_number_of_physical_soft_keys() const override { return 12; }
    std::uint16_t get_data_mask_area_size_x_pixels() const override { return px_; }
    std::uint16_t get_data_mask_area_size_y_pixels() const override { return px_; }
    void suspend_working_set(std::shared_ptr<isobus::VirtualTerminalServerManagedWorkingSet>) override {}
    SupportedWideCharsErrorCode get_supported_wide_chars(std::uint8_t, std::uint16_t, std::uint16_t, std::uint8_t &,
                                                         std::vector<std::uint8_t> &) override {
        return SupportedWideCharsErrorCode::AnyOtherError;
    }
    std::vector<std::array<std::uint8_t, 7>> get_versions(isobus::NAME) override { return {}; }
    std::vector<std::array<std::uint8_t, 32>> get_extended_versions(isobus::NAME) override { return {}; }
    std::vector<std::uint8_t> get_supported_objects() const override {
        std::vector<std::uint8_t> v;
        for (std::uint8_t i = 0; i <= 47; ++i) v.push_back(i);
        return v;
    }
    std::vector<std::uint8_t> load_version(const std::vector<std::uint8_t> &, isobus::NAME) override { return {}; }
    bool save_version(const std::vector<std::uint8_t> &, const std::vector<std::uint8_t> &, isobus::NAME) override {
        ++saved;
        return true;
    }
    bool delete_version(const std::vector<std::uint8_t> &, isobus::NAME) override { return true; }
    bool delete_all_versions(std::uint8_t, isobus::NAME) override { return true; }
    bool delete_object_pool(isobus::NAME) override { return true; }
    void handle_unexpected_working_set_shutdown(std::shared_ptr<isobus::VirtualTerminalServerManagedWorkingSet>,
                                                UnexpectedShutdownReason) override {}
    void object_pool_parse_finished(std::shared_ptr<isobus::VirtualTerminalServerManagedWorkingSet> ws,
                                    bool success) override {
        parsed = success;
        working_set = ws;
        if (success) {
            // feltöltés után ez a working set kerül előtérbe (a valódi VT-n a kezelő választaná ki)
            activeWorkingSet = ws;
            auto cf = ws->get_control_function();
            if (cf) activeWorkingSetMasterAddress = cf->get_address();
        }
    }
    std::shared_ptr<isobus::VTObject> obj(std::uint16_t id) {
        return working_set ? working_set->get_object_by_id(id) : nullptr;
    }
    std::uint32_t number(std::uint16_t id) {
        auto o = std::dynamic_pointer_cast<isobus::OutputNumber>(obj(id));
        return o ? o->get_value() : 0xFFFFFFFFu;
    }
    std::uint16_t pointer(std::uint16_t id) {
        auto o = std::dynamic_pointer_cast<isobus::ObjectPointer>(obj(id));
        return o ? o->get_value() : 0xFFFF;
    }
    bool hidden(std::uint16_t id) {
        auto o = std::dynamic_pointer_cast<isobus::Container>(obj(id));
        return o ? o->get_hidden() : true;
    }
    std::uint16_t rect_width(std::uint16_t id) {
        auto o = obj(id);
        return o ? o->get_width() : 0;
    }
    bool parsed = false;
    int saved = 0;
    std::shared_ptr<isobus::VirtualTerminalServerManagedWorkingSet> working_set;

private:
    std::uint16_t px_;
    std::uint8_t skw_, skh_;
};

// A softkey-k (és a working set jelölő) képei beleférnek-e a VT softkey-méretébe.
int keys_overflowing(SimVT &vt, unsigned kw, unsigned kh, int &checked) {
    int bad = 0;
    checked = 0;
    if (!vt.working_set) return -1;
    for (const auto &kv : vt.working_set->get_object_tree()) {
        const auto &o = kv.second;
        if (!o) continue;
        const auto t = o->get_object_type();
        if (t != isobus::VirtualTerminalObjectType::Key && t != isobus::VirtualTerminalObjectType::WorkingSet) continue;
        for (std::uint16_t i = 0; i < o->get_number_children(); ++i) {
            auto c = vt.obj(o->get_child_id(i));
            if (auto op = std::dynamic_pointer_cast<isobus::ObjectPointer>(c)) c = vt.obj(op->get_value());
            auto pic = std::dynamic_pointer_cast<isobus::PictureGraphic>(c);
            if (!pic || !pic->get_actual_width()) continue;
            const int w = pic->get_width();
            const int h = static_cast<int>(std::lround(static_cast<double>(pic->get_actual_height()) * w /
                                                       pic->get_actual_width()));
            const int x = o->get_child_x(i), y = o->get_child_y(i);
            ++checked;
            if (x < 0 || y < 0 || x + w > static_cast<int>(kw) || y + h > static_cast<int>(kh)) {
                if (bad < 5)
                    std::printf("       kilóg: objektum %u, kép %u: %d,%d %d×%d (gomb %u×%u)\n", kv.first,
                                c->get_id(), x, y, w, h, kw, kh);
                ++bad;
            }
        }
    }
    return bad;
}

// ------------------------------------------------------------------ minimális TC szerver
class SimTC : public isobus::TaskControllerServer {
public:
    explicit SimTC(std::shared_ptr<isobus::InternalControlFunction> cf)
        : TaskControllerServer(cf, 1, 16, 16,
                               isobus::TaskControllerOptions().with_documentation().with_implement_section_control()
                                   .with_tc_geo_without_position_based_control()) {}
    bool activate_object_pool(std::shared_ptr<isobus::ControlFunction>, ObjectPoolActivationError &,
                              ObjectPoolErrorCodes &, std::uint16_t &, std::uint16_t &) override {
        activated = true;
        return true;
    }
    bool change_designator(std::shared_ptr<isobus::ControlFunction>, std::uint16_t,
                           const std::vector<std::uint8_t> &) override { return true; }
    bool deactivate_object_pool(std::shared_ptr<isobus::ControlFunction>) override { return true; }
    bool delete_device_descriptor_object_pool(std::shared_ptr<isobus::ControlFunction>,
                                              ObjectPoolDeletionErrors &) override { return true; }
    bool get_is_stored_device_descriptor_object_pool_by_structure_label(std::shared_ptr<isobus::ControlFunction>,
                                                                        const std::vector<std::uint8_t> &,
                                                                        const std::vector<std::uint8_t> &) override {
        return false;
    }
    bool get_is_stored_device_descriptor_object_pool_by_localization_label(
        std::shared_ptr<isobus::ControlFunction>, const std::array<std::uint8_t, 7> &) override { return false; }
    bool get_is_enough_memory_available(std::uint32_t) override { return true; }
    void identify_task_controller(std::uint8_t) override {}
    void on_client_version_received(std::shared_ptr<isobus::ControlFunction>, std::uint8_t) override {}
    void on_client_timeout(std::shared_ptr<isobus::ControlFunction>) override {}
    void on_process_data_acknowledge(std::shared_ptr<isobus::ControlFunction>, std::uint16_t, std::uint16_t,
                                     std::uint8_t, ProcessDataCommands) override {}
    bool on_value_command(std::shared_ptr<isobus::ControlFunction>, std::uint16_t, std::uint16_t ddi,
                          std::int32_t value, std::uint8_t &) override {
        if (ddi == static_cast<std::uint16_t>(isobus::DataDescriptionIndex::ActualVolumeContent)) tank_ml = value;
        ++values;
        return true;
    }
    bool store_device_descriptor_object_pool(std::shared_ptr<isobus::ControlFunction> client,
                                             const std::vector<std::uint8_t> &pool, bool) override {
        this->client = client;
        ddop_bytes = pool.size();
        ddop = pool;
        return true;
    }
    using TaskControllerServer::send_set_value;
    std::shared_ptr<isobus::ControlFunction> client;
    std::size_t ddop_bytes = 0;
    std::vector<std::uint8_t> ddop;
    bool activated = false;
    int values = 0;
    std::int32_t tank_ml = -1;
};

bool wait_for(const std::function<bool()> &cond, const std::function<void()> &step, int seconds) {
    for (int i = 0; i < seconds * 20; ++i) {
        step();
        if (cond()) return true;
        std::this_thread::sleep_for(50ms);
    }
    return false;
}
} // namespace

int main(int argc, char **argv) {
    if (argc < 2) {
        std::cerr << "Használat: isobus_sim <object_pool.iop> [vt_px] [softkey_szél] [softkey_mag]\n";
        return 2;
    }
    const std::uint16_t vt_px = argc > 2 ? static_cast<std::uint16_t>(std::atoi(argv[2])) : 480;
    const std::uint8_t sk_w = argc > 3 ? static_cast<std::uint8_t>(std::atoi(argv[3])) : 80;
    const std::uint8_t sk_h = argc > 4 ? static_cast<std::uint8_t>(std::atoi(argv[4])) : 80;
    std::ifstream f(argv[1], std::ios::binary);
    const std::vector<std::uint8_t> pool((std::istreambuf_iterator<char>(f)), std::istreambuf_iterator<char>());
    if (pool.empty()) return 2;

    static QuietLogger logger;
    isobus::CANStackLogger::set_can_stack_logger_sink(&logger);
    isobus::CANStackLogger::set_log_level(isobus::CANStackLogger::LoggingLevel::Warning);
    isobus::CANHardwareInterface::set_number_of_can_channels(2);
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(0, std::make_shared<isobus::VirtualCANPlugin>("sprayer"));
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(1, std::make_shared<isobus::VirtualCANPlugin>("sprayer"));
    if (!isobus::CANHardwareInterface::start()) return 3;
    std::this_thread::sleep_for(100ms);

    // --- szerverek az 1. csatornán
    isobus::NAME vt_name(0);
    vt_name.set_arbitrary_address_capable(true);
    vt_name.set_industry_group(2);
    vt_name.set_function_code(static_cast<std::uint8_t>(isobus::NAME::Function::VirtualTerminal));
    vt_name.set_identity_number(1);
    vt_name.set_manufacturer_code(1407);
    auto vt_cf = isobus::CANNetworkManager::CANNetwork.create_internal_control_function(vt_name, 1, 0x26);
    isobus::NAME tc_name(0);
    tc_name.set_arbitrary_address_capable(true);
    tc_name.set_industry_group(2);
    tc_name.set_function_code(static_cast<std::uint8_t>(isobus::NAME::Function::TaskController));
    tc_name.set_identity_number(2);
    tc_name.set_manufacturer_code(1407);
    auto tc_cf = isobus::CANNetworkManager::CANNetwork.create_internal_control_function(tc_name, 1, 0xF7);
    SimVT vt(vt_cf, vt_px, sk_w, sk_h);
    vt.initialize();
    SimTC tc(tc_cf);
    tc.initialize();

    // --- saját ECU a 0. csatornán (szimulált sebesség és átfolyás)
    app::Shared shared;
    {
        sprayer::Settings s = sprayer::default_settings();
        s.speed_src = 3;
        s.sim_speed = 8.0f;
        s.sim_flow = 1;
        s.section_mode = 1;
        s.reg_type = 1;
        sprayer::normalize(s);
        sprayer::Persistent p;
        p.tank_l = 800.0;
        shared.core.load(s, p);
    }
    app::SprayerApp sprayer_app(shared);
    check(sprayer_app.start(0, pool.data(), static_cast<std::uint32_t>(pool.size())), "ECU indítás");

    auto step = [&]() {
        sprayer_app.update(0.05f, app::HwInputs{});
        vt.update();
        tc.update();
    };
    std::printf("VT szimulált felbontás: %u×%u, softkey %u×%u\n", vt_px, vt_px, sk_w, sk_h);
    check(wait_for([&] { return sprayer_app.diag().address_claimed; }, step, 10), "címfoglalás");
    check(wait_for([&] { return sprayer_app.diag().vt_connected; }, step, 60), "VT kapcsolat, object pool feltöltve");
    check(vt.parsed, "a VT szerver hibátlanul feldolgozta a (méretezett) poolt");
    {
        int n = 0;
        const int bad = keys_overflowing(vt, sk_w, sk_h, n);
        std::printf("       softkey képek: %d ellenőrizve, %d kilóg\n", n, bad);
        check(n > 20 && bad == 0, "minden softkey kép belefér a gombba");
    }
    {
        const auto d = sprayer_app.diag();
        std::printf("       VT jelentett mérete: %u×%u, softkey %u×%u\n", d.vt_width, d.vt_height, d.vt_softkey_w,
                    d.vt_softkey_h);
    }

    // --- VT: értékek frissülnek-e
    {
        std::lock_guard<std::mutex> g(shared.lock);
        shared.core.set_master(true);
    }
    wait_for([] { return false; }, step, 4);
    check(vt.number(vt::OUT_SPEED) == 80, "VT: sebesség = 8,0 km/h");
    check(vt.pointer(vt::OP_K_MASTER) == vt::KPIC_SK_MASTER_ON, "VT: főkapcsoló softkey ikon BE");
    check(vt.pointer(vt::OP_VALVE) == vt::PIC_B_VALVE_OPEN, "VT: főelzáró nyitva ikon");
    check(!vt.hidden(vt::CONT_SEC[2]) && vt.hidden(vt::CONT_SEC[3]), "VT: 3 szakasz látszik, a 4. rejtve");
    check(vt.rect_width(vt::RECT_SEC[0]) > 0, "VT: szakasz téglalap átméretezve");
    std::printf("       1. szakasz szélesség a VT-n: %u px, cél-átfolyás a VT-n: %u (×0,1 l/min)\n",
                vt.rect_width(vt::RECT_SEC[0]), vt.number(vt::OUT_TGT_LPM));

    // --- VT → ECU események: softkey (kézi mód) és beviteli mező (előírt érték 1)
    auto ecu_cf = vt.working_set ? vt.working_set->get_control_function() : nullptr;
    check(ecu_cf != nullptr, "VT oldalon ismert az ECU");
    if (ecu_cf) {
        vt.send_soft_key_activation_message(isobus::VirtualTerminalBase::KeyActivationCode::ButtonPressedOrLatched,
                                            vt::K_MODE, vt::SK_MAIN, 2, ecu_cf);
        vt.send_soft_key_activation_message(isobus::VirtualTerminalBase::KeyActivationCode::ButtonUnlatchedOrReleased,
                                            vt::K_MODE, vt::SK_MAIN, 2, ecu_cf);
        vt.send_change_numeric_value_message(sprayer::PARAMS[sprayer::P_rate1].vt_input_id, 250, ecu_cf);
        wait_for([] { return false; }, step, 2);
        std::lock_guard<std::mutex> g(shared.lock);
        check(!shared.core.status().auto_mode, "softkey: AUTO → KÉZI váltás");
        check(std::abs(shared.core.settings().rate1 - 250.0f) < 0.01f, "beviteli mező: Előírt érték 1 = 250 l/ha");
        shared.core.set_auto(true);
    }

    // --- TC: DDOP és parancsok
    check(wait_for([&] { return sprayer_app.diag().tc_connected; }, step, 40), "TC kapcsolat, DDOP aktiválva");
    std::printf("       DDOP méret: %zu bájt\n", tc.ddop_bytes);
    if (tc.client) {
        using DDI = isobus::DataDescriptionIndex;
        tc.send_set_value(tc.client, static_cast<std::uint16_t>(DDI::SectionControlState), 2, 1);
        // 1. és 3. szakasz BE, 2. KI (2 bit / szakasz, 01 = be, 00 = ki)
        tc.send_set_value(tc.client, static_cast<std::uint16_t>(DDI::SetpointCondensedWorkState1_16), 2,
                          0xFFFFFFC0u | 0x11u);
        tc.send_set_value(tc.client, static_cast<std::uint16_t>(DDI::SetpointVolumePerAreaApplicationRate), 3, 30000);
        wait_for([] { return false; }, step, 2);
        std::lock_guard<std::mutex> g(shared.lock);
        const auto &st = shared.core.status();
        check(st.tc_section_auto, "TC-SEC: automatikus szakaszvezérlés aktív");
        check(st.section_on == 0x5, "TC-SEC: 1. és 3. szakasz be, 2. ki");
        check(std::abs(st.base_rate - 300.0f) < 0.01f, "TC-GEO: előírt érték 300 l/ha");
        std::printf("       cél-átfolyás dinamikus szakaszolással: %.2f l/min\n", st.target_lpm);
    }
    wait_for([] { return false; }, step, 2);
    check(vt.pointer(vt::OP_SECAUTO) == vt::PIC_B_SEC_AUTO, "VT: TC-SEC ikon aktív");
    check(vt.pointer(vt::OP_RATESRC) == vt::PIC_B_TC, "VT: előírt érték forrása TC");
    check(vt.hidden(vt::CONT_DROP[1]) && !vt.hidden(vt::CONT_DROP[0]), "VT: a lekapcsolt szakasz alatt nincs csepp");

    // --- geometria változás → DDOP újratöltés
    const unsigned uploads_before = sprayer_app.diag().ddop_uploads;
    {
        std::lock_guard<std::mutex> g(shared.lock);
        shared.core.set_param(sprayer::P_section_count, 5);
    }
    check(wait_for([&] { return sprayer_app.diag().ddop_uploads > uploads_before && sprayer_app.diag().tc_connected; },
                   step, 40),
          "szakaszszám változás után a DDOP újratöltődött");
    wait_for([] { return false; }, step, 2);
    check(!vt.hidden(vt::CONT_SEC[4]), "VT: 5 szakasz látszik");

    // --- főképernyő: szakaszok balról zár / jobbról nyit softkey, Funkciók oldal
    if (ecu_cf) {
        auto press = [&](std::uint16_t key) {
            vt.send_soft_key_activation_message(isobus::VirtualTerminalBase::KeyActivationCode::ButtonPressedOrLatched,
                                                key, vt::SK_MAIN, 1, ecu_cf);
            vt.send_soft_key_activation_message(
                isobus::VirtualTerminalBase::KeyActivationCode::ButtonUnlatchedOrReleased, key, vt::SK_MAIN, 1, ecu_cf);
        };
        {
            std::lock_guard<std::mutex> g(shared.lock);
            shared.core.set_all_sections(true);
        }
        // 5 szakasz: az 1. lap bal 4 gombja léptető (balról zár / nyit, jobbról nyit / zár)
        check(vt.pointer(vt::OP_K_SLOT[0]) == vt::KPIC_SK_L_CLOSE, "VT: 5 szakasznál léptető gombok");
        press(vt::K_SLOT[0]);
        press(vt::K_SLOT[0]);
        press(vt::K_SLOT[3]);
        wait_for([] { return false; }, step, 1);
        {
            std::lock_guard<std::mutex> g(shared.lock);
            check((shared.core.status().section_manual & 0x1F) == 0x0C, "softkey: balról 2 szakasz zár, jobbról 1");
        }
        press(vt::K_SLOT[1]);
        wait_for([] { return false; }, step, 1);
        {
            std::lock_guard<std::mutex> g(shared.lock);
            check((shared.core.status().section_manual & 0x1F) == 0x0E, "softkey: balról visszanyit (2. szakasz)");
        }
        // softkey lapok: körbe lapoz, a 3. lapról a Tartály töltés
        press(vt::K_PAGE_NEXT);
        wait_for([] { return false; }, step, 1);
        check(vt.pointer(vt::OP_K_PAGE) == vt::KPIC_SK_PAGE_2, "softkey: 2. lap");
        press(vt::K_PAGE_NEXT);
        wait_for([] { return false; }, step, 1);
        check(vt.pointer(vt::OP_K_PAGE) == vt::KPIC_SK_PAGE_3, "softkey: 3. lap");
        auto button = [&](std::uint16_t id, std::uint16_t mask) {
            vt.send_button_activation_message(isobus::VirtualTerminalBase::KeyActivationCode::ButtonUnlatchedOrReleased,
                                              id, mask, 0, ecu_cf);
            wait_for([] { return false; }, step, 1);
        };
        press(vt::K_TANK);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Tartály", "softkey (3. lap): Tartály töltés oldal");
        press(vt::K_BACK);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Főképernyő", "vissza: a főképernyőre");
        press(vt::K_PAGE_NEXT);
        wait_for([] { return false; }, step, 1);
        check(vt.pointer(vt::OP_K_PAGE) == vt::KPIC_SK_PAGE_1, "softkey: körbe lapoz (vissza az 1. lapra)");
        // beállítások: csoport → oldal → vissza a csoportba → menü; egyoldalas csoport közvetlenül
        // (főkapcsoló KI és nyugtázás, hogy közben ne ugorjon fel riasztás)
        {
            std::lock_guard<std::mutex> g(shared.lock);
            shared.core.set_master(false);
            shared.core.ack_alarms();
        }
        wait_for([] { return false; }, step, 3);
        press(vt::K_MENU);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Menü", "softkey: Beállítások (csoportok)");
        button(vt::BTN_GR_NOZZLE, vt::DM_MENU);
        check(sprayer_app.diag().page == "Beállítás-csoport", ("érintőgomb: Fúvóka és nyomás csoport (" + sprayer_app.diag().page + ")").c_str());
        button(vt::BTN_PG_NOZ_UNIT, vt::DM_GR_NOZZLE);
        check(sprayer_app.diag().page == "Fúvókák", "érintőgomb: a FÚVÓKÁK egység");
        auto step_check = [&](std::uint16_t key, const char *page, const char *what) {
            press(key);
            wait_for([] { return false; }, step, 1);
            check(sprayer_app.diag().page == page, what);
        };
        step_check(vt::K_NOZ_SET, "Beállítás", "softkey: fúvóka beállítás");
        step_check(vt::K_BACK, "Fúvókák", "vissza: a FÚVÓKÁK egységbe");
        step_check(vt::K_DIAGRAM, "Fúvókaváltás diagram", "softkey: diagram");
        step_check(vt::K_COMBOS, "Beállítás", "softkey (diagram): kombinációk");
        step_check(vt::K_BACK, "Fúvókaváltás diagram", "vissza: a diagramra");
        step_check(vt::K_BACK, "Fúvókák", "vissza: a FÚVÓKÁK egységbe");
        step_check(vt::K_BACK, "Beállítás-csoport", "vissza: a csoportba");
        press(vt::K_BACK);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Menü", "vissza: a menübe");
        press(vt::K_GR_RATE);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Beállítás", "egyoldalas csoport (Kijuttatás) közvetlenül az oldalt nyitja");
        press(vt::K_BACK);
        wait_for([] { return false; }, step, 1);
        check(sprayer_app.diag().page == "Menü", "vissza: egyoldalas csoportból a menübe");
        press(vt::K_BACK);
        wait_for([] { return false; }, step, 1);
    }

    // --- szakasz előre/hátra eltolás → a DDOP-ban a szakasz X eltolása
    const unsigned uploads_x = sprayer_app.diag().ddop_uploads;
    {
        std::lock_guard<std::mutex> g(shared.lock);
        shared.core.set_param(sprayer::P_sec_x3, 0.5f);
    }
    check(wait_for([&] { return sprayer_app.diag().ddop_uploads > uploads_x && sprayer_app.diag().tc_connected; },
                   step, 40),
          "szakasz eltolás után a DDOP újratöltődött");
    {
        isobus::DeviceDescriptorObjectPool parsed(4);
        // a tárolt adat elején a TC parancsbájt is ott lehet: a pool a "DVC" objektummal kezdődik
        std::vector<std::uint8_t> bin = tc.ddop;
        for (std::size_t k = 0; k + 3 <= bin.size() && k < 4; ++k)
            if (bin[k] == 'D' && bin[k + 1] == 'V' && bin[k + 2] == 'C') {
                bin.erase(bin.begin(), bin.begin() + static_cast<std::ptrdiff_t>(k));
                break;
            }
        std::vector<std::int32_t> xs;
        const bool parsed_ok = parsed.deserialize_binary_object_pool(bin);
        if (parsed_ok) {
            for (std::uint16_t i = 0; i < parsed.size(); ++i) {
                auto o = parsed.get_object_by_index(i);
                auto prop = std::dynamic_pointer_cast<isobus::task_controller_object::DevicePropertyObject>(o);
                if (prop && prop->get_ddi() == static_cast<std::uint16_t>(isobus::DataDescriptionIndex::DeviceElementOffsetX) &&
                    prop->get_designator() == "X")
                    xs.push_back(prop->get_value());
            }
        }
        // függesztett gép: a keret 1,0 m-rel a hárompont mögött (−1000 mm); a 3. szakasz 0,5 m-rel előrébb
        const bool ok = xs.size() == 5 && xs[0] == -1000 && xs[2] == -500 && xs[4] == -1000;
        std::printf("       szakaszok X eltolása (mm):");
        for (auto x : xs) std::printf(" %d", x);
        std::printf("\n");
        check(ok, "DDOP: a 3. szakasz X eltolása −500 mm, a többi −1000 mm");
    }

    const auto d = sprayer_app.diag();
    std::printf("\nVT parancsok: %u elküldve, %u sikertelen\n", d.vt_cmd_sent, d.vt_cmd_failed);
    isobus::CANHardwareInterface::stop();
    std::printf("%s (%d hiba)\n", failures ? "SZIMULÁCIÓ: HIBA" : "SZIMULÁCIÓ: MINDEN RENDBEN", failures);
    std::cout.flush();
    std::fflush(stdout);
    std::_Exit(failures ? 1 : 0); // a könyvtár háttérszálai miatt gyors kilépés
}
