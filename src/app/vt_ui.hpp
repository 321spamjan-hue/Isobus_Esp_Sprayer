#pragma once
// VT kezelőfelület: az object pool objektumainak frissítése és a kezelői események feldolgozása.
// Ugyanez a logika fut a valódi ISOBUS terminálra és – külön példányban, saját oldalállapottal – a
// vezérlőben tárolt virtuális képernyőre (Windows-program, vt_sink.hpp).
#include "sprayer_app.hpp"
#include "vt_sink.hpp"

#include <atomic>
#include <cstdint>
#include <map>
#include <string>
#include <memory>
#include <mutex>
#include <utility>
#include <vector>

namespace app {

class HydroLink;

/// A valódi ISOBUS terminál mint kimenet.
std::unique_ptr<VtSink> make_real_vt_sink(std::shared_ptr<isobus::VirtualTerminalClient> client);

class VtUi {
public:
    VtUi(Shared &shared, std::unique_ptr<VtSink> sink);

    /// Kijelzés frissítése a pillanatkép alapján (kb. 200 ms-onként hívandó).
    void update(const Snapshot &snap);

    unsigned sent() const { return sent_; }
    /// gombesemények száma (diagnosztika): lenyomás, „még nyomva”, elengedés / megszakítás
    unsigned key_pressed() const { return key_ev_[0]; }
    unsigned key_held() const { return key_ev_[1]; }
    unsigned key_released() const { return key_ev_[2]; }
    unsigned failed() const { return failed_; }
    std::size_t cache_entries() const { return cache_.size(); }
    const char *page_name() const;
    VtSink &sink() { return *sink_; }

    // kezelői események (VT eseményszál, AUX-N vagy web); activation: 0 elengedve, 1 lenyomva, 2 nyomva
    // tartva, 3 megszakítva (ISO 11783-6)
    void on_softkey(std::uint16_t object, std::uint8_t activation);
    void on_button(std::uint16_t object, std::uint8_t activation);
    void on_numeric(std::uint16_t object, std::uint32_t value);

    /// a VT esemény-diszpécsereire feliratkozik (valódi terminálnál)
    void attach(isobus::VirtualTerminalClient &client);

    /// hidraulikamodul (ISOBUS): a Hidraulika oldal és az AUX-N hidraulikafunkciók ezen keresztül
    void set_hydro(HydroLink *h) { hydro_ = h; }
    /// a nyomva tartott hidraulikagombok frissítése (≤ 100 ms-onként hívandó); ha a terminál 1 s-ig nem
    /// jelez „nyomva” állapotot, a gomb elenged
    void hydro_tick();

private:
    enum class Page : std::uint8_t { Main, Sections, Info, Menu, Settings, Alarm, Group, Tank, Nozzles, NozDiag, Hydro };

    void go(Page page, std::uint16_t mask = 0);

    // gyorsítótárazott küldés: csak változáskor, sikertelen küldésnél a következő ciklus újrapróbálja
    bool budget_ok() const { return budget_ > 0; }
    void num(std::uint16_t id, std::int64_t value);
    void shown(std::uint16_t id, bool show);
    void fill(std::uint16_t fill_id, std::uint8_t colour);
    void size(std::uint16_t id, int w, int h);
    void pos(std::uint16_t parent, std::uint16_t child, int x, int y);
    void active_mask(std::uint16_t mask);
    void softkeys(std::uint16_t mask, std::uint16_t sk);
    bool cached(std::uint32_t key, std::uint32_t value) const;
    void remember(std::uint32_t key, std::uint32_t value);
    int sc(int design_px) const;

    void update_main(const Snapshot &s);
    void update_sections(const Snapshot &s);
    void update_info(const Snapshot &s);
    void update_inputs(const Snapshot &s);
    void update_pages(const Snapshot &s);
    void update_main_keys(const Snapshot &s);
    void update_diag(const Snapshot &s);
    void update_tank(const Snapshot &s);
    void update_nozzles(const Snapshot &s);
    void update_visibility(const Snapshot &s);
    void update_hydro();
    void text(std::uint16_t id, const std::string &utf8, std::size_t max_chars);
    /// hidraulikagomb: true, ha a kód hidraulikafunkció volt (lenyomás / tartás / elengedés kezelve)
    bool hydro_key(std::uint16_t id, bool pressed, bool held, bool released);
    void open_page(int page_index);
    void open_group(int group_index);

    Shared &shared_;
    std::unique_ptr<VtSink> sink_;
    std::recursive_mutex mx_;   ///< update() és az eseménykezelők között (cache_)
    /// Gyorsítótár: (parancs << 16 | objektum) → utoljára elküldött érték, rendezett vektorban (8 bájt /
    /// bejegyzés – a korábbi hash-tábla ~30 bájt / bejegyzés helyett; PSRAM nélküli panelen ez sokat számít).
    std::vector<std::pair<std::uint32_t, std::uint32_t>> cache_;
    bool was_connected_ = false;
    float scale_ = 1.0f;
    int budget_ = 0;
    unsigned sent_ = 0, failed_ = 0;

    // Az eseményszál csak ezeket állítja; minden VT parancsot az update() küld.
    std::atomic<std::uint8_t> page_{static_cast<std::uint8_t>(Page::Main)};
    std::atomic<std::uint16_t> page_mask_{0};
    std::atomic<bool> nozzles_from_menu_{false}; ///< a FÚVÓKÁK egység a Beállítások menüből nyílt (vissza oda)
    std::atomic<int> main_sk_page_{0};        ///< a főlap softkey lapja (0..2), körbe lapoz
    std::atomic<std::int64_t> last_key_ms_{0};///< utolsó gombnyomás (a 2. / 3. lapról 15 s után vissza az 1.-re)
    std::atomic<int> settings_page_{-1};      ///< az éppen nyitott beállítóoldal (vt::PAGES index)
    std::atomic<int> group_{-1};              ///< az éppen nyitott csoport (vt::GROUPS index)
    std::atomic<std::uint8_t> page_before_alarm_{static_cast<std::uint8_t>(Page::Main)};
    std::atomic<std::uint16_t> mask_before_alarm_{0};
    std::atomic<bool> alarm_shown_{false};

    // hidraulika
    std::atomic<HydroLink *> hydro_{nullptr};
    struct HeldKey {
        std::uint16_t key;
        int cmd, dir;
        bool aux;              ///< AUX-N bemenet (nem softkey)
        std::int64_t start_ms;
        std::int64_t last_ms;
    };
    std::atomic<unsigned> key_ev_[3] = {};
    /// a terminál (softkey) / az AUX eszköz küld-e ismételt „még nyomva” üzenetet – csak akkor figyeljük a
    /// kimaradását; ha nem küld, a gomb az elengedés üzenetig él (a modul max. mozgásideje így is korlátoz)
    std::atomic<bool> held_seen_vt_{false}, held_seen_aux_{false};
    std::vector<HeldKey> held_;                 ///< nyomva tartott hidraulikagombok (mx_ alatt)
    int slot_cmd_[8] = {-1, -1, -1, -1, -1, -1, -1, -1};   ///< a Hidraulika softkey-k jelentése (aktuális lap)
    int slot_dir_[8] = {};
    std::atomic<int> hpage_{0};
    int hpages_ = 1;
    bool hydro_seen_ = false;
    std::map<std::uint16_t, std::string> str_cache_;   ///< elküldött szövegek (változó szövegű kimenetek)
};

} // namespace app
