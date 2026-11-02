// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/params_def.py, generátor: tools/gen_params.py
#pragma once
#include <cstddef>
#include <cstdint>

namespace sprayer {
constexpr int MAX_SECTIONS = 12;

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
    std::int32_t out_enable;
    std::int32_t main_out;
    std::int32_t valve_wiring;
    std::int32_t valve_invert;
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
    P_reg_type = 23,
    P_reg_is_main = 24,
    P_pwm_min_pct = 25,
    P_pwm_max_pct = 26,
    P_ramp_up_pct_s = 27,
    P_ramp_down_pct_s = 28,
    P_tolerance_pct = 29,
    P_reg_gain = 30,
    P_pwm_freq_hz = 31,
    P_dir_invert = 32,
    P_motor_travel_s = 33,
    P_prop_start_pct = 34,
    P_speed_src = 35,
    P_isobus_speed_pref = 36,
    P_wheel_ppm = 37,
    P_sim_speed = 38,
    P_speed_timeout_ms = 39,
    P_flow_ppl = 40,
    P_calib_density = 41,
    P_no_flow_timeout_s = 42,
    P_press_src = 43,
    P_nozzle_iso = 44,
    P_nozzle_spacing = 45,
    P_press_ch = 46,
    P_press_v0 = 47,
    P_press_v1 = 48,
    P_press_range = 49,
    P_press_offset = 50,
    P_press_min = 51,
    P_press_max = 52,
    P_tank_size = 53,
    P_tank_warn = 54,
    P_tc_enable = 55,
    P_tc_sec = 56,
    P_tc_geo = 57,
    P_machine_type = 58,
    P_boom_x_m = 59,
    P_hitch_axle_m = 60,
    P_boom_y_m = 61,
    P_delay_on_ms = 62,
    P_delay_off_ms = 63,
    P_sec_x1 = 64,
    P_sec_x2 = 65,
    P_sec_x3 = 66,
    P_sec_x4 = 67,
    P_sec_x5 = 68,
    P_sec_x6 = 69,
    P_sec_x7 = 70,
    P_sec_x8 = 71,
    P_sec_x9 = 72,
    P_sec_x10 = 73,
    P_sec_x11 = 74,
    P_sec_x12 = 75,
    P_out_enable = 76,
    P_main_out = 77,
    P_valve_wiring = 78,
    P_valve_invert = 79,
    P_edge_l_mode = 80,
    P_edge_l_sec = 81,
    P_edge_l_out = 82,
    P_edge_r_mode = 83,
    P_edge_r_sec = 84,
    P_edge_r_out = 85,
    P_aog_enable = 86,
    P_aog_ip_mode = 87,
    P_aog_ip = 88,
    P_sec_src = 89,
    P_aog_paint = 90,
    P_sim_flow = 91,
    P_sim_max_lpm = 92,
    P_sim_wheel = 93,
    P_wifi_pass = 94,
    P_ecu_instance = 95,
    PARAM_COUNT = 96
};

