#pragma once
// Számított kimenetek -> panel kimenetei (platformfüggetlen, host-on tesztelve).
//   * szelepkimenetek: főelzáró + szakaszok kiosztása a panel kimeneteire (pl. RCv1.7: 8 db, PCA9685)
//   * szabályzó H-híd: IN1 / IN2 kitöltés és engedélyezés
#include "sprayer/settings.hpp"
#include "sprayer/sprayer.hpp"

#include <cstdint>
#include <string>

namespace sprayer {

constexpr int MAX_BOARD_OUTPUTS = MAX_OUTPUTS;   // 4 × PCA9685

struct ValveMap {
    std::uint32_t on = 0;        ///< bit k = k. kimenet (0-tól) bekapcsolva (szelep nyit)
    std::uint32_t used = 0;      ///< bit k = a kimenethez van hozzárendelve funkció
    int main_index = -1;         ///< a főelzáró kimenete (-1 = nincs)
    int edge_index[2] = {-1, -1};///< szélszóró fúvókák kimenete (bal, jobb; -1 = nincs)
    int row_index[4] = {-1, -1, -1, -1}; ///< fúvókasorok (A–D) kimenete tandem / quattro tartónál
    int light_index = -1;        ///< munkalámpa kimenete
    int grease_index = -1;       ///< automata zsírzó kimenete
    /// szakaszolás a tartókkal: kimenet → (szakasz·4 + sor) + 1, 0 = nem tartó-kimenet
    std::uint8_t holder_of[MAX_BOARD_OUTPUTS] = {};
    int section_of[MAX_BOARD_OUTPUTS] = {};  ///< kimenet -> szakasz sorszáma (1-től), 0 = nem szakasz
    int sections_mapped = 0;     ///< ennyi szakasz kapott kimenetet
};

/// Kimenetkiosztás: a főelzáró a 'main_out', a szélszórók az 'edge_l_out' / 'edge_r_out' kimenetre
/// kerülnek (ha be vannak kapcsolva), a szakaszok sorban a többire.
/// Ha a kimenetek le vannak tiltva ('out_enable' = Nem), minden kimenet ki.
ValveMap map_valves(const Settings &s, const Outputs &o, int output_count);

/// Egy szelepkimenet két csatornájának szintje (kétvezetékes: zárásnál fordított polaritás).
/// Visszaadja a 2k / 2k+1 csatorna szintjét (first = 2k).
void valve_channel_levels(const Settings &s, bool on, bool &first_high, bool &second_high);
/// A főelzáró kimenetének két csatornája a saját üzemmódja (polaritásváltós / csak kivezérlés) és inverze szerint.
/// Egyszerű BE/KI fogyasztó (munkalámpa, zsírzó relé): 1. láb = BE, 2. láb mindig alacsony (GND).
void plain_output_levels(bool on, bool &first_high, bool &second_high);
void main_valve_levels(const Settings &s, bool open, bool &first_high, bool &second_high);
/// Szakaszolás a tartókkal (tandem / quattro, nincs szakaszszelep): kimenet = szakasz × fúvókasor.
bool holder_sectioning(const Settings &s);
/// A k. kimenet funkciója szövegesen (diagnosztika): „Főelzáró”, „3. szakasz”, „2B”, „Sor A” …
std::string output_label(const Settings &s, const ValveMap &m, int k);
/// Ennyi szelepkimenet van a panelen a bővítőkkel együtt (io_ext: 0..3 további PCA9685).
int board_output_count(const Settings &s, int base_outputs);

struct RegulatorDrive {
    float in1_pct = 0.0f;    ///< IN1 kitöltés, %
    float in2_pct = 0.0f;    ///< IN2 kitöltés, %
    bool enable = false;     ///< meghajtó (Cytron) engedélyezése
};
/// Motoros szelep: az irány szerint IN1 vagy IN2 kap PWM-et. Arányos szelep / hidromotor: csak IN1.
RegulatorDrive regulator_drive(const Settings &s, const Outputs &o);

} // namespace sprayer
