// AUX-N: hozzárendelések és a Touch Joystick funkció címkéi (protocol/aux_label_protocol.h, PGN 0xFFA5).
// A vetőgép V2 (2.6.1–2.6.2) tesztjeinek megfelelője, a permetező funkcióival – ott kijavított hibák
// (visszavillanó régi ikon, későn kapott címkék, egy bemeneten két funkció villogása) itt se jöjjenek elő.
#include "aux_n.hpp"
#include "aux_label_protocol.h"
#include "sprayer_app.hpp"
#include "sprayer/vt_ids.hpp"

#include <cstdio>
#include <set>
#include <vector>

static int fails = 0, checks = 0;
#define CHECK(c)                                                         \
    do {                                                                 \
        ++checks;                                                        \
        if (!(c)) {                                                      \
            ++fails;                                                     \
            std::printf("HIBA %s:%d: %s\n", __FILE__, __LINE__, #c);     \
        }                                                                \
    } while (0)

using app::AuxN;

static void test_catalog() {
    // minden pool AUX funkciónak van katalógus-száma, és két funkció nem kapja ugyanazt
    std::set<std::uint16_t> seen;
    for (const auto &f : vt::AUX_FUNCTIONS) {
        std::uint8_t fl = 0;
        const std::uint16_t c = AuxN::label_catalog(f.id, &fl);
        CHECK(c != AUXL_CAT_NONE);
        CHECK(seen.insert(c).second);
        // a nyomva tartásos funkció tartásos címkét kap, kapcsolót soha
        if (f.hold) CHECK((fl & AUXL_FLAG_HOLD) && !(fl & AUXL_FLAG_TOGGLE));
    }
    std::uint8_t fl = 0;
    CHECK(AuxN::label_catalog(vt::AUX_MASTER, &fl) == AUXL_CAT_MASTER && (fl & AUXL_FLAG_TOGGLE));
    CHECK(AuxN::label_catalog(vt::AUX_LIGHT, &fl) == AUXL_CAT_LAMP1 && (fl & AUXL_FLAG_TOGGLE));
    CHECK(AuxN::label_catalog(vt::AUX_MODE, &fl) == AUXL_CAT_MANUAL_AUTO && (fl & AUXL_FLAG_TOGGLE));
    CHECK(AuxN::label_catalog(vt::AUX_RATE_RESET, &fl) == AUXL_CAT_RATE_100 &&
          fl == AUXL_ICONSET_FLAGS(AUXL_ICONSET_SPRAYER));
    // minden címke a permetező ikonkészletét jelöli (a joystick a közös funkcióknál is a mi ikonunkat rajzolja)
    for (const auto &f : vt::AUX_FUNCTIONS) {
        AuxN::label_catalog(f.id, &fl);
        CHECK(AUXL_ICONSET_OF(fl) == AUXL_ICONSET_SPRAYER);
    }
    CHECK(AuxN::label_catalog(vt::AUX_SEC1, &fl) == AUXL_CAT_SECTION1 && (fl & AUXL_FLAG_TOGGLE));
    CHECK(AuxN::label_catalog(vt::AUX_SEC16, nullptr) == AUXL_CAT_SECTION16);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_LIFT_UP, &fl) == AUXL_CAT_HYD_LIFT_UP && (fl & AUXL_FLAG_HOLD));
    CHECK(AuxN::label_catalog(vt::AUX_HYD_TILT_RIGHT, nullptr) == AUXL_CAT_HYD_TILT_RIGHT);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_LOCK, nullptr) == AUXL_CAT_HYD_LOCK);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_AUX2_B, nullptr) == AUXL_CAT_HYD_AUX2_B);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_FOLD3_CLOSE, nullptr) == AUXL_CAT_HYD_FOLD3_CLOSE);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_FOLD_OPEN, nullptr) == AUXL_CAT_HYD_FOLD_OPEN);
    CHECK(AuxN::label_catalog(vt::AUX_HYD_FOLD_CLOSE, nullptr) == AUXL_CAT_HYD_FOLD_CLOSE);
    CHECK(AuxN::label_catalog(12345, &fl) == AUXL_CAT_NONE && fl == 0);
}

static void test_state() {
    sprayer::Status st;
    using app::SprayerApp;
    st.master = true;
    st.auto_mode = false;
    st.section_count = 3;
    st.section_manual = 0b101;
    st.edge_on = 2;
    st.light_on = true;
    st.noz_auto = false;
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_MASTER) == AUXL_STATE_ON);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_MODE) == AUXL_STATE_OFF);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_SEC1) == AUXL_STATE_ON);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_SEC2) == AUXL_STATE_OFF);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_SEC3) == AUXL_STATE_ON);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_SEC4) == AUXL_STATE_NONE);   // nincs ilyen szakasz
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_EDGE_L) == AUXL_STATE_OFF);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_EDGE_R) == AUXL_STATE_ON);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_LIGHT) == AUXL_STATE_ON);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_NOZ_AUTO) == AUXL_STATE_OFF);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_RATE_PLUS) == AUXL_STATE_NONE);
    CHECK(SprayerApp::aux_label_state(st, vt::AUX_HYD_LIFT_UP) == AUXL_STATE_NONE);
    // minden kapcsoló jellegű funkciónak van állapota (a csík a joystickon), a többinek nincs
    st.section_count = 16;
    for (const auto &f : vt::AUX_FUNCTIONS) {
        std::uint8_t fl = 0;
        AuxN::label_catalog(f.id, &fl);
        const std::uint8_t s = SprayerApp::aux_label_state(st, f.id);
        CHECK(((fl & AUXL_FLAG_TOGGLE) != 0) == (s != AUXL_STATE_NONE));
    }
}