constexpr std::size_t GROUP_COUNT = 12;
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
static const char *const OPT_out_enable[] = {"Nem", "Igen"};
static const char *const OPT_main_out[] = {"Nincs külön kimenet", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet"};
static const char *const OPT_valve_wiring[] = {"Kétvezetékes (irányváltós nyit/zár)", "Egyvezetékes (csak nyitáskor táp)"};
static const char *const OPT_valve_invert[] = {"Nem", "Igen"};
static const char *const OPT_edge_l_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_l_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet"};
static const char *const OPT_edge_r_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_r_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet"};
static const char *const OPT_aog_enable[] = {"Nem", "Igen"};
static const char *const OPT_aog_ip_mode[] = {"Fix IP", "DHCP"};
static const char *const OPT_sec_src[] = {"ISOBUS Task Controller", "AgOpenGPS"};
static const char *const OPT_aog_paint[] = {"Nem", "Igen"};
static const char *const OPT_sim_flow[] = {"Nem", "Igen"};
static const char *const OPT_sim_wheel[] = {"Nem", "Igen"};

const GroupDef GROUPS[GROUP_COUNT] = {
    {"rate", "Kijuttatás", "rate"},
    {"machine", "Gép és szakaszok", "boom"},
    {"regulator", "Szabályzó", "regulator"},
    {"speed", "Sebesség", "speed"},
    {"flow", "Átfolyásmérő", "flow"},
    {"pressure", "Nyomás és fúvóka", "pressure"},
    {"tank", "Tartály", "tank"},
    {"tc", "Task Controller és geometria", "tc"},
    {"outputs", "Kimenetek (panel)", "outputs"},
    {"aog", "AgOpenGPS (Ethernet / UDP)", "aog"},
    {"sim", "Szimuláció / teszt", "sim"},
    {"system", "Rendszer", "system"},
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
    {"section_count", "machine", "Szakaszok száma", "Szakaszok száma", "db", "", ParamKind::Int, 1.0f, 12.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, section_count)), nullptr, 9008, "machine"},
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
    {"reg_type", "regulator", "Szabályzó típusa", "Szabályzó típusa", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_type, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_type)), nullptr, 9023, "regulator"},
    {"reg_is_main", "regulator", "Szabályzó egyben főelzáró (csak motoros)", "Szabályzó=főelzáró", "", "Igen esetén leállításkor a motoros szabályzó végállásba fut (teljes visszakeringetés), indításkor visszaáll az utolsó helyzetébe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_is_main, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_is_main)), nullptr, 9024, "regulator"},
    {"pwm_min_pct", "regulator", "PWM minimum", "PWM minimum", "%", "", ParamKind::Float, 0.0f, 100.0f, 1.0f, 15.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_min_pct)), nullptr, 9025, "regulator"},
    {"pwm_max_pct", "regulator", "PWM maximum", "PWM maximum", "%", "", ParamKind::Float, 1.0f, 100.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_max_pct)), nullptr, 9026, "regulator"},
    {"ramp_up_pct_s", "regulator", "Felfutás", "Felfutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 50.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_up_pct_s)), nullptr, 9027, "regulator"},
    {"ramp_down_pct_s", "regulator", "Lefutás", "Lefutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 80.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_down_pct_s)), nullptr, 9028, "regulator"},
    {"tolerance_pct", "regulator", "Tolerancia", "Tolerancia", "%", "", ParamKind::Float, 0.5f, 30.0f, 0.5f, 3.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tolerance_pct)), nullptr, 9029, "regulator"},
    {"reg_gain", "regulator", "Szabályzási állandó (1 lassú – 10 gyors)", "Szab. állandó", "", "", ParamKind::Int, 1.0f, 10.0f, 1.0f, 5.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, reg_gain)), nullptr, 9030, "regulator"},
    {"pwm_freq_hz", "regulator", "PWM frekvencia", "PWM frekvencia", "Hz", "", ParamKind::Int, 20.0f, 5000.0f, 10.0f, 200.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_freq_hz)), nullptr, 9031, "regulator"},
    {"dir_invert", "regulator", "DIR irány megfordítása (motoros)", "DIR fordítva", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_dir_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, dir_invert)), nullptr, 9032, "regulator"},
    {"motor_travel_s", "regulator", "Motoros szelep teljes út ideje", "Szelep út ideje", "s", "A végálláshelyzet becsléséhez (főelzáró mód).", ParamKind::Float, 1.0f, 60.0f, 0.5f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, motor_travel_s)), nullptr, 9033, "regulator"},
    {"prop_start_pct", "regulator", "Kezdő PWM (arányos szelep)", "Kezdő PWM", "%", "Első indításkor ebből indul, utána a legutóbbi jó értékből.", ParamKind::Float, 0.0f, 100.0f, 1.0f, 35.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, prop_start_pct)), nullptr, 9034, "regulator"},
    {"speed_src", "speed", "Sebesség forrása", "Sebesség forrása", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_speed_src, 5, static_cast<std::uint16_t>(offsetof(Settings, speed_src)), nullptr, 9035, "speed"},
    {"isobus_speed_pref", "speed", "ISOBUS sebességüzenet", "ISOBUS üzenet", "", "Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_isobus_speed_pref, 5, static_cast<std::uint16_t>(offsetof(Settings, isobus_speed_pref)), nullptr, 9036, "speed"},
    {"wheel_ppm", "speed", "Kerékszenzor impulzus / 100 m", "Imp/100 m", "imp", "", ParamKind::Float, 1.0f, 100000.0f, 0.1f, 1000.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wheel_ppm)), nullptr, 9037, "speed"},
    {"sim_speed", "speed", "Szimulált sebesség", "Szimulált sebesség", "km/h", "", ParamKind::Float, 0.0f, 40.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_speed)), nullptr, 9038, "speed"},
    {"speed_timeout_ms", "speed", "Sebességjel időtúllépés", "Jel időtúllépés", "ms", "", ParamKind::Int, 200.0f, 10000.0f, 100.0f, 1500.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, speed_timeout_ms)), nullptr, 0, nullptr},
    {"flow_ppl", "flow", "Átfolyásmérő impulzus / liter", "Imp/liter", "imp/l", "", ParamKind::Float, 1.0f, 100000.0f, 0.01f, 600.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, flow_ppl)), nullptr, 9040, "flow_cal"},
    {"calib_density", "flow", "Sűrűség (kalibráláshoz, kg → l)", "Sűrűség", "kg/l", "Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00.", ParamKind::Float, 0.5f, 2.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, calib_density)), nullptr, 9041, "flow_cal"},
    {"no_flow_timeout_s", "flow", "'Nincs átfolyás' riasztás késleltetése", "Nincs átf. késl.", "s", "", ParamKind::Float, 1.0f, 60.0f, 0.5f, 5.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, no_flow_timeout_s)), nullptr, 0, nullptr},
    {"press_src", "pressure", "Nyomás forrása", "Nyomás forrása", "", "Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja (q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_src, 2, static_cast<std::uint16_t>(offsetof(Settings, press_src)), nullptr, 9043, "pressure"},
    {"nozzle_iso", "pressure", "Fúvóka ISO mérete (színe)", "Fúvóka ISO méret", "", "Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · 04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_nozzle_iso, 11, static_cast<std::uint16_t>(offsetof(Settings, nozzle_iso)), nullptr, 9044, "pressure"},
    {"nozzle_spacing", "pressure", "Fúvókatávolság", "Fúvókatávolság", "m", "A fúvókák száma = munkaszélesség / fúvókatávolság.", ParamKind::Float, 0.1f, 2.0f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, nozzle_spacing)), nullptr, 9045, "pressure"},
    {"press_ch", "pressure", "Szenzor bemenete", "Szenzor bemenet", "", "RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_ch, 4, static_cast<std::uint16_t>(offsetof(Settings, press_ch)), nullptr, 9046, "pressure"},
    {"press_v0", "pressure", "Szenzorfeszültség 0 baron", "Feszültség 0 bar", "V", "0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél (a Diagnosztika oldalon nyomás nélkül leolvasható).", ParamKind::Float, 0.0f, 5.5f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v0)), nullptr, 9047, "pressure"},
    {"press_v1", "pressure", "Szenzorfeszültség a méréshatáron", "Feszültség max.", "V", "", ParamKind::Float, 0.1f, 5.5f, 0.01f, 4.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v1)), nullptr, 9048, "pressure"},
    {"press_range", "pressure", "Szenzor méréshatára", "Méréshatár", "bar", "", ParamKind::Float, 1.0f, 100.0f, 0.5f, 10.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_range)), nullptr, 9049, "pressure"},
    {"press_offset", "pressure", "Nullpont-korrekció", "Nullpont korr.", "bar", "Nyomásmentes állapotban a 'Nullázás' gomb állítja be.", ParamKind::Float, -5.0f, 5.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_offset)), nullptr, 9050, "pressure"},
    {"press_min", "pressure", "Riasztás nyomás ez alatt (0 = ki)", "Min. nyomás", "bar", "", ParamKind::Float, 0.0f, 50.0f, 0.1f, 1.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_min)), nullptr, 9051, "pressure"},
    {"press_max", "pressure", "Riasztás nyomás e fölött (0 = ki)", "Max. nyomás", "bar", "", ParamKind::Float, 0.0f, 100.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_max)), nullptr, 9052, "pressure"},
    {"tank_size", "tank", "Tartályméret", "Tartályméret", "l", "", ParamKind::Float, 10.0f, 20000.0f, 1.0f, 1000.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_size)), nullptr, 9053, "tank"},
    {"tank_warn", "tank", "Jelzés maradéknál", "Jelzés maradéknál", "l", "", ParamKind::Float, 0.0f, 20000.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_warn)), nullptr, 9054, "tank"},
    {"tc_enable", "tc", "Task Controller kliens", "TC kliens", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_enable)), nullptr, 9055, "geometry"},
    {"tc_sec", "tc", "Automatikus szakaszvezérlés (TC-SEC)", "TC-SEC", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_sec, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_sec)), nullptr, 9056, "geometry"},
    {"tc_geo", "tc", "Kijuttatási térkép (TC-GEO)", "TC-GEO", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_geo, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_geo)), nullptr, 9057, "geometry"},
    {"machine_type", "tc", "Géptípus", "Géptípus", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 2.0f, 0, OPT_machine_type, 4, static_cast<std::uint16_t>(offsetof(Settings, machine_type)), nullptr, 9058, "geometry"},
    {"boom_x_m", "tc", "Referenciapont → keret (fúvókák) távolság", "Ref. → keret", "m", "Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. Vontatott: a tengelytől a keretig.", ParamKind::Float, 0.0f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_x_m)), nullptr, 9059, "geometry"},
    {"hitch_axle_m", "tc", "Vonópont → tengely (csak vontatott)", "Vonópont → tengely", "m", "", ParamKind::Float, 0.0f, 30.0f, 0.01f, 3.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, hitch_axle_m)), nullptr, 9060, "geometry"},
    {"boom_y_m", "tc", "Keret oldaleltolása (+ jobbra)", "Oldaleltolás", "m", "", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_y_m)), nullptr, 9061, "geometry"},
    {"delay_on_ms", "tc", "Tehetetlenség BE", "Tehetetlenség BE", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 600.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_on_ms)), nullptr, 9062, "geometry"},
    {"delay_off_ms", "tc", "Tehetetlenség KI", "Tehetetlenség KI", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 300.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_off_ms)), nullptr, 9063, "geometry"},
    {"sec_x1", "tc", "1. szakasz előre/hátra eltolása (+ előre)", "1. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 0 * sizeof(float)), nullptr, 9064, "sections_x"},
    {"sec_x2", "tc", "2. szakasz előre/hátra eltolása (+ előre)", "2. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 1 * sizeof(float)), nullptr, 9065, "sections_x"},
    {"sec_x3", "tc", "3. szakasz előre/hátra eltolása (+ előre)", "3. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 2 * sizeof(float)), nullptr, 9066, "sections_x"},
    {"sec_x4", "tc", "4. szakasz előre/hátra eltolása (+ előre)", "4. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 3 * sizeof(float)), nullptr, 9067, "sections_x"},
    {"sec_x5", "tc", "5. szakasz előre/hátra eltolása (+ előre)", "5. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 4 * sizeof(float)), nullptr, 9068, "sections_x"},
    {"sec_x6", "tc", "6. szakasz előre/hátra eltolása (+ előre)", "6. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 5 * sizeof(float)), nullptr, 9069, "sections_x"},
    {"sec_x7", "tc", "7. szakasz előre/hátra eltolása (+ előre)", "7. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 6 * sizeof(float)), nullptr, 9070, "sections_x"},
    {"sec_x8", "tc", "8. szakasz előre/hátra eltolása (+ előre)", "8. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 7 * sizeof(float)), nullptr, 9071, "sections_x"},
    {"sec_x9", "tc", "9. szakasz előre/hátra eltolása (+ előre)", "9. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 8 * sizeof(float)), nullptr, 9072, "sections_x"},
    {"sec_x10", "tc", "10. szakasz előre/hátra eltolása (+ előre)", "10. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 9 * sizeof(float)), nullptr, 9073, "sections_x"},
    {"sec_x11", "tc", "11. szakasz előre/hátra eltolása (+ előre)", "11. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 10 * sizeof(float)), nullptr, 9074, "sections_x"},
    {"sec_x12", "tc", "12. szakasz előre/hátra eltolása (+ előre)", "12. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 11 * sizeof(float)), nullptr, 9075, "sections_x"},
    {"out_enable", "outputs", "Kimenetek engedélyezése (valódi szelepek, szabályzó)", "Kimenetek engedély.", "", "Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_out_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, out_enable)), nullptr, 9076, "outputs"},
    {"main_out", "outputs", "Főelzáró kimenete", "Főelzáró kimenet", "", "Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják (1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 8.0f, 0, OPT_main_out, 9, static_cast<std::uint16_t>(offsetof(Settings, main_out)), nullptr, 9077, "outputs"},
    {"valve_wiring", "outputs", "Szelepek bekötése", "Szelep bekötés", "", "Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_wiring, 2, static_cast<std::uint16_t>(offsetof(Settings, valve_wiring)), nullptr, 9078, "outputs"},
    {"valve_invert", "outputs", "Szelepirány megfordítása", "Szelepirány fordít", "", "Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, valve_invert)), nullptr, 9079, "outputs"},
    {"edge_l_mode", "outputs", "Bal szélszóró fúvóka", "Bal szélszóró", "", "Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor nyit, ha a kiválasztott szakasz is permetez.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_l_mode)), nullptr, 9080, "outputs"},
    {"edge_l_sec", "outputs", "Bal szélszóró ezzel a szakasszal", "Bal: szakasz", "", "", ParamKind::Int, 1.0f, 12.0f, 1.0f, 1.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_l_sec)), nullptr, 9081, "outputs"},
    {"edge_l_out", "outputs", "Bal szélszóró kimenete", "Bal: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_out, 9, static_cast<std::uint16_t>(offsetof(Settings, edge_l_out)), nullptr, 9082, "outputs"},
    {"edge_r_mode", "outputs", "Jobb szélszóró fúvóka", "Jobb szélszóró", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_r_mode)), nullptr, 9083, "outputs"},
    {"edge_r_sec", "outputs", "Jobb szélszóró ezzel a szakasszal", "Jobb: szakasz", "", "", ParamKind::Int, 1.0f, 12.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_r_sec)), nullptr, 9084, "outputs"},
    {"edge_r_out", "outputs", "Jobb szélszóró kimenete", "Jobb: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_out, 9, static_cast<std::uint16_t>(offsetof(Settings, edge_r_out)), nullptr, 9085, "outputs"},
    {"aog_enable", "aog", "AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999)", "AgOpenGPS", "", "A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot (PGN 239) kap, festést / munkakapcsolót (PGN 234) küld.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_enable)), nullptr, 9086, "aog"},
    {"aog_ip_mode", "aog", "IP-cím", "IP-cím", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_ip_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_ip_mode)), nullptr, 9087, "aog"},
    {"aog_ip", "aog", "Fix IP-cím (az AgIO hálózatán)", "", "", "", ParamKind::Str, 7.0f, 15.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, aog_ip)), "192.168.5.132", 0, nullptr},
    {"sec_src", "aog", "Automatikus szakaszvezérlés forrása", "Auto szakasz forrás", "", "Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sec_src, 2, static_cast<std::uint16_t>(offsetof(Settings, sec_src)), nullptr, 9089, "aog"},
    {"aog_paint", "aog", "Festés / munkakapcsoló küldése az AgOpenGPS-nek", "Festés küldése", "", "Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_aog_paint, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_paint)), nullptr, 9090, "aog"},
    {"sim_flow", "sim", "Átfolyásmérő szimuláció (nincs valódi szenzor)", "Átfolyás szimuláció", "", "A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből egy egyszerű modellel állít elő impulzusokat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_sim_flow, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_flow)), nullptr, 9091, "diag"},
    {"sim_max_lpm", "sim", "Szimulált max. átfolyás", "Szim. max. átfolyás", "l/min", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 60.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_max_lpm)), nullptr, 9092, "diag"},
    {"sim_wheel", "sim", "Kerékimpulzus szimuláció a szimulált sebességből", "Kerék szimuláció", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sim_wheel, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_wheel)), nullptr, 9093, "diag"},
    {"wifi_pass", "system", "Wi-Fi jelszó (8–32 karakter)", "", "", "", ParamKind::Str, 8.0f, 32.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wifi_pass)), "12345678", 0, nullptr},
    {"ecu_instance", "system", "ECU példány (több gép egy buszon)", "", "", "", ParamKind::Int, 0.0f, 7.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ecu_instance)), nullptr, 0, nullptr},
};
#endif
} // namespace sprayer
