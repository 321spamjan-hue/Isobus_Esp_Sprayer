// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/params_def.py, generátor: tools/gen_params.py
#pragma once
#include <cstddef>
#include <cstdint>

namespace sprayer {
constexpr int MAX_SECTIONS = 16;

struct Settings {
    float rate1;
    float rate2;
    float rate3;
    std::int32_t rate_preset;
    float rate_step_pct;
    float spray_min_speed;
    float reg_min_speed;
    float width_m;
    std::int32_t section_count;
    std::int32_t section_mode;
    std::int32_t sec_equal;
    float sec_w[MAX_SECTIONS];
    std::int32_t reg_type;
    std::int32_t reg_is_main;
    float pwm_min_pct;
    float pwm_max_pct;
    float ramp_up_pct_s;
    float ramp_down_pct_s;
    float tolerance_pct;
    std::int32_t reg_gain;
    std::int32_t pwm_freq_hz;
    std::int32_t dir_invert;
    float motor_travel_s;
    float prop_start_pct;
    std::int32_t speed_src;
    std::int32_t isobus_speed_pref;
    float wheel_ppm;
    float sim_speed;
    std::int32_t speed_timeout_ms;
    float flow_ppl;
    float calib_density;
    float no_flow_timeout_s;
    std::int32_t press_src;
    std::int32_t nozzle_iso;
    float nozzle_spacing;
    std::int32_t press_ch;
    float press_v0;
    float press_v1;
    float press_range;
    float press_offset;
    float press_min;
    float press_max;
    float tank_size;
    float tank_warn;
    std::int32_t tc_enable;
    std::int32_t tc_sec;
    std::int32_t tc_geo;
    std::int32_t machine_type;
    float boom_x_m;
    float hitch_axle_m;
    float boom_y_m;
    std::int32_t delay_on_ms;
    std::int32_t delay_off_ms;
    float sec_x[MAX_SECTIONS];
    std::int32_t holder_type;
    std::int32_t noz_iso_b;
    std::int32_t noz_iso_c;
    std::int32_t noz_iso_d;
    std::int32_t noz_mode;
    float p_work_min;
    float p_work_max;
    std::int32_t droplet;
    std::int32_t noz_max;
    std::int32_t noz_overlap_ms;
    std::int32_t comb1;
    std::int32_t comb2;
    std::int32_t comb3;
    std::int32_t comb4;
    std::int32_t comb5;
    std::int32_t comb6;
    std::int32_t comb7;
    std::int32_t comb8;
    std::int32_t comb9;
    std::int32_t comb10;
    std::int32_t comb11;
    std::int32_t comb12;
    std::int32_t comb13;
    std::int32_t comb14;
    std::int32_t comb15;
    std::int32_t out_enable;
    std::int32_t main_out;
    std::int32_t valve_wiring;
    std::int32_t main_mode;
    std::int32_t main_invert;
    std::int32_t io_ext;
    std::int32_t valve_invert;
    std::int32_t noz_out_a;
    std::int32_t noz_out_b;
    std::int32_t noz_out_c;
    std::int32_t noz_out_d;
    std::int32_t edge_l_mode;
    std::int32_t edge_l_sec;
    std::int32_t edge_l_out;
    std::int32_t edge_r_mode;
    std::int32_t edge_r_sec;
    std::int32_t edge_r_out;
    std::int32_t aog_enable;
    std::int32_t aog_ip_mode;
    char aog_ip[16];
    std::int32_t sec_src;
    std::int32_t aog_paint;
    std::int32_t sim_flow;
    float sim_max_lpm;
    std::int32_t sim_wheel;
    char wifi_pass[33];
    std::int32_t ecu_instance;
};

enum class ParamKind : std::uint8_t { Float, Int, Enum, Bool, Str };

struct ParamDef {
    const char *key;
    const char *group;
    const char *label;
    const char *vt_label;
    const char *unit;
    const char *help;
    ParamKind kind;
    float min, max, step, def;
    std::uint8_t decimals;
    const char *const *options;
    std::uint8_t option_count;
    std::uint16_t offset;
    const char *def_str;
    std::uint16_t vt_input_id;
    const char *vt_page;
};

struct GroupDef { const char *id; const char *label; const char *icon; };

enum ParamId : std::uint16_t {
    P_rate1 = 0,
    P_rate2 = 1,
    P_rate3 = 2,
    P_rate_preset = 3,
    P_rate_step_pct = 4,
    P_spray_min_speed = 5,
    P_reg_min_speed = 6,
    P_width_m = 7,
    P_section_count = 8,
    P_section_mode = 9,
    P_sec_equal = 10,
    P_sec_w1 = 11,
    P_sec_w2 = 12,
    P_sec_w3 = 13,
    P_sec_w4 = 14,
    P_sec_w5 = 15,
    P_sec_w6 = 16,
    P_sec_w7 = 17,
    P_sec_w8 = 18,
    P_sec_w9 = 19,
    P_sec_w10 = 20,
    P_sec_w11 = 21,
    P_sec_w12 = 22,
    P_sec_w13 = 23,
    P_sec_w14 = 24,
    P_sec_w15 = 25,
    P_sec_w16 = 26,
    P_reg_type = 27,
    P_reg_is_main = 28,
    P_pwm_min_pct = 29,
    P_pwm_max_pct = 30,
    P_ramp_up_pct_s = 31,
    P_ramp_down_pct_s = 32,
    P_tolerance_pct = 33,
    P_reg_gain = 34,
    P_pwm_freq_hz = 35,
    P_dir_invert = 36,
    P_motor_travel_s = 37,
    P_prop_start_pct = 38,
    P_speed_src = 39,
    P_isobus_speed_pref = 40,
    P_wheel_ppm = 41,
    P_sim_speed = 42,
    P_speed_timeout_ms = 43,
    P_flow_ppl = 44,
    P_calib_density = 45,
    P_no_flow_timeout_s = 46,
    P_press_src = 47,
    P_nozzle_iso = 48,
    P_nozzle_spacing = 49,
    P_press_ch = 50,
    P_press_v0 = 51,
    P_press_v1 = 52,
    P_press_range = 53,
    P_press_offset = 54,
    P_press_min = 55,
    P_press_max = 56,
    P_tank_size = 57,
    P_tank_warn = 58,
    P_tc_enable = 59,
    P_tc_sec = 60,
    P_tc_geo = 61,
    P_machine_type = 62,
    P_boom_x_m = 63,
    P_hitch_axle_m = 64,
    P_boom_y_m = 65,
    P_delay_on_ms = 66,
    P_delay_off_ms = 67,
    P_sec_x1 = 68,
    P_sec_x2 = 69,
    P_sec_x3 = 70,
    P_sec_x4 = 71,
    P_sec_x5 = 72,
    P_sec_x6 = 73,
    P_sec_x7 = 74,
    P_sec_x8 = 75,
    P_sec_x9 = 76,
    P_sec_x10 = 77,
    P_sec_x11 = 78,
    P_sec_x12 = 79,
    P_sec_x13 = 80,
    P_sec_x14 = 81,
    P_sec_x15 = 82,
    P_sec_x16 = 83,
    P_holder_type = 84,
    P_noz_iso_b = 85,
    P_noz_iso_c = 86,
    P_noz_iso_d = 87,
    P_noz_mode = 88,
    P_p_work_min = 89,
    P_p_work_max = 90,
    P_droplet = 91,
    P_noz_max = 92,
    P_noz_overlap_ms = 93,
    P_comb1 = 94,
    P_comb2 = 95,
    P_comb3 = 96,
    P_comb4 = 97,
    P_comb5 = 98,
    P_comb6 = 99,
    P_comb7 = 100,
    P_comb8 = 101,
    P_comb9 = 102,
    P_comb10 = 103,
    P_comb11 = 104,
    P_comb12 = 105,
    P_comb13 = 106,
    P_comb14 = 107,
    P_comb15 = 108,
    P_out_enable = 109,
    P_main_out = 110,
    P_valve_wiring = 111,
    P_main_mode = 112,
    P_main_invert = 113,
    P_io_ext = 114,
    P_valve_invert = 115,
    P_noz_out_a = 116,
    P_noz_out_b = 117,
    P_noz_out_c = 118,
    P_noz_out_d = 119,
    P_edge_l_mode = 120,
    P_edge_l_sec = 121,
    P_edge_l_out = 122,
    P_edge_r_mode = 123,
    P_edge_r_sec = 124,
    P_edge_r_out = 125,
    P_aog_enable = 126,
    P_aog_ip_mode = 127,
    P_aog_ip = 128,
    P_sec_src = 129,
    P_aog_paint = 130,
    P_sim_flow = 131,
    P_sim_max_lpm = 132,
    P_sim_wheel = 133,
    P_wifi_pass = 134,
    P_ecu_instance = 135,
    PARAM_COUNT = 136
};

constexpr std::size_t GROUP_COUNT = 8;
constexpr std::uint16_t VT_INPUT_BASE = 9000;
extern const ParamDef PARAMS[PARAM_COUNT];
extern const GroupDef GROUPS[GROUP_COUNT];

#ifdef SPRAYER_PARAMS_IMPLEMENTATION
static const char *const OPT_rate_preset[] = {"1. érték", "2. érték", "3. érték"};
static const char *const OPT_section_mode[] = {"Bypass-os", "Dinamikus"};
static const char *const OPT_sec_equal[] = {"Nem", "Igen"};
static const char *const OPT_reg_type[] = {"Motoros szelep (PWM+DIR)", "Arányos szelep / hidromotor (PWM)"};
static const char *const OPT_reg_is_main[] = {"Nem", "Igen"};
static const char *const OPT_dir_invert[] = {"Nem", "Igen"};
static const char *const OPT_speed_src[] = {"Kerékszenzor", "ISOBUS (GPS/radar/traktor)", "ISOBUS, kiesésnél kerék", "Szimulált", "AgOpenGPS (Ethernet)"};
static const char *const OPT_isobus_speed_pref[] = {"Automatikus", "Földsebesség (radar/GPS)", "Traktor kerék", "Gép által választott", "NMEA GPS (SOG)"};
static const char *const OPT_press_src[] = {"Elméleti (fúvókából számolva)", "Nyomásszenzor (analóg bemenet)"};
static const char *const OPT_nozzle_iso[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék"};
static const char *const OPT_press_ch[] = {"AIN0", "AIN1", "AIN2", "AIN3"};
static const char *const OPT_tc_enable[] = {"Nem", "Igen"};
static const char *const OPT_tc_sec[] = {"Nem", "Igen"};
static const char *const OPT_tc_geo[] = {"Nem", "Igen"};
static const char *const OPT_machine_type[] = {"Önjáró, első keret", "Önjáró, hátsó keret", "Függesztett", "Vontatott"};
static const char *const OPT_holder_type[] = {"Egyes (normál)", "Tandem (2 fúvóka)", "Quattro (4 fúvóka)"};
static const char *const OPT_noz_iso_b[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék"};
static const char *const OPT_noz_iso_c[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék"};
static const char *const OPT_noz_iso_d[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék"};
static const char *const OPT_noz_mode[] = {"Automata", "Kézi"};
static const char *const OPT_comb1[] = {"Nem", "Igen"};
static const char *const OPT_comb2[] = {"Nem", "Igen"};
static const char *const OPT_comb3[] = {"Nem", "Igen"};
static const char *const OPT_comb4[] = {"Nem", "Igen"};
static const char *const OPT_comb5[] = {"Nem", "Igen"};
static const char *const OPT_comb6[] = {"Nem", "Igen"};
static const char *const OPT_comb7[] = {"Nem", "Igen"};
static const char *const OPT_comb8[] = {"Nem", "Igen"};
static const char *const OPT_comb9[] = {"Nem", "Igen"};
static const char *const OPT_comb10[] = {"Nem", "Igen"};
static const char *const OPT_comb11[] = {"Nem", "Igen"};
static const char *const OPT_comb12[] = {"Nem", "Igen"};
static const char *const OPT_comb13[] = {"Nem", "Igen"};
static const char *const OPT_comb14[] = {"Nem", "Igen"};
static const char *const OPT_comb15[] = {"Nem", "Igen"};
static const char *const OPT_out_enable[] = {"Nem", "Igen"};
static const char *const OPT_main_out[] = {"Nincs külön kimenet", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_valve_wiring[] = {"Kétvezetékes (irányváltós nyit/zár)", "Egyvezetékes (csak nyitáskor táp)"};
static const char *const OPT_main_mode[] = {"Polaritásváltós (nyit / zár)", "Csak kivezérlés (táp = nyitva)"};
static const char *const OPT_main_invert[] = {"Nem", "Igen"};
static const char *const OPT_io_ext[] = {"Nincs", "PCA9685 a 0x41 címen"};
static const char *const OPT_valve_invert[] = {"Nem", "Igen"};
static const char *const OPT_noz_out_a[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_noz_out_b[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_noz_out_c[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_noz_out_d[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_edge_l_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_l_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_edge_r_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_r_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet"};
static const char *const OPT_aog_enable[] = {"Nem", "Igen"};
static const char *const OPT_aog_ip_mode[] = {"Fix IP", "DHCP"};
static const char *const OPT_sec_src[] = {"ISOBUS Task Controller", "AgOpenGPS"};
static const char *const OPT_aog_paint[] = {"Nem", "Igen"};
static const char *const OPT_sim_flow[] = {"Nem", "Igen"};
static const char *const OPT_sim_wheel[] = {"Nem", "Igen"};

const GroupDef GROUPS[GROUP_COUNT] = {
    {"rate", "Kijuttatás", "rate"},
    {"machine", "Gép", "machine"},
    {"nozzle", "Fúvóka és nyomás", "nozzle"},
    {"regulator", "Szabályzó", "regulator"},
    {"calib", "Mérés és kalibrálás", "calib"},
    {"outputs", "Kimenetek és szélszóró", "outputs"},
    {"tc", "Szakaszolás, TC, AgOpenGPS", "tc"},
    {"service", "Szerviz", "service"},
};

const ParamDef PARAMS[PARAM_COUNT] = {
    {"rate1", "rate", "Előírt érték 1", "Előírt érték 1", "l/ha", "", ParamKind::Float, 0.0f, 2000.0f, 1.0f, 200.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, rate1)), nullptr, 9000, "rate"},
    {"rate2", "rate", "Előírt érték 2", "Előírt érték 2", "l/ha", "", ParamKind::Float, 0.0f, 2000.0f, 1.0f, 150.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, rate2)), nullptr, 9001, "rate"},
    {"rate3", "rate", "Előírt érték 3", "Előírt érték 3", "l/ha", "", ParamKind::Float, 0.0f, 2000.0f, 1.0f, 250.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, rate3)), nullptr, 9002, "rate"},
    {"rate_preset", "rate", "Aktív előírt érték", "Aktív előírt érték", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_rate_preset, 3, static_cast<std::uint16_t>(offsetof(Settings, rate_preset)), nullptr, 9003, "rate"},
    {"rate_step_pct", "rate", "Léptetés (+/− gomb)", "Léptetés +/-", "%", "", ParamKind::Float, 1.0f, 50.0f, 1.0f, 10.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, rate_step_pct)), nullptr, 9004, "rate"},
    {"spray_min_speed", "rate", "Permetezés ez alatt ki", "Perm. ez alatt ki", "km/h", "Ennél lassabb haladásnál a főelzáró zár (0 = kikapcsolva).", ParamKind::Float, 0.0f, 20.0f, 0.1f, 1.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, spray_min_speed)), nullptr, 9005, "rate"},
    {"reg_min_speed", "rate", "Szabályzás ez alatt ki", "Szab. ez alatt ki", "km/h", "Ennél lassabb haladásnál a szabályzó a helyén marad, nem korrigál. Legalább akkora legyen, mint a 'Permetezés ez alatt ki'.", ParamKind::Float, 0.0f, 20.0f, 0.1f, 2.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, reg_min_speed)), nullptr, 9006, "rate"},
    {"width_m", "machine", "Munkaszélesség", "Munkaszélesség", "m", "", ParamKind::Float, 0.5f, 60.0f, 0.01f, 4.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, width_m)), nullptr, 9007, "machine"},
    {"section_count", "machine", "Szakaszok száma", "Szakaszok száma", "db", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, section_count)), nullptr, 9008, "machine"},
    {"section_mode", "machine", "Szakaszolás típusa", "Szakaszolás", "", "Bypass: a lekapcsolt szakasz a folyadékot visszavezeti, a szabályzás mindig a teljes munkaszélességre megy. Dinamikus: a szabályzás csak a bekapcsolt szakaszok szélességére megy.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_section_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, section_mode)), nullptr, 9009, "machine"},
    {"sec_equal", "machine", "Szakaszszélesség automatikus (egyenlő osztás)", "Egyenlő osztás", "", "Igen esetén a szakaszszélesség = munkaszélesség / szakaszok száma. Egyedi szélesség beírásakor automatikusan Nem-re vált.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_sec_equal, 2, static_cast<std::uint16_t>(offsetof(Settings, sec_equal)), nullptr, 9010, "machine"},
    {"sec_w1", "machine", "1. szakasz szélessége", "1. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 0 * sizeof(float)), nullptr, 9011, "sections_w"},
    {"sec_w2", "machine", "2. szakasz szélessége", "2. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 1 * sizeof(float)), nullptr, 9012, "sections_w"},
    {"sec_w3", "machine", "3. szakasz szélessége", "3. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 2 * sizeof(float)), nullptr, 9013, "sections_w"},
    {"sec_w4", "machine", "4. szakasz szélessége", "4. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 3 * sizeof(float)), nullptr, 9014, "sections_w"},
    {"sec_w5", "machine", "5. szakasz szélessége", "5. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 4 * sizeof(float)), nullptr, 9015, "sections_w"},
    {"sec_w6", "machine", "6. szakasz szélessége", "6. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 5 * sizeof(float)), nullptr, 9016, "sections_w"},
    {"sec_w7", "machine", "7. szakasz szélessége", "7. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 6 * sizeof(float)), nullptr, 9017, "sections_w"},
    {"sec_w8", "machine", "8. szakasz szélessége", "8. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 7 * sizeof(float)), nullptr, 9018, "sections_w"},
    {"sec_w9", "machine", "9. szakasz szélessége", "9. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 8 * sizeof(float)), nullptr, 9019, "sections_w"},
    {"sec_w10", "machine", "10. szakasz szélessége", "10. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 9 * sizeof(float)), nullptr, 9020, "sections_w"},
    {"sec_w11", "machine", "11. szakasz szélessége", "11. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 10 * sizeof(float)), nullptr, 9021, "sections_w"},
    {"sec_w12", "machine", "12. szakasz szélessége", "12. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 11 * sizeof(float)), nullptr, 9022, "sections_w"},
    {"sec_w13", "machine", "13. szakasz szélessége", "13. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 12 * sizeof(float)), nullptr, 9023, "sections_w"},
    {"sec_w14", "machine", "14. szakasz szélessége", "14. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 13 * sizeof(float)), nullptr, 9024, "sections_w"},
    {"sec_w15", "machine", "15. szakasz szélessége", "15. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 14 * sizeof(float)), nullptr, 9025, "sections_w"},
    {"sec_w16", "machine", "16. szakasz szélessége", "16. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 15 * sizeof(float)), nullptr, 9026, "sections_w"},
    {"reg_type", "regulator", "Szabályzó típusa", "Szabályzó típusa", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_type, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_type)), nullptr, 9027, "regulator"},
    {"reg_is_main", "regulator", "Szabályzó egyben főelzáró (csak motoros)", "Szabályzó=főelzáró", "", "Igen esetén leállításkor a motoros szabályzó végállásba fut (teljes visszakeringetés), indításkor visszaáll az utolsó helyzetébe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_is_main, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_is_main)), nullptr, 9028, "regulator"},
    {"pwm_min_pct", "regulator", "PWM minimum", "PWM minimum", "%", "", ParamKind::Float, 0.0f, 100.0f, 1.0f, 15.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_min_pct)), nullptr, 9029, "regulator"},
    {"pwm_max_pct", "regulator", "PWM maximum", "PWM maximum", "%", "", ParamKind::Float, 1.0f, 100.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_max_pct)), nullptr, 9030, "regulator"},
    {"ramp_up_pct_s", "regulator", "Felfutás", "Felfutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 50.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_up_pct_s)), nullptr, 9031, "regulator"},
    {"ramp_down_pct_s", "regulator", "Lefutás", "Lefutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 80.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_down_pct_s)), nullptr, 9032, "regulator"},
    {"tolerance_pct", "regulator", "Tolerancia", "Tolerancia", "%", "", ParamKind::Float, 0.5f, 30.0f, 0.5f, 3.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tolerance_pct)), nullptr, 9033, "regulator"},
    {"reg_gain", "regulator", "Szabályzási állandó (1 lassú – 10 gyors)", "Szab. állandó", "", "", ParamKind::Int, 1.0f, 10.0f, 1.0f, 5.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, reg_gain)), nullptr, 9034, "regulator"},
    {"pwm_freq_hz", "regulator", "PWM frekvencia", "PWM frekvencia", "Hz", "", ParamKind::Int, 20.0f, 5000.0f, 10.0f, 200.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_freq_hz)), nullptr, 9035, "regulator"},
    {"dir_invert", "regulator", "DIR irány megfordítása (motoros)", "DIR fordítva", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_dir_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, dir_invert)), nullptr, 9036, "regulator"},
    {"motor_travel_s", "regulator", "Motoros szelep teljes út ideje", "Szelep út ideje", "s", "A végálláshelyzet becsléséhez (főelzáró mód).", ParamKind::Float, 1.0f, 60.0f, 0.5f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, motor_travel_s)), nullptr, 9037, "regulator"},
    {"prop_start_pct", "regulator", "Kezdő PWM (arányos szelep)", "Kezdő PWM", "%", "Első indításkor ebből indul, utána a legutóbbi jó értékből.", ParamKind::Float, 0.0f, 100.0f, 1.0f, 35.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, prop_start_pct)), nullptr, 9038, "regulator"},
    {"speed_src", "calib", "Sebesség forrása", "Sebesség forrása", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_speed_src, 5, static_cast<std::uint16_t>(offsetof(Settings, speed_src)), nullptr, 9039, "speed"},
    {"isobus_speed_pref", "calib", "ISOBUS sebességüzenet", "ISOBUS üzenet", "", "Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_isobus_speed_pref, 5, static_cast<std::uint16_t>(offsetof(Settings, isobus_speed_pref)), nullptr, 9040, "speed"},
    {"wheel_ppm", "calib", "Kerékszenzor impulzus / 100 m", "Imp/100 m", "imp", "", ParamKind::Float, 1.0f, 100000.0f, 0.1f, 1000.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wheel_ppm)), nullptr, 9041, "speed"},
    {"sim_speed", "calib", "Szimulált sebesség", "Szimulált sebesség", "km/h", "", ParamKind::Float, 0.0f, 40.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_speed)), nullptr, 9042, "speed"},
    {"speed_timeout_ms", "calib", "Sebességjel időtúllépés", "Jel időtúllépés", "ms", "", ParamKind::Int, 200.0f, 10000.0f, 100.0f, 1500.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, speed_timeout_ms)), nullptr, 0, nullptr},
    {"flow_ppl", "calib", "Átfolyásmérő impulzus / liter", "Imp/liter", "imp/l", "", ParamKind::Float, 1.0f, 100000.0f, 0.01f, 600.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, flow_ppl)), nullptr, 9044, "flow_cal"},
    {"calib_density", "calib", "Sűrűség (kalibráláshoz, kg → l)", "Sűrűség", "kg/l", "Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00.", ParamKind::Float, 0.5f, 2.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, calib_density)), nullptr, 9045, "flow_cal"},
    {"no_flow_timeout_s", "calib", "'Nincs átfolyás' riasztás késleltetése", "Nincs átf. késl.", "s", "", ParamKind::Float, 1.0f, 60.0f, 0.5f, 5.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, no_flow_timeout_s)), nullptr, 0, nullptr},
    {"press_src", "nozzle", "Nyomás forrása", "Nyomás forrása", "", "Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja (q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_src, 2, static_cast<std::uint16_t>(offsetof(Settings, press_src)), nullptr, 9047, "pressure"},
    {"nozzle_iso", "nozzle", "Fúvóka ISO mérete – egyes tartó / tandem, quattro: A fúvóka", "Fúvóka (A) ISO", "", "Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · 04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_nozzle_iso, 11, static_cast<std::uint16_t>(offsetof(Settings, nozzle_iso)), nullptr, 9048, "nozzles"},
    {"nozzle_spacing", "nozzle", "Fúvókatávolság", "Fúvókatávolság", "m", "A fúvókák száma = munkaszélesség / fúvókatávolság.", ParamKind::Float, 0.1f, 2.0f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, nozzle_spacing)), nullptr, 9049, "nozzles"},
    {"press_ch", "nozzle", "Szenzor bemenete", "Szenzor bemenet", "", "RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_ch, 4, static_cast<std::uint16_t>(offsetof(Settings, press_ch)), nullptr, 9050, "pressure"},
    {"press_v0", "nozzle", "Szenzorfeszültség 0 baron", "Feszültség 0 bar", "V", "0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél (a Diagnosztika oldalon nyomás nélkül leolvasható).", ParamKind::Float, 0.0f, 5.5f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v0)), nullptr, 9051, "pressure"},
    {"press_v1", "nozzle", "Szenzorfeszültség a méréshatáron", "Feszültség max.", "V", "", ParamKind::Float, 0.1f, 5.5f, 0.01f, 4.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v1)), nullptr, 9052, "pressure"},
    {"press_range", "nozzle", "Szenzor méréshatára", "Méréshatár", "bar", "", ParamKind::Float, 1.0f, 100.0f, 0.5f, 10.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_range)), nullptr, 9053, "pressure"},
    {"press_offset", "nozzle", "Nullpont-korrekció", "Nullpont korr.", "bar", "Nyomásmentes állapotban a 'Nullázás' gomb állítja be.", ParamKind::Float, -5.0f, 5.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_offset)), nullptr, 9054, "pressure"},
    {"press_min", "nozzle", "Riasztás nyomás ez alatt (0 = ki)", "Min. nyomás", "bar", "", ParamKind::Float, 0.0f, 50.0f, 0.1f, 1.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_min)), nullptr, 9055, "pressure"},
    {"press_max", "nozzle", "Riasztás nyomás e fölött (0 = ki)", "Max. nyomás", "bar", "", ParamKind::Float, 0.0f, 100.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_max)), nullptr, 9056, "pressure"},
    {"tank_size", "machine", "Tartályméret", "Tartályméret", "l", "", ParamKind::Float, 10.0f, 20000.0f, 1.0f, 1000.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_size)), nullptr, 9057, "machine"},
    {"tank_warn", "machine", "Jelzés maradéknál", "Jelzés maradéknál", "l", "", ParamKind::Float, 0.0f, 20000.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_warn)), nullptr, 9058, "machine"},
    {"tc_enable", "tc", "Task Controller kliens", "TC kliens", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_enable)), nullptr, 9059, "geometry"},
    {"tc_sec", "tc", "Automatikus szakaszvezérlés (TC-SEC)", "TC-SEC", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_sec, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_sec)), nullptr, 9060, "geometry"},
    {"tc_geo", "tc", "Kijuttatási térkép (TC-GEO)", "TC-GEO", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_geo, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_geo)), nullptr, 9061, "geometry"},
    {"machine_type", "tc", "Géptípus", "Géptípus", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 2.0f, 0, OPT_machine_type, 4, static_cast<std::uint16_t>(offsetof(Settings, machine_type)), nullptr, 9062, "geometry"},
    {"boom_x_m", "tc", "Referenciapont → keret (fúvókák) távolság", "Ref. → keret", "m", "Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. Vontatott: a tengelytől a keretig.", ParamKind::Float, 0.0f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_x_m)), nullptr, 9063, "geometry"},
    {"hitch_axle_m", "tc", "Vonópont → tengely (csak vontatott)", "Vonópont → tengely", "m", "", ParamKind::Float, 0.0f, 30.0f, 0.01f, 3.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, hitch_axle_m)), nullptr, 9064, "geometry"},
    {"boom_y_m", "tc", "Keret oldaleltolása (+ jobbra)", "Oldaleltolás", "m", "", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_y_m)), nullptr, 9065, "geometry"},
    {"delay_on_ms", "tc", "Tehetetlenség BE", "Tehetetlenség BE", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 600.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_on_ms)), nullptr, 9066, "geometry"},
    {"delay_off_ms", "tc", "Tehetetlenség KI", "Tehetetlenség KI", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 300.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_off_ms)), nullptr, 9067, "geometry"},
    {"sec_x1", "tc", "1. szakasz előre/hátra eltolása (+ előre)", "1. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 0 * sizeof(float)), nullptr, 9068, "sections_x"},
    {"sec_x2", "tc", "2. szakasz előre/hátra eltolása (+ előre)", "2. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 1 * sizeof(float)), nullptr, 9069, "sections_x"},
    {"sec_x3", "tc", "3. szakasz előre/hátra eltolása (+ előre)", "3. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 2 * sizeof(float)), nullptr, 9070, "sections_x"},
    {"sec_x4", "tc", "4. szakasz előre/hátra eltolása (+ előre)", "4. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 3 * sizeof(float)), nullptr, 9071, "sections_x"},
    {"sec_x5", "tc", "5. szakasz előre/hátra eltolása (+ előre)", "5. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 4 * sizeof(float)), nullptr, 9072, "sections_x"},
    {"sec_x6", "tc", "6. szakasz előre/hátra eltolása (+ előre)", "6. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 5 * sizeof(float)), nullptr, 9073, "sections_x"},
    {"sec_x7", "tc", "7. szakasz előre/hátra eltolása (+ előre)", "7. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 6 * sizeof(float)), nullptr, 9074, "sections_x"},
    {"sec_x8", "tc", "8. szakasz előre/hátra eltolása (+ előre)", "8. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 7 * sizeof(float)), nullptr, 9075, "sections_x"},
    {"sec_x9", "tc", "9. szakasz előre/hátra eltolása (+ előre)", "9. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 8 * sizeof(float)), nullptr, 9076, "sections_x"},
    {"sec_x10", "tc", "10. szakasz előre/hátra eltolása (+ előre)", "10. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 9 * sizeof(float)), nullptr, 9077, "sections_x"},
    {"sec_x11", "tc", "11. szakasz előre/hátra eltolása (+ előre)", "11. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 10 * sizeof(float)), nullptr, 9078, "sections_x"},
    {"sec_x12", "tc", "12. szakasz előre/hátra eltolása (+ előre)", "12. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 11 * sizeof(float)), nullptr, 9079, "sections_x"},
    {"sec_x13", "tc", "13. szakasz előre/hátra eltolása (+ előre)", "13. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 12 * sizeof(float)), nullptr, 9080, "sections_x"},
    {"sec_x14", "tc", "14. szakasz előre/hátra eltolása (+ előre)", "14. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 13 * sizeof(float)), nullptr, 9081, "sections_x"},
    {"sec_x15", "tc", "15. szakasz előre/hátra eltolása (+ előre)", "15. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 14 * sizeof(float)), nullptr, 9082, "sections_x"},
    {"sec_x16", "tc", "16. szakasz előre/hátra eltolása (+ előre)", "16. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 15 * sizeof(float)), nullptr, 9083, "sections_x"},
    {"holder_type", "nozzle", "Fúvókatartó", "Fúvókatartó", "", "Tandem / quattro: a fúvókák (sorok) a Kimenetek oldalon megadott kimeneteken kapcsolnak; a szakaszolást a szakaszszelepek végzik (mátrix: a fúvóka akkor permetez, ha a szakasza ÉS a sora BE).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_holder_type, 3, static_cast<std::uint16_t>(offsetof(Settings, holder_type)), nullptr, 9084, "nozzles"},
    {"noz_iso_b", "nozzle", "B fúvóka ISO mérete", "Fúvóka (B) ISO", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_b, 11, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_b)), nullptr, 9085, "nozzles"},
    {"noz_iso_c", "nozzle", "C fúvóka ISO mérete", "Fúvóka (C) ISO", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_c, 11, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_c)), nullptr, 9086, "nozzles"},
    {"noz_iso_d", "nozzle", "D fúvóka ISO mérete", "Fúvóka (D) ISO", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_d, 11, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_d)), nullptr, 9087, "nozzles"},
    {"noz_mode", "nozzle", "Fúvókaváltás", "Fúvókaváltás", "", "Automata: a munkanyomás-tartomány szerint vált fúvóka(kombinációt). Kézi: a Funkciók → Fúvókák oldalon.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_mode)), nullptr, 9088, "nozzles"},
    {"p_work_min", "nozzle", "Munkanyomás minimum (fúvókaváltáshoz)", "Munkanyomás min.", "bar", "", ParamKind::Float, 0.5f, 20.0f, 0.1f, 1.5f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, p_work_min)), nullptr, 9089, "nozzles"},
    {"p_work_max", "nozzle", "Munkanyomás maximum (fúvókaváltáshoz)", "Munkanyomás max.", "bar", "", ParamKind::Float, 1.0f, 30.0f, 0.1f, 5.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, p_work_max)), nullptr, 9090, "nozzles"},
    {"droplet", "nozzle", "Váltási pont: 1 = nagy csepp (korai váltás) … 6 = nagy fedés (késői váltás)", "Csepp / fedés 1-6", "", "A két szomszédos fúvóka(kombináció) közös tartományát 6 részre osztja: 1 = a nagyobb fúvóka minél hamarabb belép (nagyobb csepp, kisebb nyomás), 6 = a kisebb fúvóka minél tovább kitart (nagyobb nyomás, jobb fedés).", ParamKind::Int, 1.0f, 6.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, droplet)), nullptr, 9091, "nozzles"},
    {"noz_max", "nozzle", "Egyszerre dolgozó fúvókák legfeljebb", "Max. együtt", "db", "", ParamKind::Int, 1.0f, 4.0f, 1.0f, 4.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, noz_max)), nullptr, 9092, "nozzles"},
    {"noz_overlap_ms", "nozzle", "Átfedés váltáskor (előbb az új BE, utána a régi KI)", "Váltási átfedés", "ms", "", ParamKind::Int, 0.0f, 3000.0f, 50.0f, 400.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, noz_overlap_ms)), nullptr, 9093, "nozzles"},
    {"comb1", "nozzle", "1. kombináció (A) használható", "1. A", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb1, 2, static_cast<std::uint16_t>(offsetof(Settings, comb1)), nullptr, 9094, "combos"},
    {"comb2", "nozzle", "2. kombináció (B) használható", "2. B", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb2, 2, static_cast<std::uint16_t>(offsetof(Settings, comb2)), nullptr, 9095, "combos"},
    {"comb3", "nozzle", "3. kombináció (C) használható", "3. C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb3, 2, static_cast<std::uint16_t>(offsetof(Settings, comb3)), nullptr, 9096, "combos"},
    {"comb4", "nozzle", "4. kombináció (D) használható", "4. D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb4, 2, static_cast<std::uint16_t>(offsetof(Settings, comb4)), nullptr, 9097, "combos"},
    {"comb5", "nozzle", "5. kombináció (A+B) használható", "5. A+B", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb5, 2, static_cast<std::uint16_t>(offsetof(Settings, comb5)), nullptr, 9098, "combos"},
    {"comb6", "nozzle", "6. kombináció (A+B+C) használható", "6. A+B+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb6, 2, static_cast<std::uint16_t>(offsetof(Settings, comb6)), nullptr, 9099, "combos"},
    {"comb7", "nozzle", "7. kombináció (A+B+C+D) használható", "7. A+B+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb7, 2, static_cast<std::uint16_t>(offsetof(Settings, comb7)), nullptr, 9100, "combos"},
    {"comb8", "nozzle", "8. kombináció (B+C+D) használható", "8. B+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb8, 2, static_cast<std::uint16_t>(offsetof(Settings, comb8)), nullptr, 9101, "combos"},
    {"comb9", "nozzle", "9. kombináció (B+C) használható", "9. B+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb9, 2, static_cast<std::uint16_t>(offsetof(Settings, comb9)), nullptr, 9102, "combos"},
    {"comb10", "nozzle", "10. kombináció (B+D) használható", "10. B+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb10, 2, static_cast<std::uint16_t>(offsetof(Settings, comb10)), nullptr, 9103, "combos"},
    {"comb11", "nozzle", "11. kombináció (C+D) használható", "11. C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb11, 2, static_cast<std::uint16_t>(offsetof(Settings, comb11)), nullptr, 9104, "combos"},
    {"comb12", "nozzle", "12. kombináció (A+C) használható", "12. A+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb12, 2, static_cast<std::uint16_t>(offsetof(Settings, comb12)), nullptr, 9105, "combos"},
    {"comb13", "nozzle", "13. kombináció (A+D) használható", "13. A+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb13, 2, static_cast<std::uint16_t>(offsetof(Settings, comb13)), nullptr, 9106, "combos"},
    {"comb14", "nozzle", "14. kombináció (A+B+D) használható", "14. A+B+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb14, 2, static_cast<std::uint16_t>(offsetof(Settings, comb14)), nullptr, 9107, "combos"},
    {"comb15", "nozzle", "15. kombináció (A+C+D) használható", "15. A+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb15, 2, static_cast<std::uint16_t>(offsetof(Settings, comb15)), nullptr, 9108, "combos"},
    {"out_enable", "outputs", "Kimenetek engedélyezése (valódi szelepek, szabályzó)", "Kimenetek engedély.", "", "Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_out_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, out_enable)), nullptr, 9109, "outputs"},
    {"main_out", "outputs", "Főelzáró kimenete", "Főelzáró kimenet", "", "Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják (1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 8.0f, 0, OPT_main_out, 17, static_cast<std::uint16_t>(offsetof(Settings, main_out)), nullptr, 9110, "outputs"},
    {"valve_wiring", "outputs", "Szakaszszelepek bekötése", "Szelep bekötés", "", "Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_wiring, 2, static_cast<std::uint16_t>(offsetof(Settings, valve_wiring)), nullptr, 9111, "outputs"},
    {"main_mode", "outputs", "Főelzáró működése", "Főelzáró működés", "", "Polaritásváltós: zárásnál fordított polaritást kap. Csak kivezérlés: nyitva táp, zárva nincs táp. Az első szakasz indulásakor nyit, az utolsó leállásakor zár.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_main_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, main_mode)), nullptr, 9112, "outputs"},
    {"main_invert", "outputs", "Főelzáró fordított működés (inverz)", "Főelzáró inverz", "", "Igen: a főelzáró kimenete fordítva működik (pl. nyitásra tápot elvevő szelephez).", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_main_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, main_invert)), nullptr, 9113, "outputs"},
    {"io_ext", "outputs", "Második kimeneti bővítő (+8 kimenet)", "Bővítő +8 kimenet", "", "Második PCA9685 a meglévővel azonos kiosztással (kimenetenként két csatorna, H-híddal): 9–16. kimenet.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_io_ext, 2, static_cast<std::uint16_t>(offsetof(Settings, io_ext)), nullptr, 9114, "outputs"},
    {"valve_invert", "outputs", "Szelepirány megfordítása (szakaszok)", "Szelepirány fordít", "", "Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, valve_invert)), nullptr, 9115, "outputs"},
    {"noz_out_a", "outputs", "A fúvókasor kimenete (tandem / quattro)", "A sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_a, 17, static_cast<std::uint16_t>(offsetof(Settings, noz_out_a)), nullptr, 9116, "outputs"},
    {"noz_out_b", "outputs", "B fúvókasor kimenete (tandem / quattro)", "B sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_b, 17, static_cast<std::uint16_t>(offsetof(Settings, noz_out_b)), nullptr, 9117, "outputs"},
    {"noz_out_c", "outputs", "C fúvókasor kimenete (tandem / quattro)", "C sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_c, 17, static_cast<std::uint16_t>(offsetof(Settings, noz_out_c)), nullptr, 9118, "outputs"},
    {"noz_out_d", "outputs", "D fúvókasor kimenete (tandem / quattro)", "D sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_d, 17, static_cast<std::uint16_t>(offsetof(Settings, noz_out_d)), nullptr, 9119, "outputs"},
    {"edge_l_mode", "outputs", "Bal szélszóró fúvóka", "Bal szélszóró", "", "Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor nyit, ha a kiválasztott szakasz is permetez.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_l_mode)), nullptr, 9120, "edge"},
    {"edge_l_sec", "outputs", "Bal szélszóró ezzel a szakasszal", "Bal: szakasz", "", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 1.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_l_sec)), nullptr, 9121, "edge"},
    {"edge_l_out", "outputs", "Bal szélszóró kimenete", "Bal: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_out, 17, static_cast<std::uint16_t>(offsetof(Settings, edge_l_out)), nullptr, 9122, "edge"},
    {"edge_r_mode", "outputs", "Jobb szélszóró fúvóka", "Jobb szélszóró", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_r_mode)), nullptr, 9123, "edge"},
    {"edge_r_sec", "outputs", "Jobb szélszóró ezzel a szakasszal", "Jobb: szakasz", "", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_r_sec)), nullptr, 9124, "edge"},
    {"edge_r_out", "outputs", "Jobb szélszóró kimenete", "Jobb: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_out, 17, static_cast<std::uint16_t>(offsetof(Settings, edge_r_out)), nullptr, 9125, "edge"},
    {"aog_enable", "tc", "AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999)", "AgOpenGPS", "", "A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot (PGN 239) kap, festést / munkakapcsolót (PGN 234) küld.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_enable)), nullptr, 9126, "aog"},
    {"aog_ip_mode", "tc", "IP-cím", "IP-cím", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_ip_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_ip_mode)), nullptr, 9127, "aog"},
    {"aog_ip", "tc", "Fix IP-cím (az AgIO hálózatán)", "", "", "", ParamKind::Str, 7.0f, 15.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, aog_ip)), "192.168.5.132", 0, nullptr},
    {"sec_src", "tc", "Automatikus szakaszvezérlés forrása", "Auto szakasz forrás", "", "Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sec_src, 2, static_cast<std::uint16_t>(offsetof(Settings, sec_src)), nullptr, 9129, "aog"},
    {"aog_paint", "tc", "Festés / munkakapcsoló küldése az AgOpenGPS-nek", "Festés küldése", "", "Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_aog_paint, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_paint)), nullptr, 9130, "aog"},
    {"sim_flow", "service", "Átfolyásmérő szimuláció (nincs valódi szenzor)", "Átfolyás szimuláció", "", "A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből egy egyszerű modellel állít elő impulzusokat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_sim_flow, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_flow)), nullptr, 9131, "sim"},
    {"sim_max_lpm", "service", "Szimulált max. átfolyás", "Szim. max. átfolyás", "l/min", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 60.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_max_lpm)), nullptr, 9132, "sim"},
    {"sim_wheel", "service", "Kerékimpulzus szimuláció a szimulált sebességből", "Kerék szimuláció", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sim_wheel, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_wheel)), nullptr, 9133, "sim"},
    {"wifi_pass", "service", "Wi-Fi jelszó (8–32 karakter)", "", "", "", ParamKind::Str, 8.0f, 32.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wifi_pass)), "12345678", 0, nullptr},
    {"ecu_instance", "service", "ECU példány (több gép egy buszon)", "", "", "", ParamKind::Int, 0.0f, 7.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ecu_instance)), nullptr, 0, nullptr},
};
#endif
} // namespace sprayer
