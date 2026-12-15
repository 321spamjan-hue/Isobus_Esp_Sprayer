#pragma once
// Hidraulikamodul ↔ permetezővezérlő kapcsolat az ISOBUS-on (platformfüggetlen kódolás / dekódolás).
//
// Gyártói üzenetek (Proprietary B, PDU2, broadcast), 8 bájt, az első bájt mindig MAGIC:
//   PGN_CMD    (vezérlő → modul, 100 ms-onként; modul nélkül 1 s-onként):
//       [0] MAGIC  [1] VERSION  [2] jelzők (bit0 STOP, bit1 funkciólista kérés)  [3] sorszám
//       [4..7] nyomva tartott parancsok: bit (cmd * 2 + irány), cmd = Func / FOLD_ALL
//   PGN_STATUS (modul → vezérlő), a [1] bájt az üzenet típusa:
//       T_STATE  100 ms: [2] jelzők  [3..5] mozgás funkciónként 2 bit (0 áll, 1 = irány 0, 2 = irány 1)
//                        [6] alsó 4 bit: nyitási fokozat, felső 4 bit: a teljes nyitás tiltásának oka  [7] sorszám
//       T_ENDS   100 ms: [2..4] végállások (bit f * 2 + irány)  [5..6] hibák (bit f)  [7] beállítás-verzió
//       T_BLOCKS 100 ms: [2..7] tiltás oka funkciónként 4 bit (Block)
//       T_FUNC   kérésre / változáskor: [2] funkció  [3] vezérlés (Ctrl)  [4] bit0-1 van végállás irányonként,
//                        bit2-3 nyitási fokozat  [5] nyitószelepek száma  [6] beállítás-verzió  [7] jelzők (bit0 en)
//       T_NAME   kérésre / változáskor: [2] funkció (AUX1/AUX2)  [3] rész (0..5)  [4..7] 4 bájt a névből (UTF-8)
#include "hydro/hydro.hpp"

#include <array>
#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace hydro {
namespace link {

constexpr std::uint32_t PGN_STATUS = 0xFF5A;   ///< modul → vezérlő
constexpr std::uint32_t PGN_CMD = 0xFF5B;      ///< vezérlő → modul
constexpr std::uint8_t MAGIC = 0xA5;
constexpr std::uint8_t VERSION = 1;
constexpr std::uint8_t T_STATE = 0x01, T_ENDS = 0x02, T_BLOCKS = 0x03, T_FUNC = 0x10, T_NAME = 0x11;
constexpr std::uint32_t CMD_PERIOD_MS = 100;        ///< parancs / életjel, ha van modul vagy nyomnak valamit
constexpr std::uint32_t CMD_IDLE_PERIOD_MS = 1000;  ///< életjel, ha nincs modul a buszon
constexpr std::uint32_t STATUS_PERIOD_MS = 100;
constexpr std::uint32_t LINK_TIMEOUT_MS = 1000;     ///< ennyi csend után a kapcsolat megszakadt

using Frame = std::array<std::uint8_t, 8>;

// state jelzők (T_STATE [2])
constexpr std::uint8_t S_ENABLED = 0x01, S_GUARD = 0x02, S_STOP = 0x04, S_SPEED_OK = 0x08, S_LINK = 0x10,
                       S_FAULT = 0x20, S_RELAY_OK = 0x40;

struct Command {
    bool stop = false;
    bool want_funclist = false;
    std::uint8_t seq = 0;
    std::uint32_t hold_mask = 0;   ///< bit (cmd * 2 + irány)
};
Frame encode_command(const Command &c);
bool decode_command(const std::uint8_t *data, std::size_t len, Command &out);

/// a modul állapota, ahogy a vezérlő látja
struct ModuleState {
    std::uint8_t flags = 0;
    std::int8_t moving[FUNC_COUNT];
    std::uint32_t ends = 0;        ///< bit f * 2 + irány
    std::uint16_t faults = 0;
    Block block[FUNC_COUNT];
    std::uint8_t fold_stage = 0;
    Block fold_block = Block::None;
    std::uint8_t cfg_ver = 0;
    ModuleState();
};
/// a modul vezérlőjéből (a modulban); relay_ok / link: a modul saját diagnosztikája
ModuleState state_of(const Controller &c, bool speed_ok, bool relay_ok, bool link_ok, std::uint8_t cfg_ver);
std::array<Frame, 3> encode_state(const ModuleState &s, std::uint8_t seq);

/// A modulban: a vezérlő parancskeretének alkalmazása. A korábban nyomott, most hiányzó parancsokat azonnal
/// elengedi; a STOP felfutó élére leállít.
struct CommandApplier {
    std::uint32_t prev_mask = 0;
    bool prev_stop = false;
    void apply(Controller &c, const Command &cmd, std::uint32_t now_ms);
    /// a vezérlő elhallgatott: amit ő nyomott, az elenged
    void link_lost(Controller &c);
};

/// a funkciólista keretei (FUNC minden funkcióra + NAME a szabad funkciók nevéhez)
std::vector<Frame> encode_funclist(const Config &c, std::uint8_t cfg_ver);

// ------------------------------------------------------------------ vezérlő oldal
/// A permetezővezérlő oldali kliens: nyomva tartott parancsok gyűjtése (web, VT, AUX-N), parancskeret
/// készítése, a modul állapotának és funkciólistájának tárolása.
class Client {
public:
    void hold(int cmd, int dir, std::uint32_t now_ms);
    void release(int cmd, int dir);   ///< felengedés: a következő keretben már nincs benne (azonnal megy)
    void stop(std::uint32_t now_ms);
    /// true: küldeni kell (periódus lejárt vagy változott a nyomva tartott parancsok köre)
    bool poll_command(std::uint32_t now_ms, Frame &out);
    /// a modul PGN_STATUS kerete
    void on_frame(const std::uint8_t *data, std::size_t len, std::uint32_t now_ms);

    bool connected(std::uint32_t now_ms) const;
    bool funclist_complete() const;
    const ModuleState &state() const { return st_; }
    /// a funkciólistából visszaállított séma (nevekhez, fokozatokhoz – kimenetek nélkül)
    const Config &config() const { return cfg_; }
    /// a modul webes állapotával azonos szerkezetű JSON (+ "link")
    std::string json(std::uint32_t now_ms) const;

private:
    std::uint32_t mask(std::uint32_t now_ms) const;
    std::uint32_t hold_ts_[CMD_COUNT * 2] = {};
    bool hold_on_[CMD_COUNT * 2] = {};
    bool stop_pending_ = false;
    std::uint32_t stop_until_ = 0;
    std::uint32_t last_sent_ = 0;
    bool sent_once_ = false;
    std::uint32_t last_mask_ = 0;
    std::uint8_t seq_ = 0;
    std::uint32_t last_rx_ = 0;
    bool rx_once_ = false;
    std::uint32_t last_req_ = 0;
    ModuleState st_;
    Config cfg_;
    std::uint16_t func_seen_ = 0;   ///< mely funkciók T_FUNC kerete jött meg az aktuális verzióból
    std::uint8_t list_ver_ = 0;
    bool list_ver_valid_ = false;
    char names_[2][24] = {};
    std::uint8_t name_parts_[2] = {};
};

} // namespace link
} // namespace hydro
