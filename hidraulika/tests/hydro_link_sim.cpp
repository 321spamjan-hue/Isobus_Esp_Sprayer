// Permetezővezérlő ↔ hidraulikamodul kapcsolat szimulációja virtuális CAN-en (AgIsoStack++).
// 0. csatorna: a permetezővezérlő (Rate Control NAME) + HydroLink; 1. csatorna: a modul (ModuleLink + Controller).
#include "hydro/hydro.hpp"
#include "hydro/link.hpp"
#include "hydro_link.hpp"
#include "module_link.hpp"
#include "sprayer/vt_ids.hpp"
#include "vt_sink.hpp"
#include "vt_ui.hpp"

#include "isobus/hardware_integration/can_hardware_interface.hpp"
#include "isobus/hardware_integration/virtual_can_plugin.hpp"
#include "isobus/isobus/can_NAME.hpp"
#include "isobus/isobus/can_internal_control_function.hpp"
#include "isobus/isobus/can_network_manager.hpp"
#include "isobus/utility/system_timing.hpp"

#include <chrono>
#include <cstdio>
#include <mutex>
#include <string>
#include <thread>

using namespace std::chrono_literals;

namespace {
int failures = 0;
#define CHECK(c)                                                           \
    do {                                                                   \
        if (!(c)) {                                                        \
            ++failures;                                                    \
            std::printf("  HIBA %s:%d: %s\n", __FILE__, __LINE__, #c);     \
        }                                                                  \
    } while (0)

struct Module {
    std::mutex lock;
    hydro::Controller ctl;
    hydro::link::CommandApplier applier;
    hydro::ModuleLink link;
    std::uint8_t ver = 0;
};

std::uint32_t now() { return isobus::SystemTiming::get_timestamp_ms(); }

/// mindkét oldal ciklusa dt ms-onként, összesen ms ideig
void run(Module &m, app::HydroLink &ctrl, std::uint32_t ms, app::VtUi *ui = nullptr) {
    for (std::uint32_t t = 0; t < ms; t += 10) {
        if (ui) ui->hydro_tick();
        std::this_thread::sleep_for(10ms);
        const std::uint32_t n = now();
        hydro::link::ModuleState st;
        hydro::Config cfg;
        {
            std::lock_guard<std::mutex> g(m.lock);
            if (!m.link.controller_seen(n)) m.applier.link_lost(m.ctl);
            m.ctl.tick(n, hydro::Inputs{});
            st = hydro::link::state_of(m.ctl, false, true, m.link.controller_seen(n), m.ver);
            cfg = m.ctl.config();
        }
        m.link.update(n, st, cfg, m.ver);
        ctrl.update(n);
    }
}

bool json_has(const std::string &j, const char *s) { return j.find(s) != std::string::npos; }
} // namespace

int main() {
    isobus::CANHardwareInterface::set_number_of_can_channels(2);
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(0, std::make_shared<isobus::VirtualCANPlugin>("hydro"));
    isobus::CANHardwareInterface::assign_can_channel_frame_handler(1, std::make_shared<isobus::VirtualCANPlugin>("hydro"));
    if (!isobus::CANHardwareInterface::start()) return 3;
    std::this_thread::sleep_for(100ms);

    // permetezővezérlő
    isobus::NAME name(0);
    name.set_arbitrary_address_capable(true);
    name.set_industry_group(2);
    name.set_device_class(6);
    name.set_function_code(static_cast<std::uint8_t>(isobus::NAME::Function::RateControl));
    name.set_identity_number(0x1A5E1);
    name.set_manufacturer_code(0);
    auto ecu = isobus::CANNetworkManager::CANNetwork.create_internal_control_function(name, 0, 0x80);
    app::HydroLink ctrl(ecu, 0);

    // hidraulikamodul: emelés (tekercses) + 2 szelepes nyitás + egy szabad funkció
    Module m;
    hydro::Config cfg = hydro::default_config();
    cfg.enabled = 1;
    cfg.lock_fold_speed = 0;
    cfg.f[hydro::LIFT].ctrl = 1, cfg.f[hydro::LIFT].out[0] = 1, cfg.f[hydro::LIFT].out[1] = 2;
    cfg.fold_valves = 2;
    cfg.f[hydro::FOLD1].ctrl = 2, cfg.f[hydro::FOLD1].out[0] = 3;
    cfg.f[hydro::FOLD2].ctrl = 2, cfg.f[hydro::FOLD2].out[0] = 4;
    cfg.f[hydro::AUX1].ctrl = 2, cfg.f[hydro::AUX1].out[0] = 5;
    std::snprintf(cfg.f[hydro::AUX1].name, sizeof(cfg.f[hydro::AUX1].name), "Markerkar");
    CHECK(hydro::validate(cfg).empty());
    m.ctl.configure(cfg);
    m.ver = hydro::config_version(cfg);
    m.link.on_command = [&m](const hydro::link::Command &c, std::uint32_t) {
        std::lock_guard<std::mutex> g(m.lock);
        m.applier.apply(m.ctl, c, now());
    };
    hydro::ModuleLink::Options o;
    o.can_channel = 1;
    CHECK(m.link.start(o));

    // címfoglalás (~250 ms) + kapcsolódás + funkciólista
    run(m, ctrl, 2500);
    CHECK(ecu->get_address_valid());
    CHECK(m.link.address_claimed());
    CHECK(ctrl.connected());
    CHECK(m.link.controller_seen(now()));
    std::string j = ctrl.json();
    CHECK(json_has(j, "\"link\":true"));
    CHECK(json_has(j, "\"list\":true"));
    CHECK(json_has(j, "\"n\":\"Markerkar\""));
    CHECK(json_has(j, "\"n\":\"Külső tagok\""));
    CHECK(json_has(j, "\"fold\":{\"n\":2,\"c\":true"));

    // emelés fel: a vezérlőn nyomva tartva (a web 100 ms-onként ismétli)
    for (int i = 0; i < 6; ++i) {
        ctrl.hold(hydro::LIFT, 0);
        run(m, ctrl, 100);
    }
    {
        std::lock_guard<std::mutex> g(m.lock);
        CHECK(m.ctl.outputs() == 0x01);
    }
    CHECK(json_has(ctrl.json(), "\"k\":\"lift\",\"n\":\"Keretemelés\",\"d\":[\"Fel\",\"Le\"],\"c\":true,\"ctrl\":1,\"stage\":0,\"mv\":0"));
    // felengedés: a modulon gyorsan (nem várja ki a 300 ms-ot)
    ctrl.release(hydro::LIFT, 0);
    run(m, ctrl, 60);
    {
        std::lock_guard<std::mutex> g(m.lock);
        CHECK(m.ctl.outputs() == 0);
    }

    // teljes nyitás: a belső tagok előbb (végállás nélkül a max. idő után lépne tovább)
    for (int i = 0; i < 4; ++i) {
        ctrl.hold(hydro::FOLD_ALL, 0);
        run(m, ctrl, 100);
    }
    {
        std::lock_guard<std::mutex> g(m.lock);
        CHECK(m.ctl.outputs() == 0x04);
        CHECK(m.ctl.fold_all_stage() == 1);
    }
    // a vezérlő „lefagy” (nem küld többet nyomva tartást): a modulon legkésőbb 300 ms múlva megáll
    run(m, ctrl, 450);
    {
        std::lock_guard<std::mutex> g(m.lock);
        CHECK(m.ctl.outputs() == 0);
    }

    // STOP a vezérlőről
    ctrl.hold(hydro::AUX1, 1);
    run(m, ctrl, 100);
    ctrl.stop();
    run(m, ctrl, 100);
    {
        std::lock_guard<std::mutex> g(m.lock);
        CHECK(m.ctl.stopped());
        CHECK(m.ctl.outputs() == 0);
    }
    CHECK(json_has(ctrl.json(), "\"stop\":true"));

    // beállítás-változás a modulon: új funkciólista
    cfg.f[hydro::TILT].ctrl = 2, cfg.f[hydro::TILT].out[0] = 6;
    {
        std::lock_guard<std::mutex> g(m.lock);
        m.ctl.configure(cfg);
        m.ver = hydro::config_version(cfg);
    }
    run(m, ctrl, 1500);
    j = ctrl.json();
    CHECK(json_has(j, "\"k\":\"tilt\",\"n\":\"Keretbillentés\",\"d\":[\"Balra\",\"Jobbra\"],\"c\":true"));

    // ---------------------------------------------------------------- VT: Hidraulika oldal + AUX-N
    {
        app::Shared shared;
        auto scr = std::make_unique<app::VirtualScreen>(vt::DM_MAIN);
        app::VirtualScreen *screen = scr.get();
        app::VtUi ui(shared, std::move(scr));
        ui.set_hydro(&ctrl);
        auto snap = [&shared] {
            app::Snapshot s;
            std::lock_guard<std::mutex> g(shared.lock);
            s.st = shared.core.status();
            s.set = shared.core.settings();
            s.per = shared.core.persistent();
            s.out = shared.core.outputs();
            return s;
        };
        auto has = [screen](std::uint16_t id, unsigned v) {
            const std::string j = screen->json(vt::POOL_VERSION);
            return j.find("\"" + std::to_string(id) + "\":" + std::to_string(v)) != std::string::npos;
        };
        screen->touch();
        ui.update(snap());
        CHECK(has(vt::OP_K_HYD, vt::KPIC_HYDRO_HYD));   // a főlap 3. lapján megjelent a Hidraulika gomb
        ui.on_softkey(vt::K_HYD, 0);
        ui.update(snap());
        CHECK(std::string(ui.page_name()) == "Hidraulika");
        // sorrend: nyitás (mind), emelés, billentés, nyitószelepek, …, szabad funkció
        CHECK(has(vt::OP_K_HY[0], vt::KPIC_HYDRO_FOLD_ALL_OPEN));
        CHECK(has(vt::OP_K_HY[1], vt::KPIC_HYDRO_FOLD_ALL_CLOSE));
        CHECK(has(vt::OP_K_HY[2], vt::KPIC_HYDRO_LIFT_UP));
        CHECK(has(vt::OP_K_HY[4], vt::KPIC_HYDRO_TILT_LEFT));
        CHECK(has(vt::OP_K_HY[6], vt::KPIC_HYDRO_FOLD_INNER_OPEN));   // 2 szelepes: belső tagok
        CHECK(has(vt::OP_K_HPAGE, vt::KPIC_HYDRO_PAGE_1_2));
        // emelés fel a softkey-jel: lenyomás, „nyomva” 200 ms-onként, elengedés
        ui.on_softkey(vt::K_HY[2], 1);
        for (int i = 0; i < 4; ++i) {
            run(m, ctrl, 200, &ui);
            ui.on_softkey(vt::K_HY[2], 2);
        }
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0x01);
        }
        ui.update(snap());
        CHECK(has(vt::OP_HREAR, vt::HYD_REAR[1]));   // hátulnézet: emelés nyíllal
        ui.on_softkey(vt::K_HY[2], 0);
        run(m, ctrl, 80, &ui);
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0);
        }
        // AUX-N: emelés le (nyomva); az eszköz ismétli a „nyomva” állapotot, majd elhallgat → 1 s után elenged
        const auto aux_down = static_cast<std::uint16_t>(vt::HYD_KEY_BASE + hydro::LIFT * 2 + 1);
        ui.on_softkey(aux_down, 1);
        run(m, ctrl, 200, &ui);
        ui.on_softkey(aux_down, 2);
        run(m, ctrl, 100, &ui);
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0x02);
        }
        run(m, ctrl, 1200, &ui);
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0);
        }
        CHECK(ui.key_pressed() >= 2 && ui.key_held() >= 4);
        // lapozás: a 2. lapon a szabad funkció (Markerkar) és a billentés
        ui.on_softkey(vt::K_HPAGE, 0);
        ui.update(snap());
        CHECK(has(vt::OP_K_HPAGE, vt::KPIC_HYDRO_PAGE_2_2));
        CHECK(has(vt::OP_K_HY[0], vt::KPIC_HYDRO_FOLD_OUTER_OPEN));
        CHECK(has(vt::OP_K_HY[2], vt::KPIC_HYDRO_AUX1_A));
    }

    // ---------------------------------------------------------------- terminál „még nyomva” üzenet nélkül
    {
        app::Shared shared;
        auto scr = std::make_unique<app::VirtualScreen>(vt::DM_MAIN);
        app::VirtualScreen *screen = scr.get();
        app::VtUi ui(shared, std::move(scr));
        ui.set_hydro(&ctrl);
        screen->touch();
        ui.on_softkey(vt::K_HYD, 0);
        ui.update(app::Snapshot{});
        ui.on_softkey(vt::K_HY[2], 1);   // emelés fel: csak lenyomás, utána semmi az elengedésig
        run(m, ctrl, 2500, &ui);
        screen->touch();
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0x01);   // nem engedett el magától
        }
        ui.on_softkey(vt::K_HY[2], 0);
        run(m, ctrl, 80, &ui);
        {
            std::lock_guard<std::mutex> g(m.lock);
            CHECK(m.ctl.outputs() == 0);
        }
    }

    isobus::CANHardwareInterface::stop();
    std::printf("%s hydro_link_sim\n", failures ? "[HIBA]" : "[ OK ]");
    return failures ? 1 : 0;
}
