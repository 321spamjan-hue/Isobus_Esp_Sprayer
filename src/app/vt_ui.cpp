#include "vt_ui.hpp"

#include "sprayer/vt_ids.hpp"

#include "isobus/isobus/isobus_virtual_terminal_client.hpp"

#include <algorithm>
#include <cmath>
#include <string>

namespace app {
namespace {
using VT = isobus::VirtualTerminalClient;
using sprayer::AlarmId;
using sprayer::ParamKind;
using sprayer::PARAMS;

// VT 16 színű paletta indexei
constexpr std::uint8_t C_WHITE = 1, C_GREY = 8, C_BLUE = 9, C_RED = 12;

enum Cmd : std::uint64_t { CMD_NUM = 1, CMD_SHOW = 2, CMD_FILL = 3, CMD_SIZE = 4, CMD_POS = 5, CMD_MASK = 6, CMD_SK = 7 };
constexpr std::uint64_t key(Cmd c, std::uint32_t a, std::uint32_t b = 0) {
    return (static_cast<std::uint64_t>(c) << 48) | (static_cast<std::uint64_t>(a) << 16) | b;
}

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

VtUi::VtUi(Shared &shared, std::shared_ptr<isobus::VirtualTerminalClient> client)
    : shared_(shared), vt_(std::move(client)) {
    page_mask_ = vt::DM_MAIN;
    vt_->get_vt_soft_key_event_dispatcher().add_listener([this](const VT::VTKeyEvent &e) {
        on_softkey(e.objectID, static_cast<std::uint8_t>(e.keyEvent));
    });
    vt_->get_vt_button_event_dispatcher().add_listener([this](const VT::VTKeyEvent &e) {
        on_button(e.objectID, static_cast<std::uint8_t>(e.keyEvent));
    });
    vt_->get_vt_change_numeric_value_event_dispatcher().add_listener(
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
    default: page_mask_ = mask; break;
    }
}

// ----------------------------------------------------------------------------- események
void VtUi::on_softkey(std::uint16_t id, std::uint8_t activation) {
    const auto act = static_cast<VT::KeyActivationCode>(activation);
    const bool pressed = act == VT::KeyActivationCode::ButtonPressedOrLatched;
    const bool held = act == VT::KeyActivationCode::ButtonStillHeld;
    const bool released = act == VT::KeyActivationCode::ButtonUnlatchedOrReleased ||
                          act == VT::KeyActivationCode::ButtonPressAborted;
    std::lock_guard<std::mutex> g(shared_.lock);
    sprayer::Sprayer &c = shared_.core;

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
    if (!released || act == VT::KeyActivationCode::ButtonPressAborted) return;

    const int n = sprayer::section_count(c.settings());
    for (int i = 0; i < sprayer::MAX_SECTIONS; ++i) {
        if (id == vt::K_SEC[i]) {
            if (i < n) c.toggle_section(i);
            return;
        }
    }
    for (const auto &pg : vt::PAGES) {
        if (id == pg.key) {
            go(Page::Settings, pg.mask);
            return;
        }
    }
    switch (id) {
    case vt::K_MASTER: c.toggle_master(); break;
    case vt::K_MODE: c.toggle_auto(); break;
    case vt::K_SECTIONS: go(Page::Sections); break;
    case vt::K_PRESET: c.cycle_preset(); break;
    case vt::K_INFO:
    case vt::K_PG_INFO: go(Page::Info); break;
    case vt::K_MENU: go(Page::Menu); break;
    case vt::K_BACK:
        go(static_cast<Page>(page_.load()) == Page::Settings ? Page::Menu : Page::Main);
        break;
    case vt::K_SEC_ALL: {
        const std::uint16_t all = static_cast<std::uint16_t>((1u << n) - 1u);
        c.set_all_sections((c.status().section_manual & all) != all);
        break;
    }
    case vt::K_SEC_AUTO: c.set_param(sprayer::P_tc_sec, c.settings().tc_sec ? 0.0f : 1.0f); break;
    case vt::K_RESET_DAY: c.reset_day(); break;
    case vt::K_TANK:
        for (const auto &pg : vt::PAGES)
            if (std::string(pg.id) == "tank") go(Page::Settings, pg.mask);
        break;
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
    if (id == vt::BTN_PAGE_INFO) {
        go(Page::Info);
        return;
    }
    for (const auto &pg : vt::PAGES)
        if (id == pg.button) go(Page::Settings, pg.mask);
}

void VtUi::on_numeric(std::uint16_t id, std::uint32_t value) {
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
bool VtUi::cached(std::uint64_t k, std::uint32_t v) const {
    auto it = cache_.find(k);
    return it != cache_.end() && it->second == v;
}
void VtUi::remember(std::uint64_t k, std::uint32_t v) { cache_[k] = v; }

int VtUi::sc(int px) const { return static_cast<int>(std::lround(px * scale_)); }

void VtUi::num(std::uint16_t id, std::int64_t value) {
    const std::uint32_t v = value < 0 ? 0u : static_cast<std::uint32_t>(value);
    const auto k = key(CMD_NUM, id);
    if (cached(k, v) || !budget_ok()) return;
    --budget_;
    if (vt_->send_change_numeric_value(id, v)) {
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
    if (vt_->send_hide_show_object(id, show ? VT::HideShowObjectCommand::ShowObject
                                            : VT::HideShowObjectCommand::HideObject)) {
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
    if (vt_->send_change_fill_attributes(id, VT::FillType::FillWithSpecifiedColourInFillColourAttribute, colour,
                                         0xFFFF)) {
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
    if (vt_->send_change_size_command(id, static_cast<std::uint16_t>(w), static_cast<std::uint16_t>(h))) {
        remember(k, v);
        ++sent_;
    } else {
        ++failed_;
    }
}

void VtUi::pos(std::uint16_t parent, std::uint16_t child, int x, int y) {
    const auto k = key(CMD_POS, parent, child);
    const std::uint32_t v = (static_cast<std::uint32_t>(x) << 16) | static_cast<std::uint32_t>(y);
    if (cached(k, v) || !budget_ok()) return;
    --budget_;
    if (vt_->send_change_child_position(child, parent, static_cast<std::uint16_t>(x), static_cast<std::uint16_t>(y))) {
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
    if (vt_->send_change_active_mask(vt::WORKING_SET, mask)) {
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
    if (vt_->send_change_softkey_mask(VT::MaskType::DataMask, mask, sk)) {
        remember(k, sk);
        ++sent_;
    } else {
        ++failed_;
    }
}

// ----------------------------------------------------------------------------- frissítés
void VtUi::update(const Snapshot &s) {
    const bool connected = vt_->get_is_connected();
    if (!connected) {
        was_connected_ = false;
        return;
    }
    if (!was_connected_) {
        // új kapcsolat (vagy újrakapcsolódás): a pool a kezdőértékekkel töltődött be,
        // minden értéket újra kell küldeni
        cache_.clear();
        const unsigned w = vt_->get_number_x_pixels();
        scale_ = w > 0 ? static_cast<float>(w) / static_cast<float>(vt::DESIGN_MASK_PX) : 1.0f;
        // a pool alapértékeit beírjuk a gyorsítótárba, amit a generátor ismert (pl. maszkok)
        remember(key(CMD_MASK, 0), vt::DM_MAIN);
        was_connected_ = true;
    }
    budget_ = 30;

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
    update_main(s);
    update_sections(s);
    update_info(s);
    update_inputs(s);
    update_pages(s);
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
    num(vt::OP_SECAUTO, st.tc_section_auto ? vt::PIC_B_SEC_AUTO : vt::PIC_B_SEC_MANUAL);
    bool any_alarm = false, any_warn = false;
    for (std::uint8_t i = 0; i < static_cast<std::uint8_t>(AlarmId::COUNT); ++i) {
        if (!((st.alarms_active >> i) & 1u)) continue;
        const auto sev = sprayer::alarm_info(static_cast<AlarmId>(i)).severity;
        any_alarm |= sev == sprayer::Severity::Alarm;
        any_warn |= sev == sprayer::Severity::Warning;
    }
    num(vt::OP_ALARM, any_alarm ? vt::PIC_B_ALARM : (any_warn ? vt::PIC_B_WARNING : vt::PIC_B_OK));
    num(vt::OP_SIM, ((st.alarms_active >> static_cast<int>(AlarmId::SimulationActive)) & 1u) ? vt::PIC_B_SIM : 0xFFFF);
    num(vt::OP_MASTER, st.master ? vt::PIC_SK_MASTER_ON : vt::PIC_SK_MASTER_OFF);
    num(vt::OP_K_MASTER, st.master ? vt::KPIC_SK_MASTER_ON : vt::KPIC_SK_MASTER_OFF);
    num(vt::OP_K_MODE, st.auto_mode ? vt::KPIC_SK_AUTO : vt::KPIC_SK_MANUAL);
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
    num(vt::OUT_ACTW, std::lround(st.active_width_m * 100.0f));
    num(vt::OUT_PWM, std::lround(st.reg.pwm_pct));
    num(vt::OUT_ERR, std::max<long>(0, std::min<long>(2000, std::lround(st.reg.error_pct) + 1000)));
    num(vt::OUT_RETURN, std::lround(st.returned_lpm * 10.0f));
    num(vt::OUT_PRESET, s.set.rate_preset + 1);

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
        vt::OUT_SECW1, vt::OUT_SECW2, vt::OUT_SECW3, vt::OUT_SECW4, vt::OUT_SECW5, vt::OUT_SECW6,
        vt::OUT_SECW7, vt::OUT_SECW8, vt::OUT_SECW9, vt::OUT_SECW10, vt::OUT_SECW11, vt::OUT_SECW12};
    for (int i = 0; i < n; ++i) num(secw[i], std::lround(s.set.sec_w[i] * 100.0f));
    num(vt::OUT_ACTW2, std::lround(st.active_width_m * 100.0f));
    num(vt::OP_SECMODE, s.set.section_mode ? vt::STR_DYNAMIC : vt::STR_BYPASS);
    num(vt::OP_SECAUTO_TXT, st.tc_section_auto ? vt::STR_YES : vt::STR_NO);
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
    num(vt::VT_IN_TANK_NEW_DEF.id, custom_raw(vt::VT_IN_TANK_NEW_DEF, st.tank_l));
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
    num(vt::OUT_TANK2, std::lround(st.tank_l));
    num(vt::BAR_TANK2, std::lround(std::min(100.0f, st.tank_pct)));
    num(vt::OP_TC_STATE, !s.set.tc_enable ? vt::STR_TC_DIS : (st.tc_connected ? vt::STR_TC_ON : vt::STR_TC_OFF));
    num(vt::OP_DIAG_MAIN, s.out.main_valve ? vt::STR_YES : vt::STR_NO);
    num(vt::OUT_DIAG_SECBITS, s.out.section_mask);
    num(vt::OUT_DIAG_PWM, std::lround(s.out.reg_pwm_pct * 10.0f));
    num(vt::OP_DIAG_DIR, s.out.reg_dir_more ? vt::STR_DIR_MORE : vt::STR_DIR_LESS);
    num(vt::OUT_DIAG_POS, std::lround(st.reg.position_est * 100.0f));
    num(vt::OUT_DIAG_FLOWHZ, std::lround(st.flow_hz * 10.0f));
    num(vt::OUT_DIAG_WHEELHZ, std::lround(st.wheel_hz * 10.0f));
}

} // namespace app
