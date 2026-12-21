// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/params_def.py, generátor: tools/gen_params.py
#pragma once
#include <cstddef>
#include <cstdint>

namespace sprayer {
constexpr int MAX_SECTIONS = 16;
constexpr int MAX_OUTPUTS = 32;   // 4 × PCA9685
/// A fúvókaválasztó listában az első 11 elem ISO laposszóró, utána a TeeJet CP4916 lapkák.
constexpr int NOZZLE_ISO_COUNT = 11;
constexpr int CP4916_COUNT = 81;
/// TeeJet CP4916 lapkák átfolyása 3 baron (l/perc, víz), a gyári táblázat szerint
constexpr float CP4916_Q3[CP4916_COUNT] = {0.032f, 0.051f, 0.075f, 0.099f, 0.11f, 0.13f, 0.17f, 0.21f, 0.24f, 0.29f, 0.31f, 0.34f, 0.36f, 0.39f, 0.43f, 0.45f, 0.49f, 0.53f, 0.58f, 0.62f, 0.68f, 0.75f, 0.81f, 0.83f, 0.91f, 0.99f, 1.07f, 1.09f, 1.13f, 1.16f, 1.3f, 1.32f, 1.42f, 1.49f, 1.58f, 1.71f, 1.84f, 1.94f, 2.06f, 2.19f, 2.26f, 2.42f, 2.53f, 2.61f, 2.74f, 3.04f, 3.13f, 3.24f, 3.54f, 3.71f, 3.87f, 4.12f, 4.32f, 4.51f, 4.93f, 5.15f, 5.78f, 6.12f, 6.75f, 7.03f, 7.74f, 8.05f, 8.64f, 9.37f, 9.99f, 10.3f, 10.6f, 11.6f, 12.3f, 12.9f, 13.5f, 14.6f, 15.1f, 15.8f, 16.4f, 17.4f, 19.3f, 20.9f, 23.5f, 27.4f, 31.6f};

struct Settings {
    float rate1;
    float rate2;
    float rate3;
    std::int32_t rate_preset;
    float rate_step_pct;
    float spray_min_speed;
    float reg_min_speed;
    std::int32_t machine_type;
    std::int32_t holder_type;
    float width_m;
    std::int32_t section_count;
    std::int32_t sec_keys;
    std::int32_t section_ctrl;
    std::int32_t circulation;
    std::int32_t work_sw;
    std::int32_t work_sw_tc;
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
    float boom_x_m;
    float hitch_axle_m;
    float boom_y_m;
    std::int32_t delay_on_ms;
    std::int32_t delay_off_ms;
    float sec_x[MAX_SECTIONS];
    std::int32_t noz_iso_b;
    std::int32_t noz_iso_c;
    std::int32_t noz_iso_d;
    std::int32_t noz_auto_a;
    std::int32_t noz_auto_b;
    std::int32_t noz_auto_c;
    std::int32_t noz_auto_d;
    std::int32_t noz_mode;
    float p_work_min;
    float p_work_max;
    float cp_p_min;
    float cp_p_max;
    float liquid_density;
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
    std::int32_t light_out;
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
    std::int32_t grease_out;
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
    P_machine_type = 7,
    P_holder_type = 8,
    P_width_m = 9,
    P_section_count = 10,
    P_sec_keys = 11,
    P_section_ctrl = 12,
    P_circulation = 13,
    P_work_sw = 14,
    P_work_sw_tc = 15,
    P_section_mode = 16,
    P_sec_equal = 17,
    P_sec_w1 = 18,
    P_sec_w2 = 19,
    P_sec_w3 = 20,
    P_sec_w4 = 21,
    P_sec_w5 = 22,
    P_sec_w6 = 23,
    P_sec_w7 = 24,
    P_sec_w8 = 25,
    P_sec_w9 = 26,
    P_sec_w10 = 27,
    P_sec_w11 = 28,
    P_sec_w12 = 29,
    P_sec_w13 = 30,
    P_sec_w14 = 31,
    P_sec_w15 = 32,
    P_sec_w16 = 33,
    P_reg_type = 34,
    P_reg_is_main = 35,
    P_pwm_min_pct = 36,
    P_pwm_max_pct = 37,
    P_ramp_up_pct_s = 38,
    P_ramp_down_pct_s = 39,
    P_tolerance_pct = 40,
    P_reg_gain = 41,
    P_pwm_freq_hz = 42,
    P_dir_invert = 43,
    P_motor_travel_s = 44,
    P_prop_start_pct = 45,
    P_speed_src = 46,
    P_isobus_speed_pref = 47,
    P_wheel_ppm = 48,
    P_sim_speed = 49,
    P_speed_timeout_ms = 50,
    P_flow_ppl = 51,
    P_calib_density = 52,
    P_no_flow_timeout_s = 53,
    P_press_src = 54,
    P_nozzle_iso = 55,
    P_nozzle_spacing = 56,
    P_press_ch = 57,
    P_press_v0 = 58,
    P_press_v1 = 59,
    P_press_range = 60,
    P_press_offset = 61,
    P_press_min = 62,
    P_press_max = 63,
    P_tank_size = 64,
    P_tank_warn = 65,
    P_tc_enable = 66,
    P_tc_sec = 67,
    P_tc_geo = 68,
    P_boom_x_m = 69,
    P_hitch_axle_m = 70,
    P_boom_y_m = 71,
    P_delay_on_ms = 72,
    P_delay_off_ms = 73,
    P_sec_x1 = 74,
    P_sec_x2 = 75,
    P_sec_x3 = 76,
    P_sec_x4 = 77,
    P_sec_x5 = 78,
    P_sec_x6 = 79,
    P_sec_x7 = 80,
    P_sec_x8 = 81,
    P_sec_x9 = 82,
    P_sec_x10 = 83,
    P_sec_x11 = 84,
    P_sec_x12 = 85,
    P_sec_x13 = 86,
    P_sec_x14 = 87,
    P_sec_x15 = 88,
    P_sec_x16 = 89,
    P_noz_iso_b = 90,
    P_noz_iso_c = 91,
    P_noz_iso_d = 92,
    P_noz_auto_a = 93,
    P_noz_auto_b = 94,
    P_noz_auto_c = 95,
    P_noz_auto_d = 96,
    P_noz_mode = 97,
    P_p_work_min = 98,
    P_p_work_max = 99,
    P_cp_p_min = 100,
    P_cp_p_max = 101,
    P_liquid_density = 102,
    P_droplet = 103,
    P_noz_max = 104,
    P_noz_overlap_ms = 105,
    P_comb1 = 106,
    P_comb2 = 107,
    P_comb3 = 108,
    P_comb4 = 109,
    P_comb5 = 110,
    P_comb6 = 111,
    P_comb7 = 112,
    P_comb8 = 113,
    P_comb9 = 114,
    P_comb10 = 115,
    P_comb11 = 116,
    P_comb12 = 117,
    P_comb13 = 118,
    P_comb14 = 119,
    P_comb15 = 120,
    P_out_enable = 121,
    P_main_out = 122,
    P_valve_wiring = 123,
    P_main_mode = 124,
    P_main_invert = 125,
    P_io_ext = 126,
    P_valve_invert = 127,
    P_noz_out_a = 128,
    P_noz_out_b = 129,
    P_noz_out_c = 130,
    P_noz_out_d = 131,
    P_edge_l_mode = 132,
    P_edge_l_sec = 133,
    P_edge_l_out = 134,
    P_edge_r_mode = 135,
    P_edge_r_sec = 136,
    P_edge_r_out = 137,
    P_light_out = 138,
    P_aog_enable = 139,
    P_aog_ip_mode = 140,
    P_aog_ip = 141,
    P_sec_src = 142,
    P_aog_paint = 143,
    P_sim_flow = 144,
    P_sim_max_lpm = 145,
    P_sim_wheel = 146,
    P_wifi_pass = 147,
    P_ecu_instance = 148,
    P_grease_out = 149,
    PARAM_COUNT = 150
};

constexpr std::size_t GROUP_COUNT = 8;
constexpr std::uint16_t VT_INPUT_BASE = 9000;
extern const ParamDef PARAMS[PARAM_COUNT];
extern const GroupDef GROUPS[GROUP_COUNT];

#ifdef SPRAYER_PARAMS_IMPLEMENTATION
static const char *const OPT_rate_preset[] = {"1. érték", "2. érték", "3. érték"};
static const char *const OPT_machine_type[] = {"Önjáró, első keret", "Önjáró, hátsó keret", "Függesztett", "Vontatott"};
static const char *const OPT_holder_type[] = {"Egyes (normál)", "Tandem (2 fúvóka)", "Quattro (4 fúvóka)"};
static const char *const OPT_sec_keys[] = {"Automatikus (4-ig egyenként)", "Egyenként (1-4. szakasz)", "Léptető (balról / jobbról)"};
static const char *const OPT_section_ctrl[] = {"Szakaszszelepekkel", "A tartókkal (szakasz × sor)"};
static const char *const OPT_circulation[] = {"Van (a szakaszok is zárnak)", "Nincs"};
static const char *const OPT_work_sw[] = {"Nincs", "Van – NO (munkában zár)", "Van – NC (munkában bont)"};
static const char *const OPT_work_sw_tc[] = {"Nem", "Igen"};
static const char *const OPT_section_mode[] = {"Bypass-os", "Dinamikus"};
static const char *const OPT_sec_equal[] = {"Nem", "Igen"};
static const char *const OPT_reg_type[] = {"Motoros szelep (PWM+DIR)", "Arányos szelep / hidromotor (PWM)"};
static const char *const OPT_reg_is_main[] = {"Nem", "Igen"};
static const char *const OPT_dir_invert[] = {"Nem", "Igen"};
static const char *const OPT_speed_src[] = {"Kerékszenzor", "ISOBUS (GPS/radar/traktor)", "ISOBUS, kiesésnél kerék", "Szimulált", "AgOpenGPS (Ethernet)"};
static const char *const OPT_isobus_speed_pref[] = {"Automatikus", "Földsebesség (radar/GPS)", "Traktor kerék", "Gép által választott", "NMEA GPS (SOG)"};
static const char *const OPT_press_src[] = {"Elméleti (fúvókából számolva)", "Nyomásszenzor (analóg bemenet)"};
static const char *const OPT_nozzle_iso[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék", "CP4916-008", "CP4916-10", "CP4916-12", "CP4916-14", "CP4916-15", "CP4916-16", "CP4916-18", "CP4916-20", "CP4916-22", "CP4916-24", "CP4916-25", "CP4916-26", "CP4916-27", "CP4916-28", "CP4916-29", "CP4916-30", "CP4916-31", "CP4916-32", "CP4916-34", "CP4916-35", "CP4916-37", "CP4916-39", "CP4916-40", "CP4916-41", "CP4916-43", "CP4916-45", "CP4916-46", "CP4916-47", "CP4916-48", "CP4916-49", "CP4916-51", "CP4916-52", "CP4916-54", "CP4916-55", "CP4916-57", "CP4916-59", "CP4916-61", "CP4916-63", "CP4916-65", "CP4916-67", "CP4916-68", "CP4916-70", "CP4916-72", "CP4916-73", "CP4916-75", "CP4916-78", "CP4916-80", "CP4916-81", "CP4916-83", "CP4916-86", "CP4916-89", "CP4916-91", "CP4916-93", "CP4916-95", "CP4916-98", "CP4916-103", "CP4916-107", "CP4916-110", "CP4916-115", "CP4916-120", "CP4916-125", "CP4916-128", "CP4916-132", "CP4916-136", "CP4916-140", "CP4916-144", "CP4916-147", "CP4916-151", "CP4916-156", "CP4916-161", "CP4916-166", "CP4916-170", "CP4916-172", "CP4916-177", "CP4916-182", "CP4916-187", "CP4916-196", "CP4916-205", "CP4916-218", "CP4916-234", "CP4916-250"};
static const char *const OPT_press_ch[] = {"AIN0", "AIN1", "AIN2", "AIN3"};
static const char *const OPT_tc_enable[] = {"Nem", "Igen"};
static const char *const OPT_tc_sec[] = {"Nem", "Igen"};
static const char *const OPT_tc_geo[] = {"Nem", "Igen"};
static const char *const OPT_noz_iso_b[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék", "CP4916-008", "CP4916-10", "CP4916-12", "CP4916-14", "CP4916-15", "CP4916-16", "CP4916-18", "CP4916-20", "CP4916-22", "CP4916-24", "CP4916-25", "CP4916-26", "CP4916-27", "CP4916-28", "CP4916-29", "CP4916-30", "CP4916-31", "CP4916-32", "CP4916-34", "CP4916-35", "CP4916-37", "CP4916-39", "CP4916-40", "CP4916-41", "CP4916-43", "CP4916-45", "CP4916-46", "CP4916-47", "CP4916-48", "CP4916-49", "CP4916-51", "CP4916-52", "CP4916-54", "CP4916-55", "CP4916-57", "CP4916-59", "CP4916-61", "CP4916-63", "CP4916-65", "CP4916-67", "CP4916-68", "CP4916-70", "CP4916-72", "CP4916-73", "CP4916-75", "CP4916-78", "CP4916-80", "CP4916-81", "CP4916-83", "CP4916-86", "CP4916-89", "CP4916-91", "CP4916-93", "CP4916-95", "CP4916-98", "CP4916-103", "CP4916-107", "CP4916-110", "CP4916-115", "CP4916-120", "CP4916-125", "CP4916-128", "CP4916-132", "CP4916-136", "CP4916-140", "CP4916-144", "CP4916-147", "CP4916-151", "CP4916-156", "CP4916-161", "CP4916-166", "CP4916-170", "CP4916-172", "CP4916-177", "CP4916-182", "CP4916-187", "CP4916-196", "CP4916-205", "CP4916-218", "CP4916-234", "CP4916-250"};
static const char *const OPT_noz_iso_c[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék", "CP4916-008", "CP4916-10", "CP4916-12", "CP4916-14", "CP4916-15", "CP4916-16", "CP4916-18", "CP4916-20", "CP4916-22", "CP4916-24", "CP4916-25", "CP4916-26", "CP4916-27", "CP4916-28", "CP4916-29", "CP4916-30", "CP4916-31", "CP4916-32", "CP4916-34", "CP4916-35", "CP4916-37", "CP4916-39", "CP4916-40", "CP4916-41", "CP4916-43", "CP4916-45", "CP4916-46", "CP4916-47", "CP4916-48", "CP4916-49", "CP4916-51", "CP4916-52", "CP4916-54", "CP4916-55", "CP4916-57", "CP4916-59", "CP4916-61", "CP4916-63", "CP4916-65", "CP4916-67", "CP4916-68", "CP4916-70", "CP4916-72", "CP4916-73", "CP4916-75", "CP4916-78", "CP4916-80", "CP4916-81", "CP4916-83", "CP4916-86", "CP4916-89", "CP4916-91", "CP4916-93", "CP4916-95", "CP4916-98", "CP4916-103", "CP4916-107", "CP4916-110", "CP4916-115", "CP4916-120", "CP4916-125", "CP4916-128", "CP4916-132", "CP4916-136", "CP4916-140", "CP4916-144", "CP4916-147", "CP4916-151", "CP4916-156", "CP4916-161", "CP4916-166", "CP4916-170", "CP4916-172", "CP4916-177", "CP4916-182", "CP4916-187", "CP4916-196", "CP4916-205", "CP4916-218", "CP4916-234", "CP4916-250"};
static const char *const OPT_noz_iso_d[] = {"01 narancs", "015 zöld", "02 sárga", "025 lila", "03 kék", "035 barna-piros", "04 piros", "05 barna", "06 szürke", "08 fehér", "10 világoskék", "CP4916-008", "CP4916-10", "CP4916-12", "CP4916-14", "CP4916-15", "CP4916-16", "CP4916-18", "CP4916-20", "CP4916-22", "CP4916-24", "CP4916-25", "CP4916-26", "CP4916-27", "CP4916-28", "CP4916-29", "CP4916-30", "CP4916-31", "CP4916-32", "CP4916-34", "CP4916-35", "CP4916-37", "CP4916-39", "CP4916-40", "CP4916-41", "CP4916-43", "CP4916-45", "CP4916-46", "CP4916-47", "CP4916-48", "CP4916-49", "CP4916-51", "CP4916-52", "CP4916-54", "CP4916-55", "CP4916-57", "CP4916-59", "CP4916-61", "CP4916-63", "CP4916-65", "CP4916-67", "CP4916-68", "CP4916-70", "CP4916-72", "CP4916-73", "CP4916-75", "CP4916-78", "CP4916-80", "CP4916-81", "CP4916-83", "CP4916-86", "CP4916-89", "CP4916-91", "CP4916-93", "CP4916-95", "CP4916-98", "CP4916-103", "CP4916-107", "CP4916-110", "CP4916-115", "CP4916-120", "CP4916-125", "CP4916-128", "CP4916-132", "CP4916-136", "CP4916-140", "CP4916-144", "CP4916-147", "CP4916-151", "CP4916-156", "CP4916-161", "CP4916-166", "CP4916-170", "CP4916-172", "CP4916-177", "CP4916-182", "CP4916-187", "CP4916-196", "CP4916-205", "CP4916-218", "CP4916-234", "CP4916-250"};
static const char *const OPT_noz_auto_a[] = {"Nem", "Igen"};
static const char *const OPT_noz_auto_b[] = {"Nem", "Igen"};
static const char *const OPT_noz_auto_c[] = {"Nem", "Igen"};
static const char *const OPT_noz_auto_d[] = {"Nem", "Igen"};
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
static const char *const OPT_main_out[] = {"Nincs külön kimenet", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_valve_wiring[] = {"Kétvezetékes (irányváltós nyit/zár)", "Egyvezetékes (csak nyitáskor táp)", "Háromvezetékes (állandó táp + vezérlőjel)"};
static const char *const OPT_main_mode[] = {"Polaritásváltós (nyit / zár)", "Csak kivezérlés (táp = nyitva)"};
static const char *const OPT_main_invert[] = {"Nem", "Igen"};
static const char *const OPT_io_ext[] = {"Nincs (8 kimenet)", "1 db: 0x41 (16 kimenet)", "2 db: 0x41-0x42 (24 kimenet)", "3 db: 0x41-0x43 (32 kimenet)"};
static const char *const OPT_valve_invert[] = {"Nem", "Igen"};
static const char *const OPT_noz_out_a[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_noz_out_b[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_noz_out_c[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_noz_out_d[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_edge_l_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_l_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_edge_r_mode[] = {"Nincs", "Önálló (gombbal)", "Szakasszal együtt"};
static const char *const OPT_edge_r_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_light_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};
static const char *const OPT_aog_enable[] = {"Nem", "Igen"};
static const char *const OPT_aog_ip_mode[] = {"Fix IP", "DHCP"};
static const char *const OPT_sec_src[] = {"ISOBUS Task Controller", "AgOpenGPS"};
static const char *const OPT_aog_paint[] = {"Nem", "Igen"};
static const char *const OPT_sim_flow[] = {"Nem", "Igen"};
static const char *const OPT_sim_wheel[] = {"Nem", "Igen"};
static const char *const OPT_grease_out[] = {"Nincs", "1. kimenet", "2. kimenet", "3. kimenet", "4. kimenet", "5. kimenet", "6. kimenet", "7. kimenet", "8. kimenet", "9. kimenet", "10. kimenet", "11. kimenet", "12. kimenet", "13. kimenet", "14. kimenet", "15. kimenet", "16. kimenet", "17. kimenet", "18. kimenet", "19. kimenet", "20. kimenet", "21. kimenet", "22. kimenet", "23. kimenet", "24. kimenet", "25. kimenet", "26. kimenet", "27. kimenet", "28. kimenet", "29. kimenet", "30. kimenet", "31. kimenet", "32. kimenet"};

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
    {"machine_type", "tc", "Géptípus", "Géptípus", "", "A gép profilja: a főlap rajza és a TC geometria is ehhez igazodik.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 2.0f, 0, OPT_machine_type, 4, static_cast<std::uint16_t>(offsetof(Settings, machine_type)), nullptr, 9007, "machine"},
    {"holder_type", "machine", "Fúvókatartó", "Fúvókatartó", "", "Tandem / quattro: a fúvókák (sorok) a Kimenetek oldalon megadott kimeneteken kapcsolnak; a szakaszolást a szakaszszelepek végzik (mátrix: a fúvóka akkor permetez, ha a szakasza ÉS a sora BE). A fúvókák mérete: Fúvóka és nyomás.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_holder_type, 3, static_cast<std::uint16_t>(offsetof(Settings, holder_type)), nullptr, 9008, "machine"},
    {"width_m", "machine", "Munkaszélesség", "Munkaszélesség", "m", "", ParamKind::Float, 0.5f, 60.0f, 0.01f, 4.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, width_m)), nullptr, 9009, "machine"},
    {"section_count", "machine", "Szakaszok száma", "Szakaszok száma", "db", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, section_count)), nullptr, 9010, "machine"},
    {"sec_keys", "machine", "Szakaszgombok a főlapon", "Szakaszgombok", "", "Automatikus: 4 szakaszig 1-2-3-4 gomb, fölötte léptető (balról zár / nyit, jobbról nyit / zár).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sec_keys, 3, static_cast<std::uint16_t>(offsetof(Settings, sec_keys)), nullptr, 9011, "machine"},
    {"section_ctrl", "machine", "Szakaszolás módja (tandem / quattro tartónál)", "Szakaszolás módja", "", "Szakaszszelepekkel: szakaszonként szelep + soronként közös fúvókasor-kimenet (mátrix). A tartókkal: nincs szakaszszelep, minden kimenet egy szakasz egy fúvókasorát kapcsolja (1A, 1B, 2A, 2B …); a kimenetek a főelzáró / szélszóró / lámpa után sorban osztódnak ki (Diagnosztika: kimenetnevek).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_section_ctrl, 2, static_cast<std::uint16_t>(offsetof(Settings, section_ctrl)), nullptr, 9012, "machine"},
    {"circulation", "machine", "Cirkulációs kör", "Cirkulációs kör", "", "Van: a főelzáró zárásakor a szakaszok (és a fúvókasorok, szélszórók) is zárnak, mert a keringő víz különben kijutna. Nincs: a szakaszok csak a saját kiválasztásuk szerint mozognak – a főelzáró és a főkapcsoló nem zárja őket (oda úgysem jut víz; kevesebb szelepmozgás).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_circulation, 2, static_cast<std::uint16_t>(offsetof(Settings, circulation)), nullptr, 9013, "machine"},
    {"work_sw", "machine", "Munkakapcsoló (WORK1 bemenet)", "Munkakapcsoló", "", "Mint a vetőgépen: ha van, a kijuttatás (főelzáró nyitás) és a számlálók feltétele. RCv1.7: WORK1 (GPIO40, optós).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_work_sw, 3, static_cast<std::uint16_t>(offsetof(Settings, work_sw)), nullptr, 9014, "machine"},
    {"work_sw_tc", "machine", "Munkakapcsoló az automata szakaszolásnál (TC / AgOpenGPS) is feltétel", "Munkakapcs. → TC", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_work_sw_tc, 2, static_cast<std::uint16_t>(offsetof(Settings, work_sw_tc)), nullptr, 9015, "machine"},
    {"section_mode", "machine", "Szakaszolás típusa", "Szakaszolás", "", "Bypass: a lekapcsolt szakasz a folyadékot visszavezeti, a szabályzás mindig a teljes munkaszélességre megy. Dinamikus: a szabályzás csak a bekapcsolt szakaszok szélességére megy.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_section_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, section_mode)), nullptr, 9016, "machine"},
    {"sec_equal", "machine", "Szakaszszélesség automatikus (egyenlő osztás)", "Egyenlő osztás", "", "Igen esetén a szakaszszélesség = munkaszélesség / szakaszok száma. Egyedi szélesség beírásakor automatikusan Nem-re vált.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_sec_equal, 2, static_cast<std::uint16_t>(offsetof(Settings, sec_equal)), nullptr, 9017, "machine"},
    {"sec_w1", "machine", "1. szakasz szélessége", "1. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 0 * sizeof(float)), nullptr, 9018, "sections_w"},
    {"sec_w2", "machine", "2. szakasz szélessége", "2. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 1 * sizeof(float)), nullptr, 9019, "sections_w"},
    {"sec_w3", "machine", "3. szakasz szélessége", "3. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.33f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 2 * sizeof(float)), nullptr, 9020, "sections_w"},
    {"sec_w4", "machine", "4. szakasz szélessége", "4. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 3 * sizeof(float)), nullptr, 9021, "sections_w"},
    {"sec_w5", "machine", "5. szakasz szélessége", "5. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 4 * sizeof(float)), nullptr, 9022, "sections_w"},
    {"sec_w6", "machine", "6. szakasz szélessége", "6. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 5 * sizeof(float)), nullptr, 9023, "sections_w"},
    {"sec_w7", "machine", "7. szakasz szélessége", "7. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 6 * sizeof(float)), nullptr, 9024, "sections_w"},
    {"sec_w8", "machine", "8. szakasz szélessége", "8. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 7 * sizeof(float)), nullptr, 9025, "sections_w"},
    {"sec_w9", "machine", "9. szakasz szélessége", "9. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 8 * sizeof(float)), nullptr, 9026, "sections_w"},
    {"sec_w10", "machine", "10. szakasz szélessége", "10. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 9 * sizeof(float)), nullptr, 9027, "sections_w"},
    {"sec_w11", "machine", "11. szakasz szélessége", "11. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 10 * sizeof(float)), nullptr, 9028, "sections_w"},
    {"sec_w12", "machine", "12. szakasz szélessége", "12. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 11 * sizeof(float)), nullptr, 9029, "sections_w"},
    {"sec_w13", "machine", "13. szakasz szélessége", "13. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 12 * sizeof(float)), nullptr, 9030, "sections_w"},
    {"sec_w14", "machine", "14. szakasz szélessége", "14. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 13 * sizeof(float)), nullptr, 9031, "sections_w"},
    {"sec_w15", "machine", "15. szakasz szélessége", "15. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 14 * sizeof(float)), nullptr, 9032, "sections_w"},
    {"sec_w16", "machine", "16. szakasz szélessége", "16. szakasz", "m", "", ParamKind::Float, 0.05f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_w) + 15 * sizeof(float)), nullptr, 9033, "sections_w"},
    {"reg_type", "regulator", "Szabályzó típusa", "Szabályzó típusa", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_type, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_type)), nullptr, 9034, "regulator"},
    {"reg_is_main", "regulator", "Szabályzó egyben főelzáró (csak motoros)", "Szabályzó=főelzáró", "", "Igen esetén leállításkor a motoros szabályzó végállásba fut (teljes visszakeringetés), indításkor visszaáll az utolsó helyzetébe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_reg_is_main, 2, static_cast<std::uint16_t>(offsetof(Settings, reg_is_main)), nullptr, 9035, "regulator"},
    {"pwm_min_pct", "regulator", "PWM minimum", "PWM minimum", "%", "", ParamKind::Float, 0.0f, 100.0f, 1.0f, 15.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_min_pct)), nullptr, 9036, "regulator"},
    {"pwm_max_pct", "regulator", "PWM maximum", "PWM maximum", "%", "", ParamKind::Float, 1.0f, 100.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_max_pct)), nullptr, 9037, "regulator"},
    {"ramp_up_pct_s", "regulator", "Felfutás", "Felfutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 50.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_up_pct_s)), nullptr, 9038, "regulator"},
    {"ramp_down_pct_s", "regulator", "Lefutás", "Lefutás", "%/s", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 80.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ramp_down_pct_s)), nullptr, 9039, "regulator"},
    {"tolerance_pct", "regulator", "Tolerancia", "Tolerancia", "%", "", ParamKind::Float, 0.5f, 30.0f, 0.5f, 3.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tolerance_pct)), nullptr, 9040, "regulator"},
    {"reg_gain", "regulator", "Szabályzási állandó (1 lassú – 10 gyors)", "Szab. állandó", "", "", ParamKind::Int, 1.0f, 10.0f, 1.0f, 5.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, reg_gain)), nullptr, 9041, "regulator"},
    {"pwm_freq_hz", "regulator", "PWM frekvencia", "PWM frekvencia", "Hz", "", ParamKind::Int, 20.0f, 5000.0f, 10.0f, 200.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, pwm_freq_hz)), nullptr, 9042, "regulator"},
    {"dir_invert", "regulator", "DIR irány megfordítása (motoros)", "DIR fordítva", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_dir_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, dir_invert)), nullptr, 9043, "regulator"},
    {"motor_travel_s", "regulator", "Motoros szelep teljes út ideje", "Szelep út ideje", "s", "A végálláshelyzet becsléséhez (főelzáró mód).", ParamKind::Float, 1.0f, 60.0f, 0.5f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, motor_travel_s)), nullptr, 9044, "regulator"},
    {"prop_start_pct", "regulator", "Kezdő PWM (arányos szelep)", "Kezdő PWM", "%", "Első indításkor ebből indul, utána a legutóbbi jó értékből.", ParamKind::Float, 0.0f, 100.0f, 1.0f, 35.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, prop_start_pct)), nullptr, 9045, "regulator"},
    {"speed_src", "calib", "Sebesség forrása", "Sebesség forrása", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_speed_src, 5, static_cast<std::uint16_t>(offsetof(Settings, speed_src)), nullptr, 9046, "speed"},
    {"isobus_speed_pref", "calib", "ISOBUS sebességüzenet", "ISOBUS üzenet", "", "Automatikus sorrend: gép által választott > föld (radar/GPS) > NMEA GPS > traktor kerék.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_isobus_speed_pref, 5, static_cast<std::uint16_t>(offsetof(Settings, isobus_speed_pref)), nullptr, 9047, "speed"},
    {"wheel_ppm", "calib", "Kerékszenzor impulzus / 100 m", "Imp/100 m", "imp", "", ParamKind::Float, 1.0f, 100000.0f, 0.1f, 1000.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wheel_ppm)), nullptr, 9048, "speed"},
    {"sim_speed", "calib", "Szimulált sebesség", "Szimulált sebesség", "km/h", "", ParamKind::Float, 0.0f, 40.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_speed)), nullptr, 9049, "speed"},
    {"speed_timeout_ms", "calib", "Sebességjel időtúllépés", "Jel időtúllépés", "ms", "", ParamKind::Int, 200.0f, 10000.0f, 100.0f, 1500.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, speed_timeout_ms)), nullptr, 0, nullptr},
    {"flow_ppl", "calib", "Átfolyásmérő impulzus / liter", "Imp/liter", "imp/l", "", ParamKind::Float, 1.0f, 100000.0f, 0.01f, 600.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, flow_ppl)), nullptr, 9051, "flow_cal"},
    {"calib_density", "calib", "Sűrűség (kalibráláshoz, kg → l)", "Sűrűség", "kg/l", "Csak a mérlegeléses kalibrálásnál számít: liter = kg / sűrűség. Víznél 1,00.", ParamKind::Float, 0.5f, 2.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, calib_density)), nullptr, 9052, "flow_cal"},
    {"no_flow_timeout_s", "calib", "'Nincs átfolyás' riasztás késleltetése", "Nincs átf. késl.", "s", "", ParamKind::Float, 1.0f, 60.0f, 0.5f, 5.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, no_flow_timeout_s)), nullptr, 0, nullptr},
    {"press_src", "nozzle", "Nyomás forrása", "Nyomás forrása", "", "Szenzor nélkül a nyomást a kijuttatott mennyiségből és a fúvóka ISO méretéből számolja (q = q3bar × √(p / 3 bar)). Szenzorral a mért érték látszik, az elméleti mellette ellenőrzésnek.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_src, 2, static_cast<std::uint16_t>(offsetof(Settings, press_src)), nullptr, 9054, "pressure"},
    {"nozzle_iso", "nozzle", "Fúvóka – egyes tartó / tandem, quattro: A fúvóka (ISO vagy CP4916 lapka)", "Fúvóka (A)", "", "Névleges átfolyás 3 baron: 01 = 0,4 · 015 = 0,6 · 02 = 0,8 · 025 = 1,0 · 03 = 1,2 · 035 = 1,4 · 04 = 1,6 · 05 = 2,0 · 06 = 2,4 · 08 = 3,2 · 10 = 4,0 l/perc.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_nozzle_iso, 92, static_cast<std::uint16_t>(offsetof(Settings, nozzle_iso)), nullptr, 9055, "nozzles"},
    {"nozzle_spacing", "nozzle", "Fúvókatávolság", "Fúvókatávolság", "m", "A fúvókák száma = munkaszélesség / fúvókatávolság.", ParamKind::Float, 0.1f, 2.0f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, nozzle_spacing)), nullptr, 9056, "nozzles"},
    {"press_ch", "nozzle", "Szenzor bemenete", "Szenzor bemenet", "", "RCv1.7: az ADS1115 analóg bemenete (0–5 V vagy 4–20 mA sorkapocs).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_press_ch, 4, static_cast<std::uint16_t>(offsetof(Settings, press_ch)), nullptr, 9057, "pressure"},
    {"press_v0", "nozzle", "Szenzorfeszültség 0 baron", "Feszültség 0 bar", "V", "0,5–4,5 V-os szenzornál 0,50. 4–20 mA-es szenzornál a sönt feszültsége 4 mA-nél (a Diagnosztika oldalon nyomás nélkül leolvasható).", ParamKind::Float, 0.0f, 5.5f, 0.01f, 0.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v0)), nullptr, 9058, "pressure"},
    {"press_v1", "nozzle", "Szenzorfeszültség a méréshatáron", "Feszültség max.", "V", "", ParamKind::Float, 0.1f, 5.5f, 0.01f, 4.5f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_v1)), nullptr, 9059, "pressure"},
    {"press_range", "nozzle", "Szenzor méréshatára", "Méréshatár", "bar", "", ParamKind::Float, 1.0f, 100.0f, 0.5f, 10.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_range)), nullptr, 9060, "pressure"},
    {"press_offset", "nozzle", "Nullpont-korrekció", "Nullpont korr.", "bar", "Nyomásmentes állapotban a 'Nullázás' gomb állítja be.", ParamKind::Float, -5.0f, 5.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_offset)), nullptr, 9061, "pressure"},
    {"press_min", "nozzle", "Riasztás nyomás ez alatt (0 = ki)", "Min. nyomás", "bar", "", ParamKind::Float, 0.0f, 50.0f, 0.1f, 1.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_min)), nullptr, 9062, "pressure"},
    {"press_max", "nozzle", "Riasztás nyomás e fölött (0 = ki)", "Max. nyomás", "bar", "", ParamKind::Float, 0.0f, 100.0f, 0.1f, 8.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, press_max)), nullptr, 9063, "pressure"},
    {"tank_size", "machine", "Tartályméret", "Tartályméret", "l", "", ParamKind::Float, 10.0f, 20000.0f, 1.0f, 1000.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_size)), nullptr, 9064, "machine"},
    {"tank_warn", "machine", "Jelzés maradéknál", "Jelzés maradéknál", "l", "", ParamKind::Float, 0.0f, 20000.0f, 1.0f, 100.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, tank_warn)), nullptr, 9065, "machine"},
    {"tc_enable", "tc", "Task Controller kliens", "TC kliens", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_enable)), nullptr, 9066, "geometry"},
    {"tc_sec", "tc", "Automatikus szakaszvezérlés (TC-SEC)", "TC-SEC", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_sec, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_sec)), nullptr, 9067, "geometry"},
    {"tc_geo", "tc", "Kijuttatási térkép (TC-GEO)", "TC-GEO", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_tc_geo, 2, static_cast<std::uint16_t>(offsetof(Settings, tc_geo)), nullptr, 9068, "geometry"},
    {"boom_x_m", "tc", "Referenciapont → keret (fúvókák) távolság", "Ref. → keret", "m", "Önjáró: a terminálban beállított referenciaponttól. Függesztett: a hárompont-felfüggesztéstől. Vontatott: a tengelytől a keretig.", ParamKind::Float, 0.0f, 30.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_x_m)), nullptr, 9069, "geometry"},
    {"hitch_axle_m", "tc", "Vonópont → tengely (csak vontatott)", "Vonópont → tengely", "m", "", ParamKind::Float, 0.0f, 30.0f, 0.01f, 3.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, hitch_axle_m)), nullptr, 9070, "geometry"},
    {"boom_y_m", "tc", "Keret oldaleltolása (+ jobbra)", "Oldaleltolás", "m", "", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, boom_y_m)), nullptr, 9071, "geometry"},
    {"delay_on_ms", "tc", "Tehetetlenség BE", "Tehetetlenség BE", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 600.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_on_ms)), nullptr, 9072, "geometry"},
    {"delay_off_ms", "tc", "Tehetetlenség KI", "Tehetetlenség KI", "ms", "", ParamKind::Int, 0.0f, 5000.0f, 10.0f, 300.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, delay_off_ms)), nullptr, 9073, "geometry"},
    {"sec_x1", "tc", "1. szakasz előre/hátra eltolása (+ előre)", "1. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 0 * sizeof(float)), nullptr, 9074, "sections_x"},
    {"sec_x2", "tc", "2. szakasz előre/hátra eltolása (+ előre)", "2. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 1 * sizeof(float)), nullptr, 9075, "sections_x"},
    {"sec_x3", "tc", "3. szakasz előre/hátra eltolása (+ előre)", "3. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 2 * sizeof(float)), nullptr, 9076, "sections_x"},
    {"sec_x4", "tc", "4. szakasz előre/hátra eltolása (+ előre)", "4. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 3 * sizeof(float)), nullptr, 9077, "sections_x"},
    {"sec_x5", "tc", "5. szakasz előre/hátra eltolása (+ előre)", "5. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 4 * sizeof(float)), nullptr, 9078, "sections_x"},
    {"sec_x6", "tc", "6. szakasz előre/hátra eltolása (+ előre)", "6. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 5 * sizeof(float)), nullptr, 9079, "sections_x"},
    {"sec_x7", "tc", "7. szakasz előre/hátra eltolása (+ előre)", "7. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 6 * sizeof(float)), nullptr, 9080, "sections_x"},
    {"sec_x8", "tc", "8. szakasz előre/hátra eltolása (+ előre)", "8. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 7 * sizeof(float)), nullptr, 9081, "sections_x"},
    {"sec_x9", "tc", "9. szakasz előre/hátra eltolása (+ előre)", "9. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 8 * sizeof(float)), nullptr, 9082, "sections_x"},
    {"sec_x10", "tc", "10. szakasz előre/hátra eltolása (+ előre)", "10. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 9 * sizeof(float)), nullptr, 9083, "sections_x"},
    {"sec_x11", "tc", "11. szakasz előre/hátra eltolása (+ előre)", "11. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 10 * sizeof(float)), nullptr, 9084, "sections_x"},
    {"sec_x12", "tc", "12. szakasz előre/hátra eltolása (+ előre)", "12. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 11 * sizeof(float)), nullptr, 9085, "sections_x"},
    {"sec_x13", "tc", "13. szakasz előre/hátra eltolása (+ előre)", "13. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 12 * sizeof(float)), nullptr, 9086, "sections_x"},
    {"sec_x14", "tc", "14. szakasz előre/hátra eltolása (+ előre)", "14. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 13 * sizeof(float)), nullptr, 9087, "sections_x"},
    {"sec_x15", "tc", "15. szakasz előre/hátra eltolása (+ előre)", "15. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 14 * sizeof(float)), nullptr, 9088, "sections_x"},
    {"sec_x16", "tc", "16. szakasz előre/hátra eltolása (+ előre)", "16. szakasz", "m", "Ha a szakasz fúvókái nem a keret vonalában vannak (pl. a középső rész előrébb vagy hátrébb), a keret vonalához képest. A TC a szakaszonkénti eltolással kapcsol.", ParamKind::Float, -10.0f, 10.0f, 0.01f, 0.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sec_x) + 15 * sizeof(float)), nullptr, 9089, "sections_x"},
    {"noz_iso_b", "nozzle", "B fúvóka (ISO vagy CP4916 lapka)", "Fúvóka (B)", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_b, 92, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_b)), nullptr, 9090, "nozzles"},
    {"noz_iso_c", "nozzle", "C fúvóka (ISO vagy CP4916 lapka)", "Fúvóka (C)", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_c, 92, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_c)), nullptr, 9091, "nozzles"},
    {"noz_iso_d", "nozzle", "D fúvóka (ISO vagy CP4916 lapka)", "Fúvóka (D)", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 4.0f, 0, OPT_noz_iso_d, 92, static_cast<std::uint16_t>(offsetof(Settings, noz_iso_d)), nullptr, 9092, "nozzles"},
    {"noz_auto_a", "nozzle", "A fúvóka részt vesz az automata váltásban", "A az automatában", "", "Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_noz_auto_a, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_auto_a)), nullptr, 9093, "nozzles"},
    {"noz_auto_b", "nozzle", "B fúvóka részt vesz az automata váltásban", "B az automatában", "", "Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_noz_auto_b, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_auto_b)), nullptr, 9094, "nozzles"},
    {"noz_auto_c", "nozzle", "C fúvóka részt vesz az automata váltásban", "C az automatában", "", "Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_noz_auto_c, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_auto_c)), nullptr, 9095, "nozzles"},
    {"noz_auto_d", "nozzle", "D fúvóka részt vesz az automata váltásban", "D az automatában", "", "Nem: ez a fúvóka (pl. folyékony műtrágyás) az automata váltásban soha nem dolgozik, kézi módban választható.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_noz_auto_d, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_auto_d)), nullptr, 9096, "nozzles"},
    {"noz_mode", "nozzle", "Fúvókaváltás", "Fúvókaváltás", "", "Automata: a munkanyomás-tartomány szerint vált fúvóka(kombinációt). Kézi: a FÚVÓKÁK oldal A-D gombjaival.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, noz_mode)), nullptr, 0, nullptr},
    {"p_work_min", "nozzle", "Munkanyomás minimum (fúvókaváltáshoz)", "Munkanyomás min.", "bar", "", ParamKind::Float, 0.5f, 20.0f, 0.1f, 1.5f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, p_work_min)), nullptr, 9098, "nozzles"},
    {"p_work_max", "nozzle", "Munkanyomás maximum (fúvókaváltáshoz)", "Munkanyomás max.", "bar", "", ParamKind::Float, 1.0f, 30.0f, 0.1f, 5.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, p_work_max)), nullptr, 9099, "nozzles"},
    {"cp_p_min", "nozzle", "CP4916 lapka munkanyomás minimum", "Lapka nyomás min.", "bar", "", ParamKind::Float, 0.2f, 20.0f, 0.1f, 0.5f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, cp_p_min)), nullptr, 9100, "nozzles"},
    {"cp_p_max", "nozzle", "CP4916 lapka munkanyomás maximum", "Lapka nyomás max.", "bar", "", ParamKind::Float, 0.5f, 30.0f, 0.1f, 4.0f, 1, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, cp_p_max)), nullptr, 9101, "nozzles"},
    {"liquid_density", "nozzle", "Folyadék sűrűsége (elméleti nyomás, fúvókaváltás)", "Folyadék sűrűség", "kg/l", "A fúvóka- és lapkatáblázatok vízre vonatkoznak: sűrűbb folyadékból ugyanazon a nyomáson kevesebb folyik (q ~ 1/√ρ). Pl. UAN oldat 1,28 kg/l → 0,88-szoros átfolyás.", ParamKind::Float, 0.5f, 2.0f, 0.01f, 1.0f, 2, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, liquid_density)), nullptr, 9102, "pressure"},
    {"droplet", "nozzle", "Váltási pont: 1 = nagy csepp (korai váltás) … 6 = nagy fedés (késői váltás)", "Csepp / fedés 1-6", "", "A két szomszédos fúvóka(kombináció) közös tartományát 6 részre osztja: 1 = a nagyobb fúvóka minél hamarabb belép (nagyobb csepp, kisebb nyomás), 6 = a kisebb fúvóka minél tovább kitart (nagyobb nyomás, jobb fedés).", ParamKind::Int, 1.0f, 6.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, droplet)), nullptr, 0, nullptr},
    {"noz_max", "nozzle", "Egyszerre dolgozó fúvókák legfeljebb", "Max. együtt", "db", "", ParamKind::Int, 1.0f, 4.0f, 1.0f, 4.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, noz_max)), nullptr, 9104, "combos"},
    {"noz_overlap_ms", "nozzle", "Átfedés váltáskor (előbb az új BE, utána a régi KI)", "Váltási átfedés", "ms", "", ParamKind::Int, 0.0f, 3000.0f, 50.0f, 400.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, noz_overlap_ms)), nullptr, 9105, "nozzles"},
    {"comb1", "nozzle", "1. kombináció (A) használható", "1. A", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb1, 2, static_cast<std::uint16_t>(offsetof(Settings, comb1)), nullptr, 9106, "combos"},
    {"comb2", "nozzle", "2. kombináció (B) használható", "2. B", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb2, 2, static_cast<std::uint16_t>(offsetof(Settings, comb2)), nullptr, 9107, "combos"},
    {"comb3", "nozzle", "3. kombináció (C) használható", "3. C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb3, 2, static_cast<std::uint16_t>(offsetof(Settings, comb3)), nullptr, 9108, "combos"},
    {"comb4", "nozzle", "4. kombináció (D) használható", "4. D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb4, 2, static_cast<std::uint16_t>(offsetof(Settings, comb4)), nullptr, 9109, "combos"},
    {"comb5", "nozzle", "5. kombináció (A+B) használható", "5. A+B", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb5, 2, static_cast<std::uint16_t>(offsetof(Settings, comb5)), nullptr, 9110, "combos"},
    {"comb6", "nozzle", "6. kombináció (A+B+C) használható", "6. A+B+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb6, 2, static_cast<std::uint16_t>(offsetof(Settings, comb6)), nullptr, 9111, "combos"},
    {"comb7", "nozzle", "7. kombináció (A+B+C+D) használható", "7. A+B+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb7, 2, static_cast<std::uint16_t>(offsetof(Settings, comb7)), nullptr, 9112, "combos"},
    {"comb8", "nozzle", "8. kombináció (B+C+D) használható", "8. B+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb8, 2, static_cast<std::uint16_t>(offsetof(Settings, comb8)), nullptr, 9113, "combos"},
    {"comb9", "nozzle", "9. kombináció (B+C) használható", "9. B+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb9, 2, static_cast<std::uint16_t>(offsetof(Settings, comb9)), nullptr, 9114, "combos"},
    {"comb10", "nozzle", "10. kombináció (B+D) használható", "10. B+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb10, 2, static_cast<std::uint16_t>(offsetof(Settings, comb10)), nullptr, 9115, "combos"},
    {"comb11", "nozzle", "11. kombináció (C+D) használható", "11. C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb11, 2, static_cast<std::uint16_t>(offsetof(Settings, comb11)), nullptr, 9116, "combos"},
    {"comb12", "nozzle", "12. kombináció (A+C) használható", "12. A+C", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb12, 2, static_cast<std::uint16_t>(offsetof(Settings, comb12)), nullptr, 9117, "combos"},
    {"comb13", "nozzle", "13. kombináció (A+D) használható", "13. A+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb13, 2, static_cast<std::uint16_t>(offsetof(Settings, comb13)), nullptr, 9118, "combos"},
    {"comb14", "nozzle", "14. kombináció (A+B+D) használható", "14. A+B+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb14, 2, static_cast<std::uint16_t>(offsetof(Settings, comb14)), nullptr, 9119, "combos"},
    {"comb15", "nozzle", "15. kombináció (A+C+D) használható", "15. A+C+D", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_comb15, 2, static_cast<std::uint16_t>(offsetof(Settings, comb15)), nullptr, 9120, "combos"},
    {"out_enable", "outputs", "Kimenetek engedélyezése (valódi szelepek, szabályzó)", "Kimenetek engedély.", "", "Biztonsági kapcsoló: Nem állásban a panel semmit nem kapcsol (szelepek, szabályzómotor), a számított értékek csak a kijelzőn látszanak. Csak kimenetekkel rendelkező panelen hat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_out_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, out_enable)), nullptr, 9121, "outputs"},
    {"main_out", "outputs", "Főelzáró kimenete", "Főelzáró kimenet", "", "Melyik szelepkimenetre kötött a főelzáró. A szakaszok sorban a többi kimenetet kapják (1. szakasz = első szabad kimenet). 'Szabályzó egyben főelzáró' esetén lehet 'Nincs'.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 8.0f, 0, OPT_main_out, 33, static_cast<std::uint16_t>(offsetof(Settings, main_out)), nullptr, 9122, "outputs"},
    {"valve_wiring", "outputs", "Szakaszszelepek bekötése", "Szelep bekötés", "", "Kétvezetékes: a H-híd zárásnál fordított polaritást ad. Egyvezetékes: nyitva = táp, zárva = nincs táp. Háromvezetékes: a szelep + és − szála közvetlenül a tápra (saját biztosítékkal), a vezérlőszál a kimenet 1. lábára: nyitva = +12 V, zárva = GND (mindig határozott jel). Fordított működésnél: szelepirány megfordítása.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_wiring, 3, static_cast<std::uint16_t>(offsetof(Settings, valve_wiring)), nullptr, 9123, "outputs"},
    {"main_mode", "outputs", "Főelzáró működése", "Főelzáró működés", "", "Polaritásváltós: zárásnál fordított polaritást kap. Csak kivezérlés: nyitva táp, zárva nincs táp. Az első szakasz indulásakor nyit, az utolsó leállásakor zár.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_main_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, main_mode)), nullptr, 9124, "outputs"},
    {"main_invert", "outputs", "Főelzáró fordított működés (inverz)", "Főelzáró inverz", "", "Igen: a főelzáró kimenete fordítva működik (pl. nyitásra tápot elvevő szelephez).", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_main_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, main_invert)), nullptr, 9125, "outputs"},
    {"io_ext", "outputs", "Kimeneti bővítők (PCA9685)", "Kimeneti bővítő", "", "További PCA9685 panelek a meglévővel azonos kiosztással (kimenetenként két csatorna, H-híddal), egymás utáni címeken (A0/A1 címláb): 9–16., 17–24., 25–32. kimenet.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_io_ext, 4, static_cast<std::uint16_t>(offsetof(Settings, io_ext)), nullptr, 9126, "outputs"},
    {"valve_invert", "outputs", "Szelepirány megfordítása (szakaszok)", "Szelepirány fordít", "", "Ha a szelepek fordítva működnek (nyitás helyett zárnak), ezzel cserélhető a két vezeték szerepe.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_valve_invert, 2, static_cast<std::uint16_t>(offsetof(Settings, valve_invert)), nullptr, 9127, "outputs"},
    {"noz_out_a", "outputs", "A fúvókasor kimenete (tandem / quattro)", "A sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_a, 33, static_cast<std::uint16_t>(offsetof(Settings, noz_out_a)), nullptr, 9128, "outputs"},
    {"noz_out_b", "outputs", "B fúvókasor kimenete (tandem / quattro)", "B sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_b, 33, static_cast<std::uint16_t>(offsetof(Settings, noz_out_b)), nullptr, 9129, "outputs"},
    {"noz_out_c", "outputs", "C fúvókasor kimenete (tandem / quattro)", "C sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_c, 33, static_cast<std::uint16_t>(offsetof(Settings, noz_out_c)), nullptr, 9130, "outputs"},
    {"noz_out_d", "outputs", "D fúvókasor kimenete (tandem / quattro)", "D sor kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_noz_out_d, 33, static_cast<std::uint16_t>(offsetof(Settings, noz_out_d)), nullptr, 9131, "outputs"},
    {"edge_l_mode", "outputs", "Bal szélszóró fúvóka", "Bal szélszóró", "", "Önálló: gombbal kapcsolható (ha a főelzáró nyitva). Szakasszal együtt: csak akkor nyit, ha a kiválasztott szakasz is permetez.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_l_mode)), nullptr, 9132, "edge"},
    {"edge_l_sec", "outputs", "Bal szélszóró ezzel a szakasszal", "Bal: szakasz", "", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 1.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_l_sec)), nullptr, 9133, "edge"},
    {"edge_l_out", "outputs", "Bal szélszóró kimenete", "Bal: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_l_out, 33, static_cast<std::uint16_t>(offsetof(Settings, edge_l_out)), nullptr, 9134, "edge"},
    {"edge_r_mode", "outputs", "Jobb szélszóró fúvóka", "Jobb szélszóró", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_mode, 3, static_cast<std::uint16_t>(offsetof(Settings, edge_r_mode)), nullptr, 9135, "edge"},
    {"edge_r_sec", "outputs", "Jobb szélszóró ezzel a szakasszal", "Jobb: szakasz", "", "", ParamKind::Int, 1.0f, 16.0f, 1.0f, 3.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, edge_r_sec)), nullptr, 9136, "edge"},
    {"edge_r_out", "outputs", "Jobb szélszóró kimenete", "Jobb: kimenet", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_edge_r_out, 33, static_cast<std::uint16_t>(offsetof(Settings, edge_r_out)), nullptr, 9137, "edge"},
    {"light_out", "outputs", "Munkalámpa kimenete", "Munkalámpa kimenet", "", "Nincs: a munkalámpa gomb nem jelenik meg. A lámpa a főkapcsolótól függetlenül kapcsol.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_light_out, 33, static_cast<std::uint16_t>(offsetof(Settings, light_out)), nullptr, 9138, "edge"},
    {"aog_enable", "tc", "AgOpenGPS kapcsolat (Ethernet, UDP 8888 / 9999)", "AgOpenGPS", "", "A panel gépmodulként jelenik meg az AgIO-ban: sebességet (PGN 254) és szakaszállapotot (PGN 239) kap, festést / munkakapcsolót (PGN 234) küld.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_enable, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_enable)), nullptr, 9139, "aog"},
    {"aog_ip_mode", "tc", "IP-cím", "IP-cím", "", "", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_aog_ip_mode, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_ip_mode)), nullptr, 9140, "aog"},
    {"aog_ip", "tc", "Fix IP-cím (az AgIO hálózatán)", "", "", "", ParamKind::Str, 7.0f, 15.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, aog_ip)), "192.168.5.132", 0, nullptr},
    {"sec_src", "tc", "Automatikus szakaszvezérlés forrása", "Auto szakasz forrás", "", "Az automata szakaszkapcsolás (A gomb) melyik rendszerből jöjjön.", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sec_src, 2, static_cast<std::uint16_t>(offsetof(Settings, sec_src)), nullptr, 9142, "aog"},
    {"aog_paint", "tc", "Festés / munkakapcsoló küldése az AgOpenGPS-nek", "Festés küldése", "", "Kijuttatás közben az AgOpenGPS a bekapcsolt szakaszokkal fest.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_aog_paint, 2, static_cast<std::uint16_t>(offsetof(Settings, aog_paint)), nullptr, 9143, "aog"},
    {"sim_flow", "service", "Átfolyásmérő szimuláció (nincs valódi szenzor)", "Átfolyás szimuláció", "", "A prototípus panelen nincs bekötve átfolyásmérő: a firmware a szabályzó kimenetéből egy egyszerű modellel állít elő impulzusokat.", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 1.0f, 0, OPT_sim_flow, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_flow)), nullptr, 9144, "sim"},
    {"sim_max_lpm", "service", "Szimulált max. átfolyás", "Szim. max. átfolyás", "l/min", "", ParamKind::Float, 1.0f, 1000.0f, 1.0f, 60.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, sim_max_lpm)), nullptr, 9145, "sim"},
    {"sim_wheel", "service", "Kerékimpulzus szimuláció a szimulált sebességből", "Kerék szimuláció", "", "", ParamKind::Bool, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_sim_wheel, 2, static_cast<std::uint16_t>(offsetof(Settings, sim_wheel)), nullptr, 9146, "sim"},
    {"wifi_pass", "service", "Wi-Fi jelszó (8–32 karakter)", "", "", "", ParamKind::Str, 8.0f, 32.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, wifi_pass)), "12345678", 0, nullptr},
    {"ecu_instance", "service", "ECU példány (több gép egy buszon)", "", "", "", ParamKind::Int, 0.0f, 7.0f, 1.0f, 0.0f, 0, nullptr, 0, static_cast<std::uint16_t>(offsetof(Settings, ecu_instance)), nullptr, 0, nullptr},
    {"grease_out", "outputs", "Automata zsírzó kimenete", "Zsírzó kimenet", "", "Nincs: nincs zsírzó, a gomb nem jelenik meg. Automata módban a zsírzó akkor jár, ha legalább egy szakasz nyitva van (a főelzárótól függetlenül, a szakaszokra épül), és megáll, ha mind zárva. A Zsírzó gomb (2. lap): Automata → Kézi BE → Kézi KI → Automata; bekapcsoláskor mindig Automata. A kimenet egy gépjármű-relé tekercsét kapcsolja (1. láb: +12 V, 2. láb: GND – polaritásváltás nélkül).", ParamKind::Enum, 0.0f, 0.0f, 1.0f, 0.0f, 0, OPT_grease_out, 33, static_cast<std::uint16_t>(offsetof(Settings, grease_out)), nullptr, 9149, "edge"},
};
#endif
} // namespace sprayer