static void test_labels() {
    AuxN aux([](std::uint16_t, std::uint8_t) {});
    aux.set_storage([] { return std::vector<std::uint8_t>(); }, [](const std::vector<std::uint8_t> &) { return true; });
    const std::uint64_t joy = 0xA00081000001ULL, other = 0xA00081000002ULL;
    std::vector<std::vector<std::uint8_t>> sent;
    // a VT kliens AKTÍV hozzárendelései (eszközönként)
    std::vector<app::AuxDevice> act;
    auto setdev = [&](std::uint64_t name, std::vector<app::AuxAssignment> list) {
        for (auto &d : act)
            if (d.name == name) {
                d.list = list;
                return;
            }
        app::AuxDevice d;
        d.name = name;
        d.model = 1;
        d.list = list;
        act.push_back(d);
    };
    std::uint8_t master = AUXL_STATE_OFF;
    auto resolve = [&](std::uint64_t n) -> std::uint8_t { return n == joy ? 0x91 : 0xFE; };
    auto state = [&](std::uint16_t fn) -> std::uint8_t { return fn == vt::AUX_MASTER ? master : AUXL_STATE_NONE; };
    auto send = [&](const std::uint8_t *f) {
        sent.emplace_back(f, f + AUXL_FRAME_LEN);
        return true;
    };
    auto tick = [&](std::uint32_t t, int n = 8) {
        for (int i = 0; i < n; ++i) aux.label_tick(t, act, resolve, state, send);
    };
    auto find = [&](std::uint16_t input) -> const std::vector<std::uint8_t> * {
        for (auto it = sent.rbegin(); it != sent.rend(); ++it) {
            auxl_label_t l{};
            if (auxl_decode(it->data(), it->size(), &l) && l.input_obj == input) return &*it;
        }
        return nullptr;
    };
    // nincs hozzárendelés: nem megy semmi
    tick(0);
    CHECK(sent.empty());
    // hozzárendelés: azonnal mindkét sor, a címmel, katalógussal, jelzőkkel
    setdev(joy, {{vt::AUX_MASTER, 200, 2}, {vt::AUX_HYD_LIFT_UP, 201, 2}});
    setdev(other, {{vt::AUX_LIGHT, 200, 2}});   // nincs a buszon: nem küldjük
    tick(10);
    auxl_label_t l{};
    CHECK(find(200) && auxl_decode(find(200)->data(), 8, &l));
    CHECK(l.msg == AUXL_MSG_LABEL && l.input_addr == 0x91 && l.catalog == AUXL_CAT_MASTER);
    CHECK((l.flags & AUXL_FLAG_TOGGLE) && l.state == AUXL_STATE_OFF && AUXL_ICONSET_OF(l.flags) == AUXL_ICONSET_SPRAYER);
    CHECK(find(201) && auxl_decode(find(201)->data(), 8, &l));
    CHECK(l.catalog == AUXL_CAT_HYD_LIFT_UP && (l.flags & AUXL_FLAG_HOLD) && l.state == AUXL_STATE_NONE);
    for (const auto &f : sent) CHECK(f[1] == 0x91);
    // állapotváltás: azonnal, a lassú kör előtt
    sent.clear();
    master = AUXL_STATE_ON;
    tick(20, 1);
    CHECK(find(200) && auxl_decode(find(200)->data(), 8, &l) && l.state == AUXL_STATE_ON);
    CHECK(!find(201));
    // lassú kör: AUXL_REFRESH_MS után minden sor újra
    sent.clear();
    tick(20 + AUXL_REFRESH_MS, 4);
    CHECK(find(200) && find(201));
    // a MASTER lekerül a 200-asról: törlés megy ki, a 201 marad
    sent.clear();
    setdev(joy, {{vt::AUX_HYD_LIFT_UP, 201, 2}});
    tick(30 + AUXL_REFRESH_MS, 4);
    CHECK(find(200) && auxl_decode(find(200)->data(), 8, &l) && l.msg == AUXL_MSG_CLEAR);
    // a küldés sikertelen: nem akad el, a következő körben újra
    sent.clear();
    aux.label_tick(40 + 2 * AUXL_REFRESH_MS, act, resolve, state, [](const std::uint8_t *) { return false; });
    tick(40 + 4 * AUXL_REFRESH_MS, 4);
    CHECK(find(201));
    // elavult sor nem megy ki: a sorban álló régi címke helyett csak az új hozzárendelés (nem villan vissza)
    sent.clear();
    setdev(joy, {{vt::AUX_SEC1, 202, 2}, {vt::AUX_HYD_LIFT_UP, 201, 2}});
    tick(50 + 6 * AUXL_REFRESH_MS, 1);
    setdev(joy, {{vt::AUX_SEC2, 202, 2}, {vt::AUX_HYD_LIFT_UP, 201, 2}});   // átállítás, mielőtt kiment
    tick(60 + 6 * AUXL_REFRESH_MS, 8);
    {
        bool stale_after_new = false, new_seen = false;
        for (const auto &f : sent) {
            auxl_label_t x{};
            CHECK(auxl_decode(f.data(), 8, &x));
            if (x.input_obj != 202) continue;
            if (x.catalog == AUXL_CAT_SECTION1 + 1) new_seen = true;
            else if (new_seen && x.catalog == AUXL_CAT_SECTION1) stale_after_new = true;
        }
        CHECK(new_seen && !stale_after_new);
    }
    CHECK(find(202) && auxl_decode(find(202)->data(), 8, &l) && l.catalog == AUXL_CAT_SECTION1 + 1);
    // egy bemeneten két funkciónk: csak a legutóbb hozzárendelt megy (nem villog felváltva)
    sent.clear();
    setdev(joy, {{vt::AUX_SEC2, 202, 2}, {vt::AUX_ACK, 202, 2}, {vt::AUX_HYD_LIFT_UP, 201, 2}});
    tick(65 + 7 * AUXL_REFRESH_MS, 8);
    for (const auto &f : sent) {
        auxl_label_t x{};
        CHECK(auxl_decode(f.data(), 8, &x));
        if (x.input_obj == 202) CHECK(x.catalog == AUXL_CAT_ACK);
    }
    CHECK(find(202));
    // a joystick (újra)megjelenik a buszon: azonnal megkapja, nem kell a lassú körre várni
    bool online = false;
    auto resolve2 = [&](std::uint64_t n) -> std::uint8_t { return online && n == joy ? 0x92 : 0xFE; };
    tick(70 + 8 * AUXL_REFRESH_MS, 1);
    sent.clear();
    aux.label_tick(80 + 8 * AUXL_REFRESH_MS, act, resolve2, state, send);   // eltűnt
    CHECK(sent.empty());
    online = true;
    aux.label_tick(90 + 8 * AUXL_REFRESH_MS, act, resolve2, state, send);   // megjelent, új címen
    CHECK(!sent.empty() && sent.back()[1] == 0x92);
    // a buszterhelés korlátos: egy hívás legfeljebb 4 keret
    std::vector<app::AuxAssignment> many;
    for (std::uint16_t i = 0; i < 8; ++i) many.push_back({static_cast<std::uint16_t>(vt::AUX_SEC1 + i), static_cast<std::uint16_t>(200 + i), 2});
    setdev(joy, many);
    sent.clear();
    aux.label_tick(100 + 8 * AUXL_REFRESH_MS, act, resolve2, state, send);
    CHECK(sent.size() <= 4);
    // a tárolt (preferált) lista NEM számít: a terminálon másik géphez rendelt gombról törlés megy ki,
    // akkor is, ha a preferált listában még ott a régi sor (ez okozta a két gép közti villogást)
    online = true;
    setdev(joy, {{vt::AUX_MASTER, 205, 2}});
    aux.store(joy, 1, {{vt::AUX_MASTER, 205, 2}});
    for (int i = 0; i < 8; ++i) aux.label_tick(200 + 9 * AUXL_REFRESH_MS, act, resolve2, state, send);
    setdev(joy, {});
    sent.clear();
    aux.label_tick(210 + 9 * AUXL_REFRESH_MS, act, resolve2, state, send);
    {
        auxl_label_t x{};
        bool cleared = false;
        for (const auto &f : sent)
            if (auxl_decode(f.data(), 8, &x) && x.input_obj == 205) cleared = x.msg == AUXL_MSG_CLEAR;
        CHECK(cleared);
    }
    sent.clear();
    for (int i = 0; i < 8; ++i) aux.label_tick(220 + 11 * AUXL_REFRESH_MS, act, resolve2, state, send);
    for (const auto &f : sent) CHECK(!(f[2] == 205 && f[0] == AUXL_MSG_LABEL));
    CHECK(auxl_is_label_id(0x18FFA591u) && !auxl_is_label_id(0x18EF2691u));
    CHECK(aux.json().find("\"labels_sent\"") != std::string::npos);
}

int main() {
    test_catalog();
    test_state();
    test_labels();
    std::printf("test_aux: %d ellenőrzés, %d hiba\n", checks, fails);
    return fails ? 1 : 0;
}
