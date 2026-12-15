#pragma once
// Hidraulikamodul – vezérlőmag (platformfüggetlen, PC-n tesztelhető).
//
// A modul a gép hidraulikáját hajtja végre: keretemelés, billentés, szárnybillentés, ingazár, kézi vonórúd,
// két szabad funkció és a keretnyitás (1–4 szelep, sorrendben). Minden mozgás csak nyomva tartott parancsra
// megy: a parancsot a forrás (web, később ISOBUS / AUX-N) legfeljebb HOLD_TIMEOUT_MS-onként megismétli, ha
// elmarad, a mozgás megáll.
#include <cstdint>
#include <string>
#include <vector>

namespace hydro {

constexpr int BASE_OUTPUTS = 8;       ///< a Waveshare saját 8 reléje
constexpr int MAX_OUTPUTS = 16;       ///< + egy relébővítő (TCA9554, 0x21) → 9–16
constexpr int INPUT_COUNT = 8;        ///< DI1..DI8 (végálláskapcsolók)
constexpr std::uint32_t HOLD_TIMEOUT_MS = 300;   ///< ennyi ideig érvényes egy nyomva tartott parancs
constexpr std::uint32_t STOP_RELEASE_MS = 500;   ///< STOP után ennyi ideig minden gombot fel kell engedni

enum Func : std::uint8_t {
    LIFT,      ///< keretemelés (0 = fel, 1 = le)
    TILT,      ///< keretbillentés (0 = balra, 1 = jobbra)
    WING_L,    ///< bal szárny billentés (0 = fel, 1 = le)
    WING_R,    ///< jobb szárny billentés
    LOCK,      ///< ingazár (0 = zár, 1 = old)
    DRAWBAR,   ///< vonórúd kézi (0 = balra, 1 = jobbra)
    AUX1,      ///< szabad funkció, saját névvel
    AUX2,
    FOLD1,     ///< nyitószelepek (0 = nyit, 1 = csuk); a jelentésük a nyitási változattól függ
    FOLD2,
    FOLD3,
    FOLD4,
    FUNC_COUNT
};
constexpr int FOLD_ALL = FUNC_COUNT;   ///< virtuális parancs: teljes nyitás / csukás sorrendben
constexpr int CMD_COUNT = FUNC_COUNT + 1;

inline bool is_fold(int f) { return f >= FOLD1 && f <= FOLD4; }

enum class Ctrl : std::uint8_t {
    None = 0,       ///< nincs ilyen funkció a gépen
    TwoCoil = 1,    ///< saját irányváltó szelep, irányonként egy tekercs (2 kimenet)
    Selector = 2,   ///< funkcióválasztó szelep, az irányt a traktor kara adja (1 kimenet)
};

struct FuncCfg {
    std::uint8_t ctrl = 0;               ///< Ctrl
    std::uint8_t out[2] = {0, 0};        ///< kimenet 1..16 irányonként (választószelepnél csak out[0]); 0 = nincs
    std::uint8_t end_in[2] = {0, 0};     ///< végálláskapcsoló bemenet 1..8 irányonként; 0 = nincs
    float max_s = 20.0f;                 ///< max. mozgásidő (végállás nélkül: ennyi után „kész”)
    char name[24] = "";                  ///< csak a szabad funkciókhoz
};

struct Config {
    std::uint8_t enabled = 0;            ///< van-e hidraulika
    std::uint8_t ext_relays = 0;         ///< 1 = relébővítő a 0x21 címen (kimenet 9–16)
    std::uint8_t pressure_out = 0;       ///< közös nyomásszelep kimenete (0 = nincs): minden mozgásnál BE
    std::uint8_t fold_valves = 0;        ///< nyitószelepek száma 0..4
    std::uint8_t in_nc = 0;              ///< bemenetenként (bit 0 = DI1): 1 = nyitó (NC) kapcsoló
    std::uint8_t single_motion = 1;      ///< egyszerre csak egy funkció mozoghat
    std::uint8_t lock_fold_speed = 1;    ///< nyitás / csukás csak álló gépnél
    float fold_max_kmh = 1.0f;
    std::uint8_t lock_fold_lifted = 0;   ///< nyitás / csukás csak emelt keretnél (emelés „fel” végállás)
    FuncCfg f[FUNC_COUNT];
};

/// Miért nem mozog egy funkció, amit kértek
enum class Block : std::uint8_t {
    None = 0,
    NotConfigured,   ///< nincs beállítva
    Fault,           ///< időtúllépés végállással: a gomb felengedéséig tiltva
    SpeedUnknown,    ///< nyitás csak álló gépnél, de nincs sebességadat
    Speed,           ///< a gép mozog
    NoLiftSwitch,    ///< „csak emelt keretnél”, de nincs emelés-végállás beállítva
    NotLifted,       ///< a keret nincs fent
    AtEnd,           ///< végálláson (kapcsoló)
    TimeUp,          ///< végállás nélkül: letelt a mozgásidő
    OtherMoving,     ///< egyszerre csak egy funkció
    Stop,            ///< STOP: minden gombot fel kell engedni
    Disabled,        ///< a hidraulika ki van kapcsolva
    BothDirs,        ///< egyszerre mindkét irányt kérték
};

struct Inputs {
    std::uint8_t di_raw = 0;     ///< bemenetek: 1 = feszültség van a bemeneten (bit 0 = DI1)
    bool speed_valid = false;
    float speed_kmh = 0.0f;
};

struct FuncState {
    std::int8_t moving = -1;     ///< mozgás iránya, -1 = áll
    Block block = Block::None;   ///< az utolsó kérés tiltásának oka
    bool fault = false;
    float run_s = 0.0f;          ///< folyamatos mozgás ideje
    float t[2] = {0.0f, 0.0f};   ///< nyitószelepeknél: az irányban összesen megtett idő
};

// ------------------------------------------------------------------ beállítás
Config default_config();
std::string config_to_text(const Config &c);
/// key=value soros szöveg; az ismeretlen kulcsokat kihagyja, a hiányzók az alapértéken maradnak
Config config_from_text(const std::string &text);
/// hibák listája (üres = rendben); hibás beállítást a modul nem ment el
std::vector<std::string> validate(const Config &c);

const char *func_key(int f);                  ///< "lift", "tilt", … "fold4", "fold"
std::string func_name(const Config &c, int f);
const char *dir_name(int f, int dir);
/// a nyitószelep fokozata (1 = belső, 2 = külső) a nyitási változat szerint; 0 = nincs ilyen szelep
int fold_stage(const Config &c, int f);
bool func_configured(const Config &c, int f);
const char *block_text(Block b);
int output_count(const Config &c);

// ------------------------------------------------------------------ vezérlő
class Controller {
public:
    Controller();
    void configure(const Config &c);
    const Config &config() const { return cfg_; }

