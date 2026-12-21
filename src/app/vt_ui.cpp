#include "vt_ui.hpp"

#include "hydro_link.hpp"
#include "hydro/hydro.hpp"

#include "sprayer/hw_map.hpp"
#include "sprayer/nozzles.hpp"
#include "sprayer/vt_ids.hpp"

#include "isobus/isobus/isobus_virtual_terminal_client.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <string>

namespace app {
namespace {
using VT = isobus::VirtualTerminalClient;
using sprayer::AlarmId;
using sprayer::ParamKind;
using sprayer::PARAMS;

// VT 16 színű paletta indexei
constexpr std::uint8_t C_WHITE = 1, C_GREEN = 2, C_GREY = 8, C_BLUE = 9, C_RED = 12, C_NAVY = 15;

enum Cmd : std::uint32_t { CMD_NUM = 1, CMD_SHOW = 2, CMD_FILL = 3, CMD_SIZE = 4, CMD_POS = 5, CMD_MASK = 6, CMD_SK = 7 };
/// Gyorsítótár-kulcs: parancs + objektum (pozíciónál a gyerek objektum – egy gyerek egy szülőben van).
constexpr std::uint32_t key(Cmd c, std::uint16_t id) { return (static_cast<std::uint32_t>(c) << 16) | id; }

std::int32_t raw_offset(const sprayer::ParamDef &d) {
    return d.min < 0.0f ? static_cast<std::int32_t>(std::lround(d.min / d.step)) : 0;
}

/// mérnöki érték → VT nyers érték (azonos a generate_pool.py raw_scale() képletével)
std::uint32_t to_raw(const sprayer::ParamDef &d, float value) {
    if (d.kind == ParamKind::Enum || d.kind == ParamKind::Bool) return static_cast<std::uint32_t>(std::lround(value));
    const long raw = std::lround(value / d.step) - raw_offset(d);
    return raw < 0 ? 0u : static_cast<std::uint32_t>(raw);
}

float from_raw(const sprayer::ParamDef &d, std::uint32_t raw) {
    if (d.kind == ParamKind::Enum || d.kind == ParamKind::Bool) return static_cast<float>(raw);
    return (static_cast<float>(static_cast<std::int32_t>(raw)) + static_cast<float>(raw_offset(d))) * d.step;
}

std::uint32_t custom_raw(const vt::CustomInput &c, float value) {
    const long raw = std::lround(value / c.step);
    return raw < 0 ? 0u : static_cast<std::uint32_t>(raw);
}

std::uint32_t clamp_u(double v, double hi = 4.0e9) {
    if (!(v > 0.0)) return 0;
    return v > hi ? static_cast<std::uint32_t>(hi) : static_cast<std::uint32_t>(std::lround(v));
}

std::int64_t now_ms() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

constexpr std::uint16_t NONE = 0xFFFF;   // üres objektummutató (a softkey helye üres marad)
constexpr std::int64_t PAGE_RETURN_MS = 15000;

/// A főlap 1. lapjának bal 4 gombja: egyenkénti szakaszgomb (true) vagy léptető (false).
bool slots_individual(const sprayer::Settings &s) {
    if (s.sec_keys == 1) return true;
    if (s.sec_keys == 2) return false;
    return sprayer::section_count(s) <= 4;
}

std::uint16_t speed_icon(sprayer::SpeedSource s) {
    using sprayer::SpeedSource;
    switch (s) {
    case SpeedSource::Wheel: return vt::PIC_B_SRC_WHEEL;
    case SpeedSource::IsobusGround:
    case SpeedSource::Nmea: return vt::PIC_B_SRC_GPS;
    case SpeedSource::IsobusWheel:
    case SpeedSource::IsobusMachine: return vt::PIC_B_SRC_TRACTOR;
    case SpeedSource::Simulated: return vt::PIC_B_SRC_SIM;
    default: return vt::PIC_B_SRC_NONE;
    }
}
} // namespace

namespace {
class RealVtSink final : public VtSink {
public:
    explicit RealVtSink(std::shared_ptr<VT> c) : c_(std::move(c)) {}
    bool connected() const override { return c_->get_is_connected(); }
    bool numeric(std::uint16_t id, std::uint32_t v) override { return c_->send_change_numeric_value(id, v); }
    bool hide_show(std::uint16_t id, bool show) override {
        return c_->send_hide_show_object(id, show ? VT::HideShowObjectCommand::ShowObject
                                                  : VT::HideShowObjectCommand::HideObject);
    }
    bool fill_colour(std::uint16_t id, std::uint8_t colour) override {
        return c_->send_change_fill_attributes(id, VT::FillType::FillWithSpecifiedColourInFillColourAttribute, colour,
                                               0xFFFF);
    }
    bool string_value(std::uint16_t id, const std::string &s) override { return c_->send_change_string_value(id, s); }
    bool active_mask(std::uint16_t mask) override { return c_->send_change_active_mask(vt::WORKING_SET, mask); }
    bool softkey_mask(std::uint16_t dm, std::uint16_t sk) override {
        return c_->send_change_softkey_mask(VT::MaskType::DataMask, dm, sk);
    }
    bool size(std::uint16_t id, std::uint16_t w, std::uint16_t h) override { return c_->send_change_size_command(id, w, h); }
    bool position(std::uint16_t parent, std::uint16_t child, std::int16_t x, std::int16_t y) override {
        return c_->send_change_child_position(child, parent, static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y));
    }
    float scale() const override {
        const unsigned w = c_->get_number_x_pixels();
        return w > 0 ? static_cast<float>(w) / static_cast<float>(vt::DESIGN_MASK_PX) : 1.0f;
    }

private:
    std::shared_ptr<VT> c_;
};
} // namespace

std::unique_ptr<VtSink> make_real_vt_sink(std::shared_ptr<isobus::VirtualTerminalClient> client) {
    return std::make_unique<RealVtSink>(std::move(client));
}

VtUi::VtUi(Shared &shared, std::unique_ptr<VtSink> sink) : shared_(shared), sink_(std::move(sink)) {
    page_mask_ = vt::DM_MAIN;
}

void VtUi::attach(isobus::VirtualTerminalClient &client) {
    client.get_vt_soft_key_event_dispatcher().add_listener([this](const VT::VTKeyEvent &e) {
        on_softkey(e.objectID, static_cast<std::uint8_t>(e.keyEvent));
    });
    client.get_vt_button_event_dispatcher().add_listener([this](const VT::VTKeyEvent &e) {
        on_button(e.objectID, static_cast<std::uint8_t>(e.keyEvent));
    });
    client.get_vt_change_numeric_value_event_dispatcher().add_listener(
        [this](const VT::VTChangeNumericValueEvent &e) { on_numeric(e.objectID, e.value); });
}

const char *VtUi::page_name() const {
    if (alarm_shown_) return "Riasztás";
    switch (static_cast<Page>(page_.load())) {
    case Page::Main: return "Főképernyő";
    case Page::Sections: return "Szakaszok";
    case Page::Info: return "Számlálók";
    case Page::Menu: return "Menü";
    case Page::Settings: return "Beállítás";
    case Page::Group: return "Beállítás-csoport";
    case Page::Tank: return "Tartály";
    case Page::Nozzles: return "Fúvókák";
    case Page::NozDiag: return "Fúvókaváltás diagram";
    case Page::Hydro: return "Hidraulika";
    default: return "?";
    }
}

void VtUi::go(Page page, std::uint16_t mask) {
    page_ = static_cast<std::uint8_t>(page);
    switch (page) {
    case Page::Main: page_mask_ = vt::DM_MAIN; break;
    case Page::Sections: page_mask_ = vt::DM_SECTIONS; break;
    case Page::Info: page_mask_ = vt::DM_INFO; break;
    case Page::Menu: page_mask_ = vt::DM_MENU; break;
    case Page::Tank: page_mask_ = vt::DM_TANK; break;
    case Page::Nozzles: page_mask_ = vt::DM_NOZZLES; break;
    case Page::NozDiag: page_mask_ = vt::DM_NOZDIAG; break;
    case Page::Hydro: page_mask_ = vt::DM_HYDRO; break;
    default: page_mask_ = mask; break;
    }
}

void VtUi::open_page(int i) {
    if (i < 0 || i >= static_cast<int>(sizeof(vt::PAGES) / sizeof(vt::PAGES[0]))) return;
    group_ = vt::PAGES[i].group;
    if (vt::PAGES[i].mask == vt::DM_NOZZLES) {   // a FÚVÓKÁK egység (nem paraméteroldal)
        settings_page_ = -1;
        nozzles_from_menu_ = true;
        go(Page::Nozzles);
        return;
    }
    settings_page_ = i;
    go(Page::Settings, vt::PAGES[i].mask);
}

