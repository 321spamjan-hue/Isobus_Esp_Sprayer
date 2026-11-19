#pragma once
// Több fúvókás tartó (tandem / quattro): fúvókakombinációk, automata váltás a munkanyomás-tartomány szerint.
//  * A kombinációk (A, B, C, D sorok) az összesített névleges átfolyás (3 baron) szerint sorba rendezve;
//    a tiltott, a tartótípusnak nem megfelelő és a „max. együtt” feletti kombinációk kimaradnak, a
//    gyakorlatilag azonos átfolyásúak közül a kevesebb fúvókás marad.
//  * Egy kombináció munkatartománya fúvókahelyenként: q = q3 × √(p / 3) a p_work_min … p_work_max között.
//  * Két szomszédos kombináció közös tartományát a „Csepp / fedés 1–6” osztja: 1 = a nagyobb minél
//    hamarabb belép (nagy csepp), 6 = a kisebb minél tovább kitart (nagy nyomás, jó fedés). Visszaváltás
//    hiszterézissel, hogy a váltási pont körül ne kapcsolgasson.
#include "sprayer/settings.hpp"

#include <cstdint>
#include <string>

namespace sprayer {

constexpr int COMBO_COUNT = 15;
/// A kezelő által megadott sorrend (A = bit0 … D = bit3)
constexpr std::uint8_t COMBO_MASKS[COMBO_COUNT] = {0x1, 0x2, 0x4, 0x8, 0x3, 0x7, 0xF, 0xE, 0x6, 0xA, 0xC, 0x5, 0x9, 0xB, 0xD};

struct NozzleCombo {
    std::uint8_t mask = 0;     ///< sorok (bit0 A … bit3 D)
    std::uint8_t number = 0;   ///< a kombináció sorszáma (1–15)
    float q3 = 0.0f;           ///< összesített névleges átfolyás fúvókahelyenként 3 baron, l/perc
    float q_min = 0.0f;        ///< fúvókahelyenkénti átfolyás a munkanyomás minimumán
    float q_max = 0.0f;        ///< … és maximumán
};

/// Sorok száma a tartótípus szerint (egyes: 1, tandem: 2, quattro: 4).
int holder_rows(const Settings &s);
/// Egy sor (0 = A … 3 = D) fúvókájának névleges átfolyása 3 baron.
float row_q3(const Settings &s, int row);
/// Egy sor-maszk összesített névleges átfolyása.
float mask_q3(const Settings &s, std::uint8_t mask);
/// A kombináció megengedett nyomástartománya (a fúvókatípusok – ISO / CP4916 lapka – tartományának metszete).
void combo_pressure_range(const Settings &s, std::uint8_t mask, float &pmin, float &pmax);
/// A használható kombinációk, növekvő átfolyás szerint. Visszaadja a darabszámot.
int usable_combos(const Settings &s, NozzleCombo out[COMBO_COUNT]);
/// Váltási pont (fúvókahelyenkénti átfolyás, l/perc) a list[i] → list[i+1] között; gap = nincs átfedés.
float combo_switch_point(const Settings &s, const NozzleCombo &lo, const NozzleCombo &hi, bool *gap = nullptr);
/// Sebesség (km/h) adott fúvókahelyenkénti átfolyáshoz az előírt értéknél.
float speed_for_flow(float lpm_per_position, float rate_l_ha, float spacing_m);
/// Kombináció neve ("A", "A+C" …).
const char *combo_name(std::uint8_t mask);
/// A használható kombinációk JSON-ban (web / Windows diagram): [{"m":maszk,"n":"A+B","q3":..,"qmin":..,"qmax":..,
/// "lo":..,"hi":..}] – lo/hi: az aktív sáv átfolyása (l/perc/fúvókahely) a cseppméret-csúszka szerinti váltásokkal.
std::string nozzles_json(const Settings &s);

class NozzleSelector {
public:
    static constexpr float HYSTERESIS = 0.04f;   ///< visszaváltás a váltási pont alatt ennyivel (relatív)
    /// Automata választás: a jelenlegi kombinációból indulva lép a szomszédokra.
    /// @param q fúvókahelyenkénti cél-átfolyás (l/perc)
    std::uint8_t select(const Settings &s, float q);
    std::uint8_t current() const { return current_; }
    void force(std::uint8_t mask) { current_ = mask; }

private:
    std::uint8_t current_ = 0;
};

} // namespace sprayer