    /// nyomva tartott parancs (cmd: Func vagy FOLD_ALL, dir 0/1); HOLD_TIMEOUT_MS-on belül ismételni kell
    void hold(int cmd, int dir, std::uint32_t now_ms);
    /// a gomb felengedése: azonnal megáll (nem várja ki a HOLD_TIMEOUT_MS-ot)
    void release(int cmd, int dir);
    /// szerviz: egy kimenet (1..16) próbája nyomva tartással; csak ha egy funkció sem mozog
    void hold_test(int out, std::uint32_t now_ms);
    /// mindent leállít; újra mozogni csak az összes gomb felengedése után lehet
    void stop(std::uint32_t now_ms);

    void tick(std::uint32_t now_ms, const Inputs &in);

    std::uint16_t outputs() const { return out_; }       ///< bit k = kimenet k+1
    bool guard() const { return guard_; }                ///< őrrelé: csak mozgás közben, hibátlan állapotban
    bool stopped() const { return stop_latched_; }
    std::uint8_t inputs_active() const { return di_; }   ///< NC-vel korrigálva, 1 = működtetve
    const FuncState &state(int f) const { return st_[f]; }
    Block fold_all_block() const { return fold_block_; }
    int fold_all_stage() const { return fold_stage_now_; }   ///< 0 = nincs folyamatban
    bool end_active(int f, int dir) const;
    std::string status_json(const Inputs &in) const;

private:
    struct Hold {
        std::uint32_t ts = 0;      ///< utolsó frissítés
        std::uint32_t start = 0;   ///< a nyomás kezdete
        bool on = false;
    };
    bool fresh(const Hold &h, std::uint32_t now) const;
    bool done_dir(int f, int dir) const;
    Block interlock(int f, const Inputs &in) const;

    Config cfg_;
    Hold hold_[CMD_COUNT][2];
    Hold test_[MAX_OUTPUTS];
    FuncState st_[FUNC_COUNT];
    std::uint16_t out_ = 0;
    bool guard_ = false;
    bool stop_latched_ = false;
    std::uint32_t last_ms_ = 0;
    bool have_last_ = false;
    std::uint8_t di_ = 0;
    Block fold_block_ = Block::None;
    int fold_stage_now_ = 0;
    int active_cmd_ = -1;                  ///< az éppen mozgó parancs (egyszerre egy funkció módban)
    std::uint32_t stop_ts_ = 0;
    std::int8_t run_dir_[FUNC_COUNT] = {};  ///< a folyamatos idő iránya (-1 = nincs)
};

} // namespace hydro