void VtUi::open_group(int g) {
    if (g < 0 || g >= static_cast<int>(sizeof(vt::GROUPS) / sizeof(vt::GROUPS[0]))) return;
    group_ = g;
    if (vt::GROUPS[g].mask == 0) {   // egyoldalas csoport: rögtön az oldal
        open_page(vt::GROUPS[g].first_page);
        return;
    }
    settings_page_ = -1;
    go(Page::Group, vt::GROUPS[g].mask);
}

// ----------------------------------------------------------------------------- események
void VtUi::on_softkey(std::uint16_t id, std::uint8_t activation) {
    const auto act = static_cast<VT::KeyActivationCode>(activation);
    const bool pressed = act == VT::KeyActivationCode::ButtonPressedOrLatched;
    const bool held = act == VT::KeyActivationCode::ButtonStillHeld;
    const bool released = act == VT::KeyActivationCode::ButtonUnlatchedOrReleased ||
                          act == VT::KeyActivationCode::ButtonPressAborted;
    std::lock_guard<std::recursive_mutex> lk(mx_);
    std::lock_guard<std::mutex> g(shared_.lock);
    sprayer::Sprayer &c = shared_.core;
    last_key_ms_ = now_ms();
    ++key_ev_[pressed ? 0 : (held ? 1 : 2)];
    const auto &S = c.settings();
    const int rows = sprayer::holder_rows(S);

    // +/- : automata módban előírt érték léptetés, kézi módban a szabályzó mozgatása
    if (id == vt::K_PLUS || id == vt::K_MINUS) {
        const int dir = id == vt::K_PLUS ? +1 : -1;
        if (c.status().auto_mode) {
            if (pressed) c.rate_step(dir);
        } else if (pressed) {
            c.manual_step(dir);
        } else if (held) {
            c.manual_hold(dir);
        } else if (released) {
            c.manual_hold(0);
        }
        return;
    }
    // hidraulika: nyomva tartásos funkciók (Hidraulika oldal softkey-jei, AUX-N)
    if (hydro_key(id, pressed, held, released)) return;
    if (!released || act == VT::KeyActivationCode::ButtonPressAborted) return;

    const int n = sprayer::section_count(S);
    for (int i = 0; i < 4; ++i) {
        if (id == vt::K_SLOT[i]) {   // a főlap 1. lapjának bal 4 gombja
            if (slots_individual(S)) {
                if (i < n) c.toggle_section(i);
            } else if (i == 0) c.sections_from_left(true);
            else if (i == 1) c.sections_from_left(false);
            else if (i == 2) c.sections_from_right(false);
            else c.sections_from_right(true);
            return;
        }
    }
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) {
        if (id == vt::K_SEC[i]) {
            if (i < n) c.toggle_section(i);
            return;
        }
    }
    for (int i = 0; i < static_cast<int>(sizeof(vt::PAGES) / sizeof(vt::PAGES[0])); ++i) {
        if (vt::PAGES[i].key && id == vt::PAGES[i].key) {
            open_page(i);
            return;
        }
    }
    for (int g = 0; g < static_cast<int>(sizeof(vt::GROUPS) / sizeof(vt::GROUPS[0])); ++g) {
        if (id == vt::GROUPS[g].key) {
            open_group(g);
            return;
        }
    }
    for (int r = 0; r < 4; ++r) {
        if (id == vt::K_NOZ[r]) {
            if (r >= rows) return;
            c.nozzle_toggle(r);
            return;
        }
    }
    const Page cur = static_cast<Page>(page_.load());
    switch (id) {
    case vt::K_MASTER: c.toggle_master(); break;
    case vt::K_MODE: c.toggle_auto(); break;
    case vt::K_SECTIONS: go(Page::Sections); break;
    case vt::K_PRESET: c.cycle_preset(); break;
    case vt::K_INFO: go(Page::Info); break;
    case vt::K_MENU: go(Page::Menu); break;
    case vt::K_PAGE_NEXT: main_sk_page_ = (main_sk_page_.load() + 1) % 3; break;
    case vt::K_NOZZLES:
        if (rows > 1) {
            nozzles_from_menu_ = false;
            go(Page::Nozzles);
        }
        break;
    case vt::K_DIAGRAM: go(Page::NozDiag); break;
    case vt::K_NOZ_SET: open_page(vt::PAGE_NOZZLES); break;
    case vt::K_COMBOS: open_page(vt::PAGE_COMBOS); break;
    case vt::K_DROP_PLUS:
        if (rows > 1) c.droplet_step(+1);
        break;
    case vt::K_DROP_MINUS:
        if (rows > 1) c.droplet_step(-1);
        break;
    case vt::K_LIGHT: c.toggle_light(); break;
    case vt::K_GREASE: c.grease_cycle(); break;
    case vt::K_TANK: go(Page::Tank); break;
    case vt::K_HYD: go(Page::Hydro); break;
    case vt::K_HPAGE: hpage_ = (hpage_.load() + 1) % std::max(1, hpages_); break;
    case vt::K_RATE_RESET: c.rate_offset_reset(); break;
    case vt::K_NOZ_AUTO: c.nozzle_auto(); break;
    case vt::K_L_CLOSE: c.sections_from_left(true); break;
    case vt::K_L_OPEN: c.sections_from_left(false); break;
    case vt::K_R_CLOSE: c.sections_from_right(true); break;
    case vt::K_R_OPEN: c.sections_from_right(false); break;
    case vt::K_EDGE_L:
        if (S.edge_l_mode == 1) c.toggle_edge(0);
        break;
    case vt::K_EDGE_R:
        if (S.edge_r_mode == 1) c.toggle_edge(1);
        break;
    case vt::K_PZERO: c.pressure_zero(); break;
    case vt::K_BACK:
        if (cur == Page::Settings && settings_page_.load() >= 0 &&
            vt::PAGES[settings_page_.load()].parent == vt::PAGE_PARENT_NOZ) {
            settings_page_ = -1;
            go(Page::Nozzles);   // fúvóka beállítás → a FÚVÓKÁK egység
        } else if (cur == Page::Settings && settings_page_.load() >= 0 &&
                   vt::PAGES[settings_page_.load()].parent == vt::PAGE_PARENT_DIAG) {
            settings_page_ = -1;
            go(Page::NozDiag);   // kombinációk → a diagram
        } else if (cur == Page::NozDiag) {
            go(Page::Nozzles);
        } else if (cur == Page::Nozzles) {
            const int g = vt::PAGES[vt::PAGE_NOZ_UNIT].group;
            if (nozzles_from_menu_ && vt::GROUPS[g].mask) {
                group_ = g;
                go(Page::Group, vt::GROUPS[g].mask);
            } else {
                go(Page::Main);
            }
        } else if (cur == Page::Settings) {
            // oldal → a csoport almenüje (ha több oldalas) → beállítások
            const int g = group_.load();
            if (g >= 0 && vt::GROUPS[g].mask) {
                settings_page_ = -1;
                go(Page::Group, vt::GROUPS[g].mask);
            } else {
                go(Page::Menu);
            }
        } else if (cur == Page::Group) {
            go(Page::Menu);
        } else {
            go(Page::Main);
        }
        break;
    case vt::K_SEC_ALL: {
        const std::uint16_t all = static_cast<std::uint16_t>((1u << n) - 1u);
        c.set_all_sections((c.status().section_manual & all) != all);
        break;
    }
    case vt::K_SEC_AUTO: c.set_param(sprayer::P_tc_sec, c.settings().tc_sec ? 0.0f : 1.0f); break;
    case vt::K_RESET_DAY: c.reset_day(); break;
    case vt::K_EQUAL: c.set_param(sprayer::P_sec_equal, 1.0f); break;
    case vt::K_TANK_FULL: c.tank_fill_full(); break;
    case vt::K_TANK_EMPTY: c.tank_set(0.0f); break;
    case vt::K_FCAL_START: c.flow_cal_start(); break;
    case vt::K_FCAL_STOP: c.flow_cal_stop(); break;
    case vt::K_FCAL_SAVE: c.flow_cal_save(); break;
    case vt::K_FCAL_CANCEL: c.flow_cal_cancel(); break;
    case vt::K_WCAL_START: c.wheel_cal_start(); break;
    case vt::K_WCAL_STOP: c.wheel_cal_stop(); break;
    case vt::K_WCAL_SAVE: c.wheel_cal_save(); break;
    case vt::K_WCAL_CANCEL: c.wheel_cal_cancel(); break;
    case vt::K_ACK:
        c.ack_alarms();
        alarm_shown_ = false;
        page_ = page_before_alarm_.load();
        page_mask_ = mask_before_alarm_.load();
        break;
    default: break;
    }
}

void VtUi::on_button(std::uint16_t id, std::uint8_t activation) {
    if (static_cast<VT::KeyActivationCode>(activation) != VT::KeyActivationCode::ButtonUnlatchedOrReleased) return;
    std::lock_guard<std::recursive_mutex> lk(mx_);
    last_key_ms_ = now_ms();
    for (int g = 0; g < static_cast<int>(sizeof(vt::GROUPS) / sizeof(vt::GROUPS[0])); ++g)
        if (id == vt::GROUPS[g].button) {
            open_group(g);
            return;
        }
    for (int i = 0; i < static_cast<int>(sizeof(vt::PAGES) / sizeof(vt::PAGES[0])); ++i)
        if (vt::PAGES[i].button && id == vt::PAGES[i].button) {
            open_page(i);
            return;
        }
}

void VtUi::on_numeric(std::uint16_t id, std::uint32_t value) {
    std::lock_guard<std::recursive_mutex> lk(mx_);
    sink_->input_echo(id, value);
    std::lock_guard<std::mutex> g(shared_.lock);
    sprayer::Sprayer &c = shared_.core;
    // a VT már kijelzi az új értéket: a gyorsítótár is ezt tudja, így csak akkor küldünk vissza,
    // ha a vezérlő korrigálta (pl. tartományra vágás)
    remember(key(CMD_NUM, id), value);
    if (id >= vt::VT_INPUT_BASE && id < vt::VT_INPUT_BASE + sprayer::PARAM_COUNT) {
        const auto pid = static_cast<std::uint16_t>(id - vt::VT_INPUT_BASE);
        c.set_param(pid, from_raw(PARAMS[pid], value));
        return;
    }
    const auto &st = c.status();
    if (id == vt::VT_IN_TANK_NEW_DEF.id) c.tank_set(value * vt::VT_IN_TANK_NEW_DEF.step);
    else if (id == vt::VT_IN_CAL_BEFORE_DEF.id)
        c.flow_cal_set_weights(value * vt::VT_IN_CAL_BEFORE_DEF.step, st.flow_cal.weight_after_kg);
    else if (id == vt::VT_IN_CAL_AFTER_DEF.id)
        c.flow_cal_set_weights(st.flow_cal.weight_before_kg, value * vt::VT_IN_CAL_AFTER_DEF.step);
    else if (id == vt::VT_IN_CAL_LITERS_DEF.id) c.flow_cal_set_liters(value * vt::VT_IN_CAL_LITERS_DEF.step);
    else if (id == vt::VT_IN_WCAL_DIST_DEF.id) c.wheel_cal_set_distance(value * vt::VT_IN_WCAL_DIST_DEF.step);
    else if (id == vt::VT_IN_WCAL_PULSES_DEF.id) c.wheel_cal_set_pulses(value);
}

// ----------------------------------------------------------------------------- küldés
bool VtUi::cached(std::uint32_t k, std::uint32_t v) const {
    const auto it = std::lower_bound(cache_.begin(), cache_.end(), k,
                                     [](const std::pair<std::uint32_t, std::uint32_t> &e, std::uint32_t x) { return e.first < x; });
    return it != cache_.end() && it->first == k && it->second == v;
}
void VtUi::remember(std::uint32_t k, std::uint32_t v) {
    const auto it = std::lower_bound(cache_.begin(), cache_.end(), k,
                                     [](const std::pair<std::uint32_t, std::uint32_t> &e, std::uint32_t x) { return e.first < x; });
    if (it != cache_.end() && it->first == k) it->second = v;
    else cache_.insert(it, {k, v});
}

int VtUi::sc(int px) const { return static_cast<int>(std::lround(px * scale_)); }

void VtUi::num(std::uint16_t id, std::int64_t value) {
    const std::uint32_t v = value < 0 ? 0u : static_cast<std::uint32_t>(value);
    const auto k = key(CMD_NUM, id);
    if (cached(k, v) || !budget_ok()) return;
    --budget_;
    if (sink_->numeric(id, v)) {
        remember(k, v);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::shown(std::uint16_t id, bool show) {
    const auto k = key(CMD_SHOW, id);
    if (cached(k, show) || !budget_ok()) return;
    --budget_;
    if (sink_->hide_show(id, show)) {
        remember(k, show);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::fill(std::uint16_t id, std::uint8_t colour) {
    const auto k = key(CMD_FILL, id);
    if (cached(k, colour) || !budget_ok()) return;
    --budget_;
    if (sink_->fill_colour(id, colour)) {
        remember(k, colour);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::size(std::uint16_t id, int w, int h) {
    const auto k = key(CMD_SIZE, id);
    const std::uint32_t v = (static_cast<std::uint32_t>(w) << 16) | static_cast<std::uint32_t>(h);
    if (cached(k, v) || !budget_ok()) return;
    --budget_;
    if (sink_->size(id, static_cast<std::uint16_t>(w), static_cast<std::uint16_t>(h))) {
        remember(k, v);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::pos(std::uint16_t parent, std::uint16_t child, int x, int y) {
    const auto k = key(CMD_POS, child);
    const std::uint32_t v = (static_cast<std::uint32_t>(x) << 16) | static_cast<std::uint32_t>(y);
    if (cached(k, v) || !budget_ok()) return;
    --budget_;
    if (sink_->position(parent, child, static_cast<std::int16_t>(x), static_cast<std::int16_t>(y))) {
        remember(k, v);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::active_mask(std::uint16_t mask) {
    const auto k = key(CMD_MASK, 0);
    if (cached(k, mask) || !budget_ok()) return;
    --budget_;
    if (sink_->active_mask(mask)) {
        remember(k, mask);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::softkeys(std::uint16_t mask, std::uint16_t sk) {
    const auto k = key(CMD_SK, mask);
    if (cached(k, sk) || !budget_ok()) return;
    --budget_;
    if (sink_->softkey_mask(mask, sk)) {
        remember(k, sk);
        ++sent_;
    } else {
        ++failed_;
    }
}

// ----------------------------------------------------------------------------- frissítés
void VtUi::update(const Snapshot &s) {
    std::lock_guard<std::recursive_mutex> lk(mx_);
    const bool connected = sink_->connected();
    if (!connected) {
        if (was_connected_) {
            cache_.clear();   // a memória felszabadul, újrakapcsolódáskor úgyis minden újra megy
            cache_.shrink_to_fit();
            str_cache_.clear();
        }
        was_connected_ = false;
        return;
    }
    if (!was_connected_) {
        // új kapcsolat (vagy újrakapcsolódás): a pool a kezdőértékekkel töltődött be,
        // minden értéket újra kell küldeni
        cache_.clear();
        cache_.reserve(512);
        str_cache_.clear();
        scale_ = sink_->scale();
        // a pool alapértékeit beírjuk a gyorsítótárba, amit a generátor ismert (pl. maszkok)
        remember(key(CMD_MASK, 0), vt::DM_MAIN);
        was_connected_ = true;
    }
    budget_ = sink_->budget();

    // riasztás felugró maszk
    if (s.st.top_alarm != AlarmId::COUNT && !alarm_shown_) {
        page_before_alarm_ = page_.load();
        mask_before_alarm_ = page_mask_.load();
        alarm_shown_ = true;
    } else if (alarm_shown_ && s.st.top_alarm == AlarmId::COUNT) {
        alarm_shown_ = false; // a hiba megszűnt
        page_ = page_before_alarm_.load();
        page_mask_ = mask_before_alarm_.load();
    }
    if (alarm_shown_) {
        num(vt::OP_ALARM_TEXT, vt::STR_ALARMBIG[static_cast<int>(s.st.top_alarm)]);
        active_mask(vt::AM_ALARM);
    } else {
        active_mask(page_mask_.load() ? page_mask_.load() : vt::DM_MAIN);
    }

    // az éppen látható oldal elemei előre, a többi a maradék keretből
    const auto pg = static_cast<Page>(page_.load());
    if (pg == Page::Sections) update_sections(s);
    if (pg == Page::Info) update_info(s);
    if (pg == Page::Settings) {
        update_inputs(s);
        update_pages(s);
    }
    if (pg == Page::Settings && page_mask_.load() == vt::DM_DIAG) update_diag(s);
    if (pg == Page::Tank) update_tank(s);
    if (pg == Page::Nozzles || pg == Page::NozDiag) update_nozzles(s);
    if (pg == Page::Hydro) update_hydro();
    update_main_keys(s);
    update_visibility(s);
    update_main(s);
    update_sections(s);
    update_info(s);
    update_inputs(s);
    update_pages(s);
    update_diag(s);
    update_tank(s);
    update_nozzles(s);
}

void VtUi::update_main(const Snapshot &s) {
    const auto &st = s.st;
    num(vt::OUT_ACT_RATE, std::lround(st.actual_rate));
    num(vt::OUT_TGT_RATE, std::lround(st.target_rate));
    num(vt::OUT_OFFSET, std::lround(st.rate_offset_pct) + 100);
    num(vt::OUT_BASE_RATE, std::lround(st.base_rate));
    num(vt::OUT_TGT_LPM, std::lround(st.target_lpm * 10.0f));
    num(vt::OUT_SPEED, std::lround(st.speed_kmh * 10.0f));
    num(vt::OUT_FLOW, std::lround(st.flow_lpm * 10.0f));
    num(vt::OP_MODE, st.reg_hold ? vt::PIC_B_HOLD : (st.auto_mode ? vt::PIC_B_AUTO : vt::PIC_B_MANUAL));
    static const std::uint16_t presets[] = {vt::PIC_B_P1, vt::PIC_B_P2, vt::PIC_B_P3};
    num(vt::OP_RATESRC, st.rate_source == sprayer::RateSource::TaskController
                            ? vt::PIC_B_TC
                            : presets[std::min<int>(2, std::max<int>(0, s.set.rate_preset))]);
    num(vt::OP_SPDSRC, speed_icon(st.speed_valid ? st.speed_src : sprayer::SpeedSource::None));
    num(vt::OP_VALVE, st.main_open ? vt::PIC_B_VALVE_OPEN : vt::PIC_B_VALVE_CLOSED);
    num(vt::OP_SECAUTO, st.sec_auto ? vt::PIC_B_SEC_AUTO : vt::PIC_B_SEC_MANUAL);
    num(vt::OP_WORK, !st.work_used ? NONE : (st.work_down ? vt::PIC_WORK_ON : vt::PIC_WORK_OFF));
    bool any_alarm = false, any_warn = false;
    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(AlarmId::COUNT); ++i) {
        if (!((st.alarms_active >> i) & 1u)) continue;
        const auto sev = sprayer::alarm_info(static_cast<AlarmId>(i)).severity;
        any_alarm |= sev == sprayer::Severity::Alarm;
        any_warn |= sev == sprayer::Severity::Warning;
    }
    num(vt::OP_ALARM, any_alarm ? vt::PIC_B_ALARM : (any_warn ? vt::PIC_B_WARNING : vt::PIC_B_OK));
    num(vt::OP_SIM, ((st.alarms_active >> static_cast<int>(AlarmId::SimulationActive)) & 1u) ? vt::PIC_B_SIM : 0xFFFF);
    // szélszóró: engedélyezve körvonal, szóráskor kitöltve
    const bool el = (st.edge_on & 1u) != 0, er = (st.edge_on & 2u) != 0;
    if (s.set.edge_l_mode) num(vt::OP_EDGE_L, el ? vt::PIC_EDGE_L_ON : vt::PIC_EDGE_L_OFF);
    if (s.set.edge_r_mode) num(vt::OP_EDGE_R, er ? vt::PIC_EDGE_R_ON : vt::PIC_EDGE_R_OFF);
    shown(vt::CONT_EDGE_L, s.set.edge_l_mode && (el || (st.edge_armed & 1u)));
    shown(vt::CONT_EDGE_R, s.set.edge_r_mode && (er || (st.edge_armed & 2u)));
    // géprajz a géptípus szerint
    num(vt::OP_MACHINE, vt::PIC_MACHINE[std::max(0, std::min(3, static_cast<int>(s.set.machine_type)))]);
    // fúvókaszínek: a dolgozó (vagy amit a gép választana) kiemelve – automata váltásnál követi
    const int rows = sprayer::holder_rows(s.set);
    const std::int32_t iso[4] = {s.set.nozzle_iso, s.set.noz_iso_b, s.set.noz_iso_c, s.set.noz_iso_d};
    for (int r = 0; r < 4; ++r) {
        shown(vt::CONT_NCHIP[r], r < rows);
        if (r >= rows) continue;
        const int ki = std::max(0, std::min(sprayer::NOZZLE_ISO_COUNT + sprayer::CP4916_COUNT - 1, static_cast<int>(iso[r])));
        fill(vt::FL_NCHIP[r], vt::ISO_COLOUR[ki]);
        shown(vt::CONT_NCHIP_CP[r], sprayer::nozzle_is_cp(ki));
        shown(vt::CONT_NCHIP_ON[r], rows == 1 ? st.main_open : ((st.noz_mask >> r) & 1u) != 0);
    }
    num(vt::BAR_TANK, std::lround(std::min(100.0f, st.tank_pct)));
    num(vt::OUT_TANK, std::lround(st.tank_l));
    num(vt::OUT_TANK_PCT, std::lround(st.tank_pct));
    num(vt::OUT_REMAIN_HA, std::lround(st.remaining_ha * 100.0f));
    num(vt::OUT_REMAIN_KM, std::lround(st.remaining_km * 100.0f));

    // állapotüzenet
    std::uint16_t msg = vt::STR_MSG_SPRAYING;
    if (st.flow_cal.state == sprayer::CalState::Running) msg = vt::STR_MSG_CALIBRATING;
    else if (st.block == sprayer::BlockReason::MasterOff) msg = vt::STR_MSG_MASTER_OFF;
    else if (st.block == sprayer::BlockReason::NoSections) msg = vt::STR_MSG_NO_SECTIONS;
    else if (st.block == sprayer::BlockReason::SpeedLow) msg = vt::STR_MSG_SPEED_LOW;
    else if (st.block == sprayer::BlockReason::NoSpeed) msg = vt::STR_MSG_NO_SPEED;
    else if (st.block == sprayer::BlockReason::WorkUp) msg = vt::STR_MSG_WORK_UP;
    else {
        int warn = -1;
        for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(AlarmId::COUNT); ++i)
            if (((st.alarms_active >> i) & 1u) &&
                sprayer::alarm_info(static_cast<AlarmId>(i)).severity != sprayer::Severity::Info) {
                warn = i;
                break;
            }
        if (warn >= 0) msg = vt::STR_ALARM[warn];
        else if (st.reg_hold) msg = vt::STR_MSG_HOLD;
        else if (!st.auto_mode) msg = vt::STR_MSG_MANUAL;
    }
    num(vt::OP_MSG, msg);
    num(vt::OUT_PWM, std::lround(st.reg.pwm_pct));
    num(vt::OUT_ERR, std::max<long>(0, std::min<long>(2000, std::lround(st.reg.error_pct) + 1000)));
    num(vt::OUT_PRESSURE, st.pressure_valid ? std::lround(st.pressure_bar * 10.0f) : 0);
    num(vt::OP_PSRC, st.pressure_measured ? vt::STR_P_MEAS : vt::STR_P_THEORY);

    // szórókeret: szakaszok arányos szélességgel
    const int n = st.section_count;
    float total = 0.0f;
    for (int i = 0; i < n; ++i) total += s.set.sec_w[i];
    if (total <= 0.0f) total = 1.0f;
    float x = 0.0f;
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) {
        if (i >= n) {
            shown(vt::CONT_SEC[i], false);
            shown(vt::CONT_DROP[i], false);
            continue;
        }
        const int px0 = static_cast<int>(std::lround(vt::BOOM_X0 + x / total * vt::BOOM_W));
        x += s.set.sec_w[i];
        const int px1 = static_cast<int>(std::lround(vt::BOOM_X0 + x / total * vt::BOOM_W));
        const int w = std::max(4, px1 - px0 - 2);
        const bool on = (st.section_on >> i) & 1u;
        const bool selected = (st.section_manual >> i) & 1u;
        std::uint8_t colour = C_WHITE;           // kikapcsolva
        if (on && st.main_open) colour = C_BLUE; // permetez
        else if (on) colour = C_GREY;            // nyitható, de a főelzáró zárva
        else if (st.main_open || (selected && st.master)) colour = C_RED; // zárva munka közben
        fill(vt::FL_SEC[i], colour);
        size(vt::RECT_SEC[i], sc(w), sc(vt::SEC_H));
        pos(vt::CONT_SEC[i], vt::RECT_SEC[i], sc(px0 + 1 - vt::BOOM_X0), 0);
        pos(vt::CONT_SEC[i], vt::OUT_SECNUM[i], sc(px0 + 5 - vt::BOOM_X0), sc(7));
        pos(vt::DM_MAIN, vt::CONT_DROP[i], sc(px0 + 1 + w / 2 - 10), sc(vt::DROP_Y));
        shown(vt::CONT_SEC[i], true);
        shown(vt::CONT_DROP[i], on && st.main_open);
    }
}

void VtUi::update_sections(const Snapshot &s) {
    const auto &st = s.st;
    const int n = st.section_count;
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) shown(vt::CONT_SECROW[i], i < n);
    static const std::uint16_t secw[sprayer::MAX_SECTIONS] = {
        vt::OUT_SECW1,  vt::OUT_SECW2,  vt::OUT_SECW3,  vt::OUT_SECW4,  vt::OUT_SECW5,  vt::OUT_SECW6,
        vt::OUT_SECW7,  vt::OUT_SECW8,  vt::OUT_SECW9,  vt::OUT_SECW10, vt::OUT_SECW11, vt::OUT_SECW12,
        vt::OUT_SECW13, vt::OUT_SECW14, vt::OUT_SECW15, vt::OUT_SECW16};
    for (int i = 0; i < n; ++i) num(secw[i], std::lround(s.set.sec_w[i] * 100.0f));
    num(vt::OUT_ACTW2, std::lround(st.active_width_m * 100.0f));
    num(vt::OP_SECMODE, s.set.section_mode ? vt::STR_DYNAMIC : vt::STR_BYPASS);
    num(vt::OP_SECAUTO_TXT, st.sec_auto ? vt::STR_YES : vt::STR_NO);
    softkeys(vt::DM_SECTIONS, vt::SK_SECTIONS[std::max(1, std::min(sprayer::MAX_SECTIONS, n)) - 1]);
}

void VtUi::update_info(const Snapshot &s) {
    const auto &d = s.per.day, &t = s.per.total;
    num(vt::OUT_DAY_AREA, clamp_u(d.area_m2 / 100.0));        // ha × 100
    num(vt::OUT_TOT_AREA, clamp_u(t.area_m2 / 100.0));
    num(vt::OUT_DAY_VOL, clamp_u(d.volume_l));
    num(vt::OUT_TOT_VOL, clamp_u(t.volume_l));
    num(vt::OUT_DAY_DIST, clamp_u(d.distance_m / 10.0));      // km × 100
    num(vt::OUT_TOT_DIST, clamp_u(t.distance_m / 10.0));
    num(vt::OUT_DAY_TIME, clamp_u(d.work_time_s / 360.0));    // óra × 10
    num(vt::OUT_TOT_TIME, clamp_u(t.work_time_s / 360.0));
    num(vt::OUT_TANK3, std::lround(s.st.tank_l));
    num(vt::OUT_REMAIN_HA2, std::lround(s.st.remaining_ha * 100.0f));
    num(vt::OUT_REMAIN_KM2, std::lround(s.st.remaining_km * 100.0f));
}

void VtUi::update_inputs(const Snapshot &s) {
    for (std::uint16_t i = 0; i < sprayer::PARAM_COUNT; ++i) {
        const auto &d = PARAMS[i];
        if (!d.vt_input_id) continue;
        num(d.vt_input_id, to_raw(d, sprayer::param_get(s.set, i)));
    }
    const auto &st = s.st;
    num(vt::VT_IN_CAL_BEFORE_DEF.id, custom_raw(vt::VT_IN_CAL_BEFORE_DEF, st.flow_cal.weight_before_kg));
    num(vt::VT_IN_CAL_AFTER_DEF.id, custom_raw(vt::VT_IN_CAL_AFTER_DEF, st.flow_cal.weight_after_kg));
    num(vt::VT_IN_CAL_LITERS_DEF.id, custom_raw(vt::VT_IN_CAL_LITERS_DEF, st.flow_cal.liters_entered));
    num(vt::VT_IN_WCAL_DIST_DEF.id, custom_raw(vt::VT_IN_WCAL_DIST_DEF, st.wheel_cal.distance_m));
    num(vt::VT_IN_WCAL_PULSES_DEF.id, st.wheel_cal.pulses);
}

void VtUi::update_pages(const Snapshot &s) {
    const auto &st = s.st;
    const int n = st.section_count;
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) shown(vt::CONT_SECW[i], i < n);
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) shown(vt::CONT_SECX[i], i < n);
    num(vt::OUT_PRESS2, st.pressure_valid ? std::lround(st.pressure_bar * 100.0f) : 0);
    num(vt::OUT_PTHEORY2, std::lround(st.pressure_theory_bar * 100.0f));
    num(vt::OUT_PVOLT, std::lround(st.pressure_v * 100.0f));
    num(vt::OP_AOG_STATE, !s.set.aog_enable ? vt::STR_TC_DIS : (st.aog_connected ? vt::STR_TC_ON : vt::STR_TC_OFF));
    num(vt::OUT_AOG_SECBITS, st.aog_sections);
    num(vt::OUT_AOG_SPEED, st.aog_kmh >= 0.0f ? std::lround(st.aog_kmh * 10.0f) : 0);
    num(vt::OUT_SECSUM, std::lround(sprayer::section_width_sum(s.set) * 100.0f));
    num(vt::OP_SECSUM_OK, sprayer::section_widths_ok(s.set) ? vt::STR_OK : vt::STR_DIFF);
    num(vt::OUT_SPEED2, std::lround(st.speed_kmh * 10.0f));
    num(vt::OUT_WCAL_RES, std::lround(st.wheel_cal_ppm * 10.0f));
    num(vt::OP_WCAL_STATE, vt::STR_CAL[static_cast<int>(st.wheel_cal.state)]);
    num(vt::OUT_FLOW2, std::lround(st.flow_lpm * 100.0f));
    num(vt::OP_FCAL_STATE, vt::STR_CAL[static_cast<int>(st.flow_cal.state)]);
    num(vt::OUT_FCAL_PULSES, st.flow_cal.pulses);
    num(vt::OUT_FCAL_L, std::lround(st.flow_cal_liters * 10.0f));
    num(vt::OUT_FCAL_PPL, std::lround(st.flow_cal_ppl * 100.0f));
    num(vt::OP_TC_STATE, !s.set.tc_enable ? vt::STR_TC_DIS : (st.tc_connected ? vt::STR_TC_ON : vt::STR_TC_OFF));
    num(vt::OP_DIAG_MAIN, s.out.main_valve ? vt::STR_YES : vt::STR_NO);
    num(vt::OUT_DIAG_SECBITS, s.out.section_mask);
    num(vt::OUT_DIAG_PWM, std::lround(s.out.reg_pwm_pct * 10.0f));
    num(vt::OP_DIAG_DIR, s.out.reg_dir_more ? vt::STR_DIR_MORE : vt::STR_DIR_LESS);
    num(vt::OUT_DIAG_POS, std::lround(st.reg.position_est * 100.0f));
    num(vt::OUT_DIAG_FLOWHZ, std::lround(st.flow_hz * 10.0f));
    num(vt::OUT_DIAG_WHEELHZ, std::lround(st.wheel_hz * 10.0f));
}

/// A főlap softkey lapjai: lapváltó (körbe, 15 s tétlenség után vissza az 1. lapra), a gépen nem létező
/// funkció helye üres (az objektummutató NULL), az 1. lap bal 4 gombja szakaszgomb vagy léptető.
void VtUi::update_main_keys(const Snapshot &s) {
    const auto &st = s.st;
    const auto &S = s.set;
    if (main_sk_page_.load() != 0 && now_ms() - last_key_ms_.load() > PAGE_RETURN_MS) main_sk_page_ = 0;
    const int page = main_sk_page_.load();
    softkeys(vt::DM_MAIN, vt::SK_MAIN_PAGES[page]);
    static const std::uint16_t page_pic[3] = {vt::KPIC_SK_PAGE_1, vt::KPIC_SK_PAGE_2, vt::KPIC_SK_PAGE_3};
    num(vt::OP_K_PAGE, page_pic[page]);
    num(vt::OP_K_MASTER, st.master ? vt::KPIC_SK_MASTER_ON : vt::KPIC_SK_MASTER_OFF);
    num(vt::OP_K_MODE, st.auto_mode ? vt::KPIC_SK_AUTO : vt::KPIC_SK_MANUAL);
    // 1. lap: szakaszgombok / léptető
    const bool indiv = slots_individual(S);
    const int n = st.section_count;
    static const std::uint16_t sec_pic[4] = {vt::KPIC_SK_SEC_1, vt::KPIC_SK_SEC_2, vt::KPIC_SK_SEC_3, vt::KPIC_SK_SEC_4};
    static const std::uint16_t step_pic[4] = {vt::KPIC_SK_L_CLOSE, vt::KPIC_SK_L_OPEN, vt::KPIC_SK_R_OPEN,
                                              vt::KPIC_SK_R_CLOSE};
    for (int i = 0; i < 4; ++i) num(vt::OP_K_SLOT[i], indiv ? (i < n ? sec_pic[i] : NONE) : step_pic[i]);
    // 2. lap: gépfüggő gombok
    const bool multi = sprayer::holder_rows(S) > 1;
    num(vt::OP_K_NOZZLES, multi ? vt::KPIC_SK_NOZZLES : NONE);
    num(vt::OP_K_DROP_PLUS, multi ? vt::KPIC_SK_DROP_PLUS : NONE);
    num(vt::OP_K_DROP_MINUS, multi ? vt::KPIC_SK_DROP_MINUS : NONE);
    num(vt::OP_K_LIGHT, S.light_out > 0 ? (st.light_on ? vt::KPIC_SK_LIGHT_ON : vt::KPIC_SK_LIGHT_OFF) : NONE);
    {   // automata zsírzó: A = automata, K = kézi; zöld = jár
        std::uint16_t g = NONE;
        if (st.grease_used) {
            if (st.grease_mode == 0) g = st.grease_on ? vt::KPIC_SK_GREASE_AUTO_ON : vt::KPIC_SK_GREASE_AUTO_OFF;
            else g = st.grease_on ? vt::KPIC_SK_GREASE_ON : vt::KPIC_SK_GREASE_OFF;
        }
        num(vt::OP_K_GREASE, g);
    }
    num(vt::OP_K_EDGE_L, S.edge_l_mode == 1 ? ((st.edge_on & 1u) ? vt::KPIC_SK_EDGE_L_ON : vt::KPIC_SK_EDGE_L_OFF)
                                            : NONE);
    num(vt::OP_K_EDGE_R, S.edge_r_mode == 1 ? ((st.edge_on & 2u) ? vt::KPIC_SK_EDGE_R_ON : vt::KPIC_SK_EDGE_R_OFF)
                                            : NONE);
    // 3. lap: hidraulika, ha van modul a buszon (egyszer megjelent → marad, hogy a kiesés látható legyen)
    if (HydroLink *h = hydro_.load()) hydro_seen_ = hydro_seen_ || h->view().seen;
    num(vt::OP_K_HYD, hydro_seen_ ? vt::KPIC_HYDRO_HYD : NONE);
}

void VtUi::update_diag(const Snapshot &s) {
    const auto &st = s.st;
    const auto &hw = st.hw;
    const int outs = 8 * (1 + std::max(0, std::min(3, static_cast<int>(s.set.io_ext))));
    for (int e = 0; e < 3; ++e) shown(vt::CONT_DIAG_EXTS[e], outs > 8 * (e + 1));
    for (int k = 0; k < outs; ++k) {
        const bool used = (hw.valve_used >> k) & 1u;
        const bool on = (hw.valve_on >> k) & 1u;
        fill(vt::FL_OUT[k], on ? C_BLUE : (used ? C_GREY : C_WHITE));
    }
    num(vt::OP_D_EN, hw.outputs_enabled ? vt::STR_YES : vt::STR_NO);
    num(vt::OP_D_IO, !hw.has_outputs ? vt::STR_IO_NONE : (hw.io_ok ? vt::STR_IO_OK : vt::STR_IO_ERR));
    num(vt::OUT_D_IN1, std::lround(hw.in1_pct * 10.0f));
    num(vt::OUT_D_IN2, std::lround(hw.in2_pct * 10.0f));
    num(vt::OUT_D_FLOWHZ, std::lround(st.flow_hz * 10.0f));
    num(vt::OUT_D_FLOWTOT, hw.flow_total);
    num(vt::OUT_D_WHEELHZ, std::lround(st.wheel_hz * 10.0f));
    num(vt::OUT_D_WHEELTOT, hw.wheel_total);
    const std::uint16_t ain[4] = {vt::OUT_D_AIN0, vt::OUT_D_AIN1, vt::OUT_D_AIN2, vt::OUT_D_AIN3};
    for (int k = 0; k < 4; ++k) num(ain[k], ((hw.ain_ok >> k) & 1u) ? std::lround(hw.ain_v[k] * 100.0f) : 0);
    num(vt::OUT_D_PMEAS, st.pressure_measured ? std::lround(st.pressure_bar * 10.0f) : 0);
    num(vt::OUT_D_PTHEORY, std::lround(st.pressure_theory_bar * 10.0f));
    num(vt::OUT_D_ISEC, hw.current_sections_a > 0.0f ? std::lround(hw.current_sections_a * 10.0f) : 0);
    num(vt::OUT_D_IDRV, hw.current_driver_a > 0.0f ? std::lround(hw.current_driver_a * 10.0f) : 0);
    num(vt::OP_D_AOG, !s.set.aog_enable ? vt::STR_TC_DIS : (st.aog_connected ? vt::STR_YES : vt::STR_NO));
    num(vt::OUT_D_AOGSEC, st.aog_sections);
}

void VtUi::update_tank(const Snapshot &s) {
    const auto &st = s.st;
    num(vt::OUT_TANK2, std::lround(st.tank_l));
    num(vt::OUT_TANK_SIZE, std::lround(s.set.tank_size));
    num(vt::BAR_TANK2, std::lround(std::min(100.0f, st.tank_pct)));
    num(vt::VT_IN_TANK_NEW_DEF.id, custom_raw(vt::VT_IN_TANK_NEW_DEF, st.tank_l));
}

/// Gépfüggő elemek: a gépen nem létező funkciók gombjai és beállítósorai rejtve (ne legyen „katyvasz”).
void VtUi::update_visibility(const Snapshot &s) {
    const auto &S = s.set;
    const int rows = sprayer::holder_rows(S);
    for (const auto &hr : vt::HIDE_ROWS) {
        const std::uint16_t p = hr.param;
        bool show = true;
        const bool holders = sprayer::holder_sectioning(S);
        bool any_cp = false;
        const std::int32_t idx[4] = {S.nozzle_iso, S.noz_iso_b, S.noz_iso_c, S.noz_iso_d};
        for (int r = 0; r < rows; ++r) any_cp = any_cp || sprayer::nozzle_is_cp(idx[r]);
        if (p == sprayer::P_noz_out_a || p == sprayer::P_noz_out_b) show = rows > 1 && !holders;
        else if (p == sprayer::P_noz_out_c || p == sprayer::P_noz_out_d) show = rows > 3 && !holders;
        else if (p == sprayer::P_noz_iso_b || p == sprayer::P_noz_auto_a || p == sprayer::P_noz_auto_b ||
                 p == sprayer::P_noz_overlap_ms || p == sprayer::P_section_ctrl)
            show = rows > 1;
        else if (p == sprayer::P_noz_iso_c || p == sprayer::P_noz_iso_d || p == sprayer::P_noz_max ||
                 p == sprayer::P_noz_auto_c || p == sprayer::P_noz_auto_d)
            show = rows > 3;
        else if (p == sprayer::P_cp_p_min || p == sprayer::P_cp_p_max) show = any_cp;
        else if (p == sprayer::P_work_sw_tc) show = S.work_sw > 0;
        else if (p == sprayer::P_edge_l_sec) show = S.edge_l_mode == 2;
        else if (p == sprayer::P_edge_l_out) show = S.edge_l_mode != 0;
        else if (p == sprayer::P_edge_r_sec) show = S.edge_r_mode == 2;
        else if (p == sprayer::P_edge_r_out) show = S.edge_r_mode != 0;
        else if (p >= sprayer::P_comb1 && p <= sprayer::P_comb15) {
            // a kombinációban csak a meglévő sorok szerepelhetnek
            const std::uint8_t m = sprayer::COMBO_MASKS[p - sprayer::P_comb1];
            show = rows > 1 && (m >> rows) == 0;
        }
        shown(hr.container, show);
    }
}

/// Fúvókaváltás: a használható kombinációk sebességtartománya az aktuális l/ha-nál.
void VtUi::update_nozzles(const Snapshot &s) {
    const auto &st = s.st;
    const auto &S = s.set;
    num(vt::OP_NOZ_ACTIVE, vt::STR_COMBO[st.noz_mask & 0xF]);
    num(vt::OP_NOZ_MODE, st.noz_auto ? vt::STR_AUTO : vt::STR_MANUAL);
    num(vt::OUT_NOZ_PRESS, std::lround((st.pressure_valid ? st.pressure_bar : st.pressure_theory_bar) * 10.0f));
    const float rate = st.target_rate > 1.0f ? st.target_rate : st.base_rate;
    num(vt::OUT_NOZ_RATE, std::lround(rate));
    num(vt::OUT_NOZ_DROPLET, S.droplet);
    num(vt::OP_NOZ_ACTIVE2, vt::STR_COMBO[st.noz_mask & 0xF]);
    num(vt::OUT_NOZ_RATE2, std::lround(rate));
    num(vt::OUT_NOZ_DROPLET2, S.droplet);
    // sematikus szórótest
    const int rows = sprayer::holder_rows(S);
    const std::int32_t iso[4] = {S.nozzle_iso, S.noz_iso_b, S.noz_iso_c, S.noz_iso_d};
    const std::int32_t part[4] = {S.noz_auto_a, S.noz_auto_b, S.noz_auto_c, S.noz_auto_d};
    for (int r = 0; r < 4; ++r) {
        shown(vt::CONT_NU[r], r < rows);
        if (r >= rows) continue;
        const int k = std::max(0, std::min(sprayer::NOZZLE_ISO_COUNT + sprayer::CP4916_COUNT - 1, static_cast<int>(iso[r])));
        fill(vt::FL_NU[r], vt::ISO_COLOUR[k]);
        num(vt::OP_NU_ISO[r], vt::STR_ISO[k]);
        shown(vt::CONT_NU_CP[r], sprayer::nozzle_is_cp(k));
        shown(vt::CONT_NU_DROP[r], rows == 1 ? st.main_open : ((st.noz_mask >> r) & 1u) != 0);
        shown(vt::CONT_NU_AUTO[r], rows > 1 && part[r] != 0);
    }

    sprayer::NozzleCombo list[sprayer::COMBO_COUNT];
    const int n = sprayer::holder_rows(S) > 1 ? sprayer::usable_combos(S, list) : 0;
    auto px = [](float v) {
        const float c = std::max(0.0f, std::min(static_cast<float>(vt::NOZ_VMAX), v));
        return static_cast<int>(std::lround(c * vt::NOZ_W / vt::NOZ_VMAX));
    };
    for (int i = 0; i < sprayer::COMBO_COUNT; ++i) {
        if (i >= n || !(rate > 0.0f)) {
            shown(vt::CONT_NOZROW[i], false);
            continue;
        }
        const auto &c = list[i];
        const float q_lo = i > 0 ? sprayer::combo_switch_point(S, list[i - 1], c) : c.q_min;
        const float q_hi = i < n - 1 ? sprayer::combo_switch_point(S, c, list[i + 1]) : c.q_max;
        const auto v = [&](float q) { return sprayer::speed_for_flow(q, rate, S.nozzle_spacing); };
        const int r0 = px(v(c.q_min)), r1 = px(v(c.q_max)), a0 = px(v(q_lo)), a1 = px(v(q_hi));
        num(vt::OP_NOZROW[i], vt::STR_COMBOS[c.mask & 0xF]);
        pos(vt::CONT_NOZROW[i], vt::RECT_NOZRNG[i], sc(vt::NOZ_X0 - 4 + r0), sc(3));
        size(vt::RECT_NOZRNG[i], sc(std::max(2, r1 - r0)), sc(vt::NOZ_ROW_H - 6));
        pos(vt::CONT_NOZROW[i], vt::RECT_NOZACT[i], sc(vt::NOZ_X0 - 4 + a0), sc(3));
        size(vt::RECT_NOZACT[i], sc(std::max(2, a1 - a0)), sc(vt::NOZ_ROW_H - 6));
        fill(vt::FL_NOZ[i], c.mask == st.noz_mask ? C_GREEN : C_NAVY);
        shown(vt::CONT_NOZROW[i], true);
    }
    const bool mark = n > 0 && st.speed_kmh > 0.1f;
    if (mark) pos(vt::DM_NOZDIAG, vt::CONT_NOZ_MARK, sc(vt::NOZ_X0 + px(st.speed_kmh)), sc(vt::NOZ_Y0));
    shown(vt::CONT_NOZ_MARK, mark);
}

// ----------------------------------------------------------------------------- hidraulika
namespace {
/// UTF-8 → a VT Latin-1 fontja (ő → õ, ű → û, mint a poolban), legfeljebb max karakter
std::string to_vt(const std::string &u, std::size_t max) {
    std::string o;
    for (std::size_t i = 0; i < u.size() && o.size() < max;) {
        const unsigned char c = static_cast<unsigned char>(u[i]);
        unsigned cp = c;
        std::size_t n = 1;
        if (c >= 0xF0) n = 4, cp = c & 0x07u;
        else if (c >= 0xE0) n = 3, cp = c & 0x0Fu;
        else if (c >= 0xC0) n = 2, cp = c & 0x1Fu;
        for (std::size_t k = 1; k < n && i + k < u.size(); ++k) cp = (cp << 6) | (static_cast<unsigned char>(u[i + k]) & 0x3Fu);
        i += n;
        switch (cp) {
        case 0x151: cp = 0xF5; break;   // ő → õ
        case 0x150: cp = 0xD5; break;
        case 0x171: cp = 0xFB; break;   // ű → û
        case 0x170: cp = 0xDB; break;
        case 0x2013: cp = '-'; break;
        default: break;
        }
        o += static_cast<char>(cp <= 0xFF ? cp : '?');
    }
    return o;
}

/// a gombok / sorok sorrendje (csak a modulon beállított funkciók)
int hydro_order(const hydro::Config &c, int out[hydro::CMD_COUNT]) {
    static const int ORDER[hydro::CMD_COUNT] = {hydro::FOLD_ALL, hydro::LIFT,  hydro::TILT,  hydro::WING_L, hydro::WING_R,
                                                hydro::FOLD1,    hydro::FOLD2, hydro::FOLD3, hydro::FOLD4,  hydro::LOCK,
                                                hydro::DRAWBAR,  hydro::AUX1,  hydro::AUX2};
    int n = 0;
    for (int cmd : ORDER) {
        if (!hydro::func_configured(c, cmd)) continue;
        if (cmd == hydro::FOLD1 && c.fold_valves == 1) continue;   // egyszelepes nyitás = a Nyitás / Csukás gomb
        out[n++] = cmd;
    }
    return n;
}

std::uint16_t hydro_icon(const hydro::Config &c, int cmd, int dir) {
    if (cmd == hydro::FOLD_ALL) return vt::HYD_ICON[12][dir];
    if (hydro::is_fold(cmd)) {
        const int v = c.fold_valves >= 1 && c.fold_valves <= 4 ? c.fold_valves : 0;
        const std::uint16_t ic = vt::HYD_FOLD_ICON[v][cmd - hydro::FOLD1][dir];
        return ic ? ic : vt::HYD_ICON[8 + (cmd - hydro::FOLD1)][dir];
    }
    return cmd >= 0 && cmd < 8 ? vt::HYD_ICON[cmd][dir] : NONE;
}

const char *short_block(hydro::Block b) {
    using hydro::Block;
    switch (b) {
    case Block::Fault: return "HIBA";
    case Block::SpeedUnknown: return "nincs sebesség";
    case Block::Speed: return "a gép mozog";
    case Block::NoLiftSwitch: return "nincs végállás";
    case Block::NotLifted: return "keret nincs fent";
    case Block::TimeUp: return "idő letelt";
    case Block::OtherMoving: return "másik mozog";
    case Block::Stop: return "STOP";
    case Block::BothDirs: return "két irány";
    default: return "";
    }
}

/// végállás-állapot röviden (irány 0 / 1)
const char *end_text(int f, int dir) {
    using namespace hydro;
    if (is_fold(f)) return dir ? "csukva" : "nyitva";
    switch (f) {
    case LIFT:
    case WING_L:
    case WING_R: return dir ? "lent" : "fent";
    case LOCK: return dir ? "oldva" : "zárva";
    case TILT:
    case DRAWBAR: return dir ? "jobb végállás" : "bal végállás";
    default: return dir ? "B végállás" : "A végállás";
    }
}

// a szórókeret részei (bal külső, bal belső, közép, jobb belső, jobb külső) → nyitószelep a változat szerint
constexpr int PART_VALVE[5][5] = {{-1, -1, -1, -1, -1},
                                  {0, 0, -1, 0, 0},
                                  {1, 0, -1, 0, 1},
                                  {1, 0, -1, 0, 2},
                                  {2, 0, -1, 1, 3}};
} // namespace

void VtUi::text(std::uint16_t id, const std::string &utf8, std::size_t max_chars) {
    const std::string v = to_vt(utf8, max_chars);
    auto it = str_cache_.find(id);
    if (it != str_cache_.end() && it->second == v) return;
    if (!budget_ok()) return;
    --budget_;
    if (sink_->string_value(id, v)) {
        ++sent_;
        str_cache_[id] = v;
    } else {
        ++failed_;
    }
}

bool VtUi::hydro_key(std::uint16_t id, bool pressed, bool held, bool released) {
    int cmd = -1, dir = 0;
    if (id >= vt::HYD_KEY_BASE && id < vt::HYD_KEY_BASE + hydro::CMD_COUNT * 2) {
        cmd = (id - vt::HYD_KEY_BASE) / 2;
        dir = (id - vt::HYD_KEY_BASE) % 2;
    } else {
        for (int i = 0; i < 8; ++i)
            if (id == vt::K_HY[i]) {
                cmd = slot_cmd_[i];
                dir = slot_dir_[i];
                if (cmd < 0) return true;   // üres hely
            }
    }
    if (cmd < 0) return false;
    HydroLink *h = hydro_.load();
    const std::int64_t t = now_ms();
    const bool aux = id >= vt::HYD_KEY_BASE;
    if (held) (aux ? held_seen_aux_ : held_seen_vt_) = true;
    auto it = std::find_if(held_.begin(), held_.end(), [id](const HeldKey &k) { return k.key == id; });
    if (pressed || held) {
        if (it == held_.end()) {
            held_.push_back({id, cmd, dir, aux, t, t});
        } else {
            it->last_ms = t;
            cmd = it->cmd;   // lenyomáskori jelentés (lapozás / beállítás-változás közben se váltson)
            dir = it->dir;
        }
        if (h) h->hold(cmd, dir);
    } else if (released) {
        if (it != held_.end()) {
            if (h) h->release(it->cmd, it->dir);
            held_.erase(it);
        } else if (h) {
            h->release(cmd, dir);
        }
    }
    return true;
}

void VtUi::hydro_tick() {
    std::lock_guard<std::recursive_mutex> lk(mx_);
    HydroLink *h = hydro_.load();
    const std::int64_t t = now_ms();
    const bool conn = sink_->connected();
    for (auto it = held_.begin(); it != held_.end();) {
        const bool watch = it->aux ? held_seen_aux_.load() : held_seen_vt_.load();
        if (!conn || (watch && t - it->last_ms > 1000) || t - it->start_ms > 120000) {
            // kapcsolat megszakadt / a terminál már nem jelzi a nyomva tartást / 2 percnél hosszabb nyomás
            if (h) h->release(it->cmd, it->dir);
            it = held_.erase(it);
            continue;
        }
        if (h) h->hold(it->cmd, it->dir);
        ++it;
    }
}

void VtUi::update_hydro() {
    using namespace hydro;
    HydroLink *h = hydro_.load();
    HydroView v;
    if (h) v = h->view();
    const bool ok = v.link && v.list && v.cfg.enabled;
    const link::ModuleState &st = v.st;
    int order[CMD_COUNT];
    const int n = ok ? hydro_order(v.cfg, order) : 0;

    // softkey-k: laponként 4 funkció × 2 irány
    hpages_ = std::max(1, (n + 3) / 4);
    if (hpage_.load() >= hpages_) hpage_ = 0;
    const int first = hpage_.load() * 4;
    for (int i = 0; i < 8; ++i) {
        const int k = first + i / 2;
        slot_cmd_[i] = k < n ? order[k] : -1;
        slot_dir_[i] = i % 2;
        num(vt::OP_K_HY[i], k < n ? hydro_icon(v.cfg, order[k], i % 2) : NONE);
    }
    num(vt::OP_K_HPAGE, hpages_ > 1 ? vt::HYD_PAGE_ICON[std::min(hpages_, 4)][hpage_.load() + 1] : NONE);

    // felülnézet (fejjel lefelé W): tag 0 áll, 1 kinyitva, 2 mozog + irány nyíl; a közép állandó
    const int var = ok ? std::min<int>(v.cfg.fold_valves, 4) : 0;
    for (int p = 0; p < 5; ++p) {
        if (p == 2) continue;
        int state = 0, mv = -1;
        if (PART_VALVE[var][p] >= 0) {
            const int f = FOLD1 + PART_VALVE[var][p];
            mv = st.moving[f];
            if (mv >= 0) state = 2;
            else if ((st.ends >> (2 * f)) & 1u) state = 1;
        }
        num(vt::OP_HT[p], vt::HYD_TILE[p][state]);
        shown(vt::HYD_ARROW[p][0], mv == 0);
        shown(vt::HYD_ARROW[p][1], mv == 1);
    }
    // hátulnézet: emelés, billentés, szárnyak
    int rear = 0;
    if (ok) {
        if (st.moving[LIFT] >= 0) rear = 1 + st.moving[LIFT];
        else if (st.moving[TILT] >= 0) rear = 3 + st.moving[TILT];
        else if (st.moving[WING_L] >= 0) rear = 5 + st.moving[WING_L];
        else if (st.moving[WING_R] >= 0) rear = 7 + st.moving[WING_R];
    }
    num(vt::OP_HREAR, vt::HYD_REAR[rear]);

    // funkciósorok (a nyitószelepek a rajzon látszanak, nekik nincs sor)
    int rows[CMD_COUNT], nr = 0;
    for (int i = 0; i < n; ++i)
        if (!is_fold(order[i])) rows[nr++] = order[i];
    for (int r = 0; r < vt::HYD_ROWS; ++r) {
        if (r >= nr) {
            shown(vt::CONT_HROW[r], false);
            continue;
        }
        const int f = rows[r];
        std::string state = "-";
        std::uint8_t colour = 7;
        if (f == FOLD_ALL) {
            bool mv = false, all_open = true, all_closed = true, any_end = false;
            for (int k = 0; k < v.cfg.fold_valves && k < 4; ++k) {
                const int fv = FOLD1 + k;
                mv = mv || st.moving[fv] >= 0;
                if (v.cfg.f[fv].end_in[0] || v.cfg.f[fv].end_in[1]) any_end = true;
                all_open = all_open && ((st.ends >> (2 * fv)) & 1u);
                all_closed = all_closed && ((st.ends >> (2 * fv + 1)) & 1u);
            }
            if (mv) {
                state = st.fold_stage == 1 ? "belső tagok" : (st.fold_stage == 2 ? "külső tagok" : "mozog");
                colour = C_GREEN;
            } else if (*short_block(st.fold_block)) {
                state = short_block(st.fold_block);
                colour = 14;
            } else if (any_end && all_open) {
                state = "nyitva";
            } else if (any_end && all_closed) {
                state = "csukva";
            } else if (st.fold_block == Block::AtEnd) {
                state = "kész";
            }
        } else if (st.moving[f] >= 0) {
            state = std::string(dir_name(f, st.moving[f])) + " - mozog";
            colour = C_GREEN;
        } else if ((st.faults >> f) & 1u) {
            state = "HIBA";
            colour = C_RED;
        } else if (*short_block(st.block[f])) {
            state = short_block(st.block[f]);
            colour = 14;
        } else if ((st.ends >> (2 * f)) & 1u) {
            state = end_text(f, 0);
        } else if ((st.ends >> (2 * f + 1)) & 1u) {
            state = end_text(f, 1);
        }
        text(vt::OS_HNAME[r], func_name(v.cfg, f), 22);
        text(vt::OS_HST[r], state, 16);
        fill(vt::FL_HROW[r], colour);
        shown(vt::CONT_HROW[r], true);
    }

    // üzenetsor
    std::string msg;
    if (!h || !v.link) msg = "A hidraulikamodul nem válaszol";
    else if (!v.list) msg = "Funkciólista betöltése...";
    else if (!v.cfg.enabled) msg = "A modulon nincs beállítva hidraulika";
    else if (st.flags & link::S_STOP) msg = "STOP - engedj fel minden gombot";
    else if (!(st.flags & link::S_RELAY_OK)) msg = "A modul relépanelje nem válaszol!";
    else if (st.flags & link::S_FAULT) msg = "HIBA: nem jött végállás - engedd fel";
    else {
        for (const auto &k : held_) {
            const Block b = k.cmd == FOLD_ALL ? st.fold_block : (k.cmd < FUNC_COUNT ? st.block[k.cmd] : Block::None);
            if (b != Block::None && b != Block::AtEnd) {
                msg = block_text(b);
                break;
            }
        }
        if (msg.empty() && st.fold_stage > 0)
            msg = st.fold_stage == 1 ? "Keret: a belső tagok mozognak" : "Keret: a külső tagok mozognak";
    }
    text(vt::OS_HMSG, msg.empty() ? std::string(" ") : msg, 38);
}

} // namespace app
