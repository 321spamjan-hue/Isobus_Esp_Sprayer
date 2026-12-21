// GENERÁLT FÁJL – ne szerkeszd kézzel! Forrás: tools/pool/generate_pool.py
#pragma once
#include <cstdint>

namespace vt {
constexpr std::uint32_t DESIGN_MASK_PX = 480;
constexpr std::uint32_t DESIGN_SOFTKEY_PX = 80;
constexpr std::uint32_t POOL_SIZE = 373654;
constexpr const char *POOL_VERSION = "SP18D81"; // a VT ez alapján cache-el
constexpr std::uint16_t VT_INPUT_BASE = 9000;
constexpr int BOOM_X0 = 6, BOOM_W = 468, SEC_Y = 306, SEC_H = 28, DROP_Y = 338;
constexpr int NOZ_X0 = 72, NOZ_Y0 = 136, NOZ_W = 396, NOZ_ROW_H = 20, NOZ_VMAX = 40;

constexpr std::uint16_t WORKING_SET = 0;
constexpr std::uint16_t DM_MAIN = 1000;
constexpr std::uint16_t DM_SECTIONS = 1010;
constexpr std::uint16_t DM_INFO = 1020;
constexpr std::uint16_t DM_MENU = 1030;
constexpr std::uint16_t DM_PAGE_RATE = 1040;
constexpr std::uint16_t DM_PAGE_MACHINE = 1041;
constexpr std::uint16_t DM_PAGE_SECTIONS_W = 1042;
constexpr std::uint16_t DM_PAGE_NOZZLES = 1043;
constexpr std::uint16_t DM_PAGE_COMBOS = 1044;
constexpr std::uint16_t DM_PAGE_PRESSURE = 1045;
constexpr std::uint16_t DM_PAGE_REGULATOR = 1046;
constexpr std::uint16_t DM_PAGE_SPEED = 1047;
constexpr std::uint16_t DM_PAGE_FLOW_CAL = 1048;
constexpr std::uint16_t DM_PAGE_OUTPUTS = 1049;
constexpr std::uint16_t DM_PAGE_EDGE = 1050;
constexpr std::uint16_t DM_PAGE_GEOMETRY = 1051;
constexpr std::uint16_t DM_PAGE_SECTIONS_X = 1052;
constexpr std::uint16_t DM_PAGE_AOG = 1053;
constexpr std::uint16_t DM_PAGE_SIM = 1054;
constexpr std::uint16_t DM_TANK = 1060;
constexpr std::uint16_t DM_NOZZLES = 1061;
constexpr std::uint16_t DM_NOZDIAG = 1062;
constexpr std::uint16_t DM_DIAG = 1080;
constexpr std::uint16_t DM_HYDRO = 1090;
constexpr std::uint16_t DM_GR_MACHINE = 1091;
constexpr std::uint16_t DM_GR_NOZZLE = 1092;
constexpr std::uint16_t DM_GR_CALIB = 1094;
constexpr std::uint16_t DM_GR_OUTPUTS = 1095;
constexpr std::uint16_t DM_GR_TC = 1096;
constexpr std::uint16_t DM_GR_SERVICE = 1097;
constexpr std::uint16_t AM_ALARM = 1100;
constexpr std::uint16_t CONT_SEC1 = 3000;
constexpr std::uint16_t CONT_SEC2 = 3001;
constexpr std::uint16_t CONT_SEC3 = 3002;
constexpr std::uint16_t CONT_SEC4 = 3003;
constexpr std::uint16_t CONT_SEC5 = 3004;
constexpr std::uint16_t CONT_SEC6 = 3005;
constexpr std::uint16_t CONT_SEC7 = 3006;
constexpr std::uint16_t CONT_SEC8 = 3007;
constexpr std::uint16_t CONT_SEC9 = 3008;
constexpr std::uint16_t CONT_SEC10 = 3009;
constexpr std::uint16_t CONT_SEC11 = 3010;
constexpr std::uint16_t CONT_SEC12 = 3011;
constexpr std::uint16_t CONT_SEC13 = 3012;
constexpr std::uint16_t CONT_SEC14 = 3013;
constexpr std::uint16_t CONT_SEC15 = 3014;
constexpr std::uint16_t CONT_SEC16 = 3015;
constexpr std::uint16_t CONT_DROP1 = 3020;
constexpr std::uint16_t CONT_DROP2 = 3021;
constexpr std::uint16_t CONT_DROP3 = 3022;
constexpr std::uint16_t CONT_DROP4 = 3023;
constexpr std::uint16_t CONT_DROP5 = 3024;
constexpr std::uint16_t CONT_DROP6 = 3025;
constexpr std::uint16_t CONT_DROP7 = 3026;
constexpr std::uint16_t CONT_DROP8 = 3027;
constexpr std::uint16_t CONT_DROP9 = 3028;
constexpr std::uint16_t CONT_DROP10 = 3029;
constexpr std::uint16_t CONT_DROP11 = 3030;
constexpr std::uint16_t CONT_DROP12 = 3031;
constexpr std::uint16_t CONT_DROP13 = 3032;
constexpr std::uint16_t CONT_DROP14 = 3033;
constexpr std::uint16_t CONT_DROP15 = 3034;
constexpr std::uint16_t CONT_DROP16 = 3035;
constexpr std::uint16_t CONT_SECROW1 = 3040;
constexpr std::uint16_t CONT_SECROW2 = 3041;
constexpr std::uint16_t CONT_SECROW3 = 3042;
constexpr std::uint16_t CONT_SECROW4 = 3043;
constexpr std::uint16_t CONT_SECROW5 = 3044;
constexpr std::uint16_t CONT_SECROW6 = 3045;
constexpr std::uint16_t CONT_SECROW7 = 3046;
constexpr std::uint16_t CONT_SECROW8 = 3047;
constexpr std::uint16_t CONT_SECROW9 = 3048;
constexpr std::uint16_t CONT_SECROW10 = 3049;
constexpr std::uint16_t CONT_SECROW11 = 3050;
constexpr std::uint16_t CONT_SECROW12 = 3051;
constexpr std::uint16_t CONT_SECROW13 = 3052;
constexpr std::uint16_t CONT_SECROW14 = 3053;
constexpr std::uint16_t CONT_SECROW15 = 3054;
constexpr std::uint16_t CONT_SECROW16 = 3055;
constexpr std::uint16_t CONT_SECW1 = 3060;
constexpr std::uint16_t CONT_SECW2 = 3061;
constexpr std::uint16_t CONT_SECW3 = 3062;
constexpr std::uint16_t CONT_SECW4 = 3063;
constexpr std::uint16_t CONT_SECW5 = 3064;
constexpr std::uint16_t CONT_SECW6 = 3065;
constexpr std::uint16_t CONT_SECW7 = 3066;
constexpr std::uint16_t CONT_SECW8 = 3067;
constexpr std::uint16_t CONT_SECW9 = 3068;
constexpr std::uint16_t CONT_SECW10 = 3069;
constexpr std::uint16_t CONT_SECW11 = 3070;
constexpr std::uint16_t CONT_SECW12 = 3071;
constexpr std::uint16_t CONT_SECW13 = 3072;
constexpr std::uint16_t CONT_SECW14 = 3073;
constexpr std::uint16_t CONT_SECW15 = 3074;
constexpr std::uint16_t CONT_SECW16 = 3075;
constexpr std::uint16_t CONT_EDGE_L = 3090;
constexpr std::uint16_t CONT_EDGE_R = 3091;
constexpr std::uint16_t CONT_DIAG_EXT = 3093;
constexpr std::uint16_t CONT_SECX1 = 3100;
constexpr std::uint16_t CONT_SECX2 = 3101;
constexpr std::uint16_t CONT_SECX3 = 3102;
constexpr std::uint16_t CONT_SECX4 = 3103;
constexpr std::uint16_t CONT_SECX5 = 3104;
constexpr std::uint16_t CONT_SECX6 = 3105;
constexpr std::uint16_t CONT_SECX7 = 3106;
constexpr std::uint16_t CONT_SECX8 = 3107;
constexpr std::uint16_t CONT_SECX9 = 3108;
constexpr std::uint16_t CONT_SECX10 = 3109;
constexpr std::uint16_t CONT_SECX11 = 3110;
constexpr std::uint16_t CONT_SECX12 = 3111;
constexpr std::uint16_t CONT_SECX13 = 3112;
constexpr std::uint16_t CONT_SECX14 = 3113;
constexpr std::uint16_t CONT_SECX15 = 3114;
constexpr std::uint16_t CONT_SECX16 = 3115;
constexpr std::uint16_t CONT_NOZROW1 = 3140;
constexpr std::uint16_t CONT_NOZROW2 = 3141;
constexpr std::uint16_t CONT_NOZROW3 = 3142;
constexpr std::uint16_t CONT_NOZROW4 = 3143;
constexpr std::uint16_t CONT_NOZROW5 = 3144;
constexpr std::uint16_t CONT_NOZROW6 = 3145;
constexpr std::uint16_t CONT_NOZROW7 = 3146;
constexpr std::uint16_t CONT_NOZROW8 = 3147;
constexpr std::uint16_t CONT_NOZROW9 = 3148;
constexpr std::uint16_t CONT_NOZROW10 = 3149;
constexpr std::uint16_t CONT_NOZROW11 = 3150;
constexpr std::uint16_t CONT_NOZROW12 = 3151;
constexpr std::uint16_t CONT_NOZROW13 = 3152;
constexpr std::uint16_t CONT_NOZROW14 = 3153;
constexpr std::uint16_t CONT_NOZROW15 = 3154;
constexpr std::uint16_t CONT_NOZ_MARK = 3160;
constexpr std::uint16_t CONT_NCHIP_ON1 = 3170;
constexpr std::uint16_t CONT_NCHIP_CP1 = 3171;
constexpr std::uint16_t CONT_NCHIP1 = 3172;
constexpr std::uint16_t CONT_NCHIP_ON2 = 3173;
constexpr std::uint16_t CONT_NCHIP_CP2 = 3174;
constexpr std::uint16_t CONT_NCHIP2 = 3175;
constexpr std::uint16_t CONT_NCHIP_ON3 = 3176;
constexpr std::uint16_t CONT_NCHIP_CP3 = 3177;
constexpr std::uint16_t CONT_NCHIP3 = 3178;
constexpr std::uint16_t CONT_NCHIP_ON4 = 3179;
constexpr std::uint16_t CONT_NCHIP_CP4 = 3180;
constexpr std::uint16_t CONT_NCHIP4 = 3181;
constexpr std::uint16_t CONT_NU_DROP1 = 3182;
constexpr std::uint16_t CONT_NU_AUTO1 = 3183;
constexpr std::uint16_t CONT_NU_CP1 = 3184;
constexpr std::uint16_t CONT_NU1 = 3185;
constexpr std::uint16_t CONT_NU_DROP2 = 3186;
constexpr std::uint16_t CONT_NU_AUTO2 = 3187;
constexpr std::uint16_t CONT_NU_CP2 = 3188;
constexpr std::uint16_t CONT_NU2 = 3189;
constexpr std::uint16_t CONT_NU_DROP3 = 3190;
constexpr std::uint16_t CONT_NU_AUTO3 = 3191;
constexpr std::uint16_t CONT_NU_CP3 = 3192;
constexpr std::uint16_t CONT_NU3 = 3193;
constexpr std::uint16_t CONT_NU_DROP4 = 3194;
constexpr std::uint16_t CONT_NU_AUTO4 = 3195;
constexpr std::uint16_t CONT_NU_CP4 = 3196;
constexpr std::uint16_t CONT_NU4 = 3197;
constexpr std::uint16_t CONT_DIAG_EXT2 = 3198;
constexpr std::uint16_t CONT_DIAG_EXT3 = 3199;
constexpr std::uint16_t CONT_P_SECTION_CTRL = 3200;
constexpr std::uint16_t CONT_P_WORK_SW_TC = 3201;
constexpr std::uint16_t CONT_P_NOZ_ISO_B = 3202;
constexpr std::uint16_t CONT_P_NOZ_ISO_C = 3203;
constexpr std::uint16_t CONT_P_NOZ_ISO_D = 3204;
constexpr std::uint16_t CONT_P_NOZ_AUTO_A = 3205;
constexpr std::uint16_t CONT_P_NOZ_AUTO_B = 3206;
constexpr std::uint16_t CONT_P_NOZ_AUTO_C = 3207;
constexpr std::uint16_t CONT_P_NOZ_AUTO_D = 3208;
constexpr std::uint16_t CONT_P_CP_P_MIN = 3209;
constexpr std::uint16_t CONT_P_CP_P_MAX = 3210;
constexpr std::uint16_t CONT_P_NOZ_OVERLAP_MS = 3211;
constexpr std::uint16_t CONT_P_NOZ_MAX = 3212;
constexpr std::uint16_t CONT_P_COMB1 = 3213;
constexpr std::uint16_t CONT_P_COMB2 = 3214;
constexpr std::uint16_t CONT_P_COMB3 = 3215;
constexpr std::uint16_t CONT_P_COMB4 = 3216;
constexpr std::uint16_t CONT_P_COMB5 = 3217;
constexpr std::uint16_t CONT_P_COMB6 = 3218;
constexpr std::uint16_t CONT_P_COMB7 = 3219;
constexpr std::uint16_t CONT_P_COMB8 = 3220;
constexpr std::uint16_t CONT_P_COMB9 = 3221;
constexpr std::uint16_t CONT_P_COMB10 = 3222;
constexpr std::uint16_t CONT_P_COMB11 = 3223;
constexpr std::uint16_t CONT_P_COMB12 = 3224;
constexpr std::uint16_t CONT_P_COMB13 = 3225;
constexpr std::uint16_t CONT_P_COMB14 = 3226;
constexpr std::uint16_t CONT_P_COMB15 = 3227;
constexpr std::uint16_t CONT_P_NOZ_OUT_A = 3228;
constexpr std::uint16_t CONT_P_NOZ_OUT_B = 3229;
constexpr std::uint16_t CONT_P_NOZ_OUT_C = 3230;
constexpr std::uint16_t CONT_P_NOZ_OUT_D = 3231;
constexpr std::uint16_t CONT_P_EDGE_L_SEC = 3232;
constexpr std::uint16_t CONT_P_EDGE_L_OUT = 3233;
constexpr std::uint16_t CONT_P_EDGE_R_SEC = 3234;
constexpr std::uint16_t CONT_P_EDGE_R_OUT = 3235;
constexpr std::uint16_t CONT_HARR_INNER_L_OPEN = 3236;
constexpr std::uint16_t CONT_HARR_INNER_L_CLOSE = 3237;
constexpr std::uint16_t CONT_HARR_OUTER_L_OPEN = 3238;
constexpr std::uint16_t CONT_HARR_OUTER_L_CLOSE = 3239;
constexpr std::uint16_t CONT_HARR_INNER_R_OPEN = 3240;
constexpr std::uint16_t CONT_HARR_INNER_R_CLOSE = 3241;
constexpr std::uint16_t CONT_HARR_OUTER_R_OPEN = 3242;
constexpr std::uint16_t CONT_HARR_OUTER_R_CLOSE = 3243;
constexpr std::uint16_t CONT_HROW1 = 3244;
constexpr std::uint16_t CONT_HROW2 = 3245;
constexpr std::uint16_t CONT_HROW3 = 3246;
constexpr std::uint16_t CONT_HROW4 = 3247;
constexpr std::uint16_t CONT_HROW5 = 3248;
constexpr std::uint16_t CONT_HROW6 = 3249;
constexpr std::uint16_t CONT_HROW7 = 3250;
constexpr std::uint16_t CONT_HROW8 = 3251;
constexpr std::uint16_t CONT_HROW9 = 3252;
constexpr std::uint16_t SK_MAIN = 4000;
constexpr std::uint16_t SK_BACK = 4001;
constexpr std::uint16_t SK_INFO = 4002;
constexpr std::uint16_t SK_MENU = 4003;
constexpr std::uint16_t SK_SECW = 4004;
constexpr std::uint16_t SK_TANK = 4005;
constexpr std::uint16_t SK_FCAL = 4006;
constexpr std::uint16_t SK_WCAL = 4007;
constexpr std::uint16_t SK_ALARM = 4008;
constexpr std::uint16_t SK_SECTIONS_1 = 4011;
constexpr std::uint16_t SK_SECTIONS_2 = 4012;
constexpr std::uint16_t SK_SECTIONS_3 = 4013;
constexpr std::uint16_t SK_SECTIONS_4 = 4014;
constexpr std::uint16_t SK_SECTIONS_5 = 4015;
constexpr std::uint16_t SK_SECTIONS_6 = 4016;
constexpr std::uint16_t SK_SECTIONS_7 = 4017;
constexpr std::uint16_t SK_SECTIONS_8 = 4018;
constexpr std::uint16_t SK_SECTIONS_9 = 4019;
constexpr std::uint16_t SK_SECTIONS_10 = 4020;
constexpr std::uint16_t SK_SECTIONS_11 = 4021;
constexpr std::uint16_t SK_SECTIONS_12 = 4022;
constexpr std::uint16_t SK_SECTIONS_13 = 4023;
constexpr std::uint16_t SK_SECTIONS_14 = 4024;
constexpr std::uint16_t SK_SECTIONS_15 = 4025;
constexpr std::uint16_t SK_SECTIONS_16 = 4026;
constexpr std::uint16_t SK_PRESS = 4031;
constexpr std::uint16_t SK_NOZ = 4032;
constexpr std::uint16_t SK_MAIN2 = 4033;
constexpr std::uint16_t SK_MAIN3 = 4034;
constexpr std::uint16_t SK_NOZDIAG = 4035;
constexpr std::uint16_t SK_HYDRO = 4036;
constexpr std::uint16_t SK_GR_MACHINE = 4041;
constexpr std::uint16_t SK_GR_NOZZLE = 4042;
constexpr std::uint16_t SK_GR_CALIB = 4044;
constexpr std::uint16_t SK_GR_OUTPUTS = 4045;
constexpr std::uint16_t SK_GR_TC = 4046;
constexpr std::uint16_t SK_GR_SERVICE = 4047;
constexpr std::uint16_t K_MASTER = 5000;
constexpr std::uint16_t K_MODE = 5001;
constexpr std::uint16_t K_PLUS = 5002;
constexpr std::uint16_t K_MINUS = 5003;
constexpr std::uint16_t K_SECTIONS = 5004;
constexpr std::uint16_t K_PRESET = 5005;
constexpr std::uint16_t K_INFO = 5006;
constexpr std::uint16_t K_MENU = 5007;
constexpr std::uint16_t K_BACK = 5008;
constexpr std::uint16_t K_SEC_ALL = 5009;
constexpr std::uint16_t K_SEC_AUTO = 5010;
constexpr std::uint16_t K_S1 = 5011;
constexpr std::uint16_t K_S2 = 5012;
constexpr std::uint16_t K_S3 = 5013;
constexpr std::uint16_t K_S4 = 5014;
constexpr std::uint16_t K_S5 = 5015;
constexpr std::uint16_t K_S6 = 5016;
constexpr std::uint16_t K_S7 = 5017;
constexpr std::uint16_t K_S8 = 5018;
constexpr std::uint16_t K_S9 = 5019;
constexpr std::uint16_t K_S10 = 5020;
constexpr std::uint16_t K_S11 = 5021;
constexpr std::uint16_t K_S12 = 5022;
constexpr std::uint16_t K_S13 = 5023;
constexpr std::uint16_t K_S14 = 5024;
constexpr std::uint16_t K_S15 = 5025;
constexpr std::uint16_t K_S16 = 5026;
constexpr std::uint16_t K_RESET_DAY = 5027;
constexpr std::uint16_t K_TANK = 5028;
constexpr std::uint16_t K_EQUAL = 5029;
constexpr std::uint16_t K_TANK_FULL = 5030;
constexpr std::uint16_t K_TANK_EMPTY = 5031;
constexpr std::uint16_t K_FCAL_START = 5032;
constexpr std::uint16_t K_FCAL_STOP = 5033;
constexpr std::uint16_t K_FCAL_SAVE = 5034;
constexpr std::uint16_t K_FCAL_CANCEL = 5035;
constexpr std::uint16_t K_WCAL_START = 5036;
constexpr std::uint16_t K_WCAL_STOP = 5037;
constexpr std::uint16_t K_WCAL_SAVE = 5038;
constexpr std::uint16_t K_WCAL_CANCEL = 5039;
constexpr std::uint16_t K_ACK = 5040;
constexpr std::uint16_t K_L_CLOSE = 5041;
constexpr std::uint16_t K_L_OPEN = 5042;
constexpr std::uint16_t K_R_CLOSE = 5043;
constexpr std::uint16_t K_R_OPEN = 5044;
constexpr std::uint16_t K_EDGE_L = 5045;
constexpr std::uint16_t K_EDGE_R = 5046;
constexpr std::uint16_t K_PZERO = 5047;
constexpr std::uint16_t K_RATE_RESET = 5048;
constexpr std::uint16_t K_NOZZLES = 5049;
constexpr std::uint16_t K_DROP_PLUS = 5050;
constexpr std::uint16_t K_DROP_MINUS = 5051;
constexpr std::uint16_t K_LIGHT = 5052;
constexpr std::uint16_t K_PAGE_NEXT = 5053;
constexpr std::uint16_t K_SLOT1 = 5054;
constexpr std::uint16_t K_SLOT2 = 5055;
constexpr std::uint16_t K_SLOT3 = 5056;
constexpr std::uint16_t K_SLOT4 = 5057;
constexpr std::uint16_t K_DIAGRAM = 5058;
constexpr std::uint16_t K_NOZ_SET = 5059;
constexpr std::uint16_t K_COMBOS = 5060;
constexpr std::uint16_t K_NOZ_A = 5061;
constexpr std::uint16_t K_NOZ_B = 5062;
constexpr std::uint16_t K_NOZ_C = 5063;
constexpr std::uint16_t K_NOZ_D = 5064;
constexpr std::uint16_t K_NOZ_AUTO = 5065;
constexpr std::uint16_t K_GR_RATE = 5066;
constexpr std::uint16_t K_GR_MACHINE = 5067;
constexpr std::uint16_t K_GR_NOZZLE = 5068;
constexpr std::uint16_t K_GR_REGULATOR = 5069;
constexpr std::uint16_t K_GR_CALIB = 5070;
constexpr std::uint16_t K_GR_OUTPUTS = 5071;
constexpr std::uint16_t K_GR_TC = 5072;
constexpr std::uint16_t K_GR_SERVICE = 5073;
constexpr std::uint16_t K_PG_RATE = 5074;
constexpr std::uint16_t K_PG_MACHINE = 5075;
constexpr std::uint16_t K_PG_SECTIONS_W = 5076;
constexpr std::uint16_t K_PG_NOZZLES = 5077;
constexpr std::uint16_t K_PG_COMBOS = 5078;
constexpr std::uint16_t K_PG_PRESSURE = 5079;
constexpr std::uint16_t K_PG_REGULATOR = 5080;
constexpr std::uint16_t K_PG_SPEED = 5081;
constexpr std::uint16_t K_PG_FLOW_CAL = 5082;
constexpr std::uint16_t K_PG_OUTPUTS = 5083;
constexpr std::uint16_t K_PG_EDGE = 5084;
constexpr std::uint16_t K_PG_GEOMETRY = 5085;
constexpr std::uint16_t K_PG_SECTIONS_X = 5086;
constexpr std::uint16_t K_PG_AOG = 5087;
constexpr std::uint16_t K_PG_SIM = 5088;
constexpr std::uint16_t K_PG_IO = 5089;
constexpr std::uint16_t K_PG_NOZ_UNIT = 5090;
constexpr std::uint16_t K_GREASE = 5091;
constexpr std::uint16_t K_BLANK2 = 5092;
constexpr std::uint16_t K_BLANK3 = 5093;
constexpr std::uint16_t K_BLANK4 = 5094;
constexpr std::uint16_t K_BLANK5 = 5095;
constexpr std::uint16_t K_BLANK6 = 5096;
constexpr std::uint16_t K_HYD = 5900;
constexpr std::uint16_t K_HY1 = 5901;
constexpr std::uint16_t K_HY2 = 5902;
constexpr std::uint16_t K_HY3 = 5903;
constexpr std::uint16_t K_HY4 = 5904;
constexpr std::uint16_t K_HY5 = 5905;
constexpr std::uint16_t K_HY6 = 5906;
constexpr std::uint16_t K_HY7 = 5907;
constexpr std::uint16_t K_HY8 = 5908;
constexpr std::uint16_t K_HPAGE = 5909;
constexpr std::uint16_t BTN_GR_RATE = 6000;
constexpr std::uint16_t BTN_GR_MACHINE = 6001;
constexpr std::uint16_t BTN_GR_NOZZLE = 6002;
constexpr std::uint16_t BTN_GR_REGULATOR = 6003;
constexpr std::uint16_t BTN_GR_CALIB = 6004;
constexpr std::uint16_t BTN_GR_OUTPUTS = 6005;
constexpr std::uint16_t BTN_GR_TC = 6006;
constexpr std::uint16_t BTN_GR_SERVICE = 6007;
constexpr std::uint16_t BTN_PG_MACHINE = 6204;
constexpr std::uint16_t BTN_PG_SECTIONS_W = 6205;
constexpr std::uint16_t BTN_PG_NOZ_UNIT = 6208;
constexpr std::uint16_t BTN_PG_PRESSURE = 6209;
constexpr std::uint16_t BTN_PG_SPEED = 6216;
constexpr std::uint16_t BTN_PG_FLOW_CAL = 6217;
constexpr std::uint16_t BTN_PG_OUTPUTS = 6220;
constexpr std::uint16_t BTN_PG_EDGE = 6221;
constexpr std::uint16_t BTN_PG_GEOMETRY = 6224;
constexpr std::uint16_t BTN_PG_SECTIONS_X = 6225;
constexpr std::uint16_t BTN_PG_AOG = 6226;
constexpr std::uint16_t BTN_PG_IO = 6228;
constexpr std::uint16_t BTN_PG_SIM = 6229;
constexpr std::uint16_t VT_IN_WCAL_DIST = 9500;
constexpr std::uint16_t VT_IN_WCAL_PULSES = 9501;
constexpr std::uint16_t VT_IN_CAL_BEFORE = 9502;
constexpr std::uint16_t VT_IN_CAL_AFTER = 9503;
constexpr std::uint16_t VT_IN_CAL_LITERS = 9504;
constexpr std::uint16_t VT_IN_TANK_NEW = 9505;
constexpr std::uint16_t STR_MSG_MASTER_OFF = 11000;
constexpr std::uint16_t STR_MSG_SPRAYING = 11001;
constexpr std::uint16_t STR_MSG_NO_SECTIONS = 11002;
constexpr std::uint16_t STR_MSG_SPEED_LOW = 11003;
constexpr std::uint16_t STR_MSG_NO_SPEED = 11004;
constexpr std::uint16_t STR_MSG_HOLD = 11005;
constexpr std::uint16_t STR_MSG_CALIBRATING = 11006;
constexpr std::uint16_t STR_MSG_MANUAL = 11007;
constexpr std::uint16_t STR_MSG_WORK_UP = 11008;
constexpr std::uint16_t STR_ALARM_0 = 11009;
constexpr std::uint16_t STR_ALARM_1 = 11010;
constexpr std::uint16_t STR_ALARM_2 = 11011;
constexpr std::uint16_t STR_ALARM_3 = 11012;
constexpr std::uint16_t STR_ALARM_4 = 11013;
constexpr std::uint16_t STR_ALARM_5 = 11014;
constexpr std::uint16_t STR_ALARM_6 = 11015;
constexpr std::uint16_t STR_ALARM_7 = 11016;
constexpr std::uint16_t STR_ALARM_8 = 11017;
constexpr std::uint16_t STR_ALARM_9 = 11018;
constexpr std::uint16_t STR_ALARM_10 = 11019;
constexpr std::uint16_t STR_ALARM_11 = 11020;
constexpr std::uint16_t STR_ALARM_12 = 11021;
constexpr std::uint16_t STR_ALARM_13 = 11022;
constexpr std::uint16_t STR_ALARM_14 = 11023;
constexpr std::uint16_t STR_ALARM_15 = 11024;
constexpr std::uint16_t STR_ALARM_16 = 11025;
constexpr std::uint16_t STR_ALARMBIG_0 = 11026;
constexpr std::uint16_t STR_ALARMBIG_1 = 11027;
constexpr std::uint16_t STR_ALARMBIG_2 = 11028;
constexpr std::uint16_t STR_ALARMBIG_3 = 11029;
constexpr std::uint16_t STR_ALARMBIG_4 = 11030;
constexpr std::uint16_t STR_ALARMBIG_5 = 11031;
constexpr std::uint16_t STR_ALARMBIG_6 = 11032;
constexpr std::uint16_t STR_ALARMBIG_7 = 11033;
constexpr std::uint16_t STR_ALARMBIG_8 = 11034;
constexpr std::uint16_t STR_ALARMBIG_9 = 11035;
constexpr std::uint16_t STR_ALARMBIG_10 = 11036;
constexpr std::uint16_t STR_ALARMBIG_11 = 11037;
constexpr std::uint16_t STR_ALARMBIG_12 = 11038;
constexpr std::uint16_t STR_ALARMBIG_13 = 11039;
constexpr std::uint16_t STR_ALARMBIG_14 = 11040;
constexpr std::uint16_t STR_ALARMBIG_15 = 11041;
constexpr std::uint16_t STR_ALARMBIG_16 = 11042;
constexpr std::uint16_t STR_CAL_IDLE = 11043;
constexpr std::uint16_t STR_CAL_RUN = 11044;
constexpr std::uint16_t STR_CAL_STOP = 11045;
constexpr std::uint16_t STR_DIR_MORE = 11046;
constexpr std::uint16_t STR_DIR_LESS = 11047;
constexpr std::uint16_t STR_YES = 11048;
constexpr std::uint16_t STR_NO = 11049;
constexpr std::uint16_t STR_OK = 11050;
constexpr std::uint16_t STR_DIFF = 11051;
constexpr std::uint16_t STR_TC_ON = 11052;
constexpr std::uint16_t STR_TC_OFF = 11053;
constexpr std::uint16_t STR_TC_DIS = 11054;
constexpr std::uint16_t STR_P_MEAS = 11055;
constexpr std::uint16_t STR_P_THEORY = 11056;
constexpr std::uint16_t STR_IO_OK = 11057;
constexpr std::uint16_t STR_IO_ERR = 11058;
constexpr std::uint16_t STR_IO_NONE = 11059;
constexpr std::uint16_t STR_AUTO = 11060;
constexpr std::uint16_t STR_MANUAL = 11061;
constexpr std::uint16_t STR_COMBO0 = 11062;
constexpr std::uint16_t STR_COMBO1 = 11063;
constexpr std::uint16_t STR_COMBO2 = 11064;
constexpr std::uint16_t STR_COMBO3 = 11065;
constexpr std::uint16_t STR_COMBO4 = 11066;
constexpr std::uint16_t STR_COMBO5 = 11067;
constexpr std::uint16_t STR_COMBO6 = 11068;
constexpr std::uint16_t STR_COMBO7 = 11069;
constexpr std::uint16_t STR_COMBO8 = 11070;
constexpr std::uint16_t STR_COMBO9 = 11071;
constexpr std::uint16_t STR_COMBO10 = 11072;
constexpr std::uint16_t STR_COMBO11 = 11073;
constexpr std::uint16_t STR_COMBO12 = 11074;
constexpr std::uint16_t STR_COMBO13 = 11075;
constexpr std::uint16_t STR_COMBO14 = 11076;
constexpr std::uint16_t STR_COMBO15 = 11077;
constexpr std::uint16_t STR_COMBOS0 = 11078;
constexpr std::uint16_t STR_COMBOS1 = 11079;
constexpr std::uint16_t STR_COMBOS2 = 11080;
constexpr std::uint16_t STR_COMBOS3 = 11081;
constexpr std::uint16_t STR_COMBOS4 = 11082;
constexpr std::uint16_t STR_COMBOS5 = 11083;
constexpr std::uint16_t STR_COMBOS6 = 11084;
constexpr std::uint16_t STR_COMBOS7 = 11085;
constexpr std::uint16_t STR_COMBOS8 = 11086;
constexpr std::uint16_t STR_COMBOS9 = 11087;
constexpr std::uint16_t STR_COMBOS10 = 11088;
constexpr std::uint16_t STR_COMBOS11 = 11089;
constexpr std::uint16_t STR_COMBOS12 = 11090;
constexpr std::uint16_t STR_COMBOS13 = 11091;
constexpr std::uint16_t STR_COMBOS14 = 11092;
constexpr std::uint16_t STR_COMBOS15 = 11093;
constexpr std::uint16_t STR_BYPASS = 11160;
constexpr std::uint16_t STR_DYNAMIC = 11161;
constexpr std::uint16_t STR_ISO0 = 11230;
constexpr std::uint16_t STR_ISO1 = 11231;
constexpr std::uint16_t STR_ISO2 = 11232;
constexpr std::uint16_t STR_ISO3 = 11233;
constexpr std::uint16_t STR_ISO4 = 11234;
constexpr std::uint16_t STR_ISO5 = 11235;
constexpr std::uint16_t STR_ISO6 = 11236;
constexpr std::uint16_t STR_ISO7 = 11237;
constexpr std::uint16_t STR_ISO8 = 11238;
constexpr std::uint16_t STR_ISO9 = 11239;
constexpr std::uint16_t STR_ISO10 = 11240;
constexpr std::uint16_t STR_ISO11 = 11241;
constexpr std::uint16_t STR_ISO12 = 11242;
constexpr std::uint16_t STR_ISO13 = 11243;
constexpr std::uint16_t STR_ISO14 = 11244;
constexpr std::uint16_t STR_ISO15 = 11245;
constexpr std::uint16_t STR_ISO16 = 11246;
constexpr std::uint16_t STR_ISO17 = 11247;
constexpr std::uint16_t STR_ISO18 = 11248;
constexpr std::uint16_t STR_ISO19 = 11249;
constexpr std::uint16_t STR_ISO20 = 11250;
constexpr std::uint16_t STR_ISO21 = 11251;
constexpr std::uint16_t STR_ISO22 = 11252;
constexpr std::uint16_t STR_ISO23 = 11253;
constexpr std::uint16_t STR_ISO24 = 11254;
constexpr std::uint16_t STR_ISO25 = 11255;
constexpr std::uint16_t STR_ISO26 = 11256;
constexpr std::uint16_t STR_ISO27 = 11257;
constexpr std::uint16_t STR_ISO28 = 11258;
constexpr std::uint16_t STR_ISO29 = 11259;
constexpr std::uint16_t STR_ISO30 = 11260;
constexpr std::uint16_t STR_ISO31 = 11261;
constexpr std::uint16_t STR_ISO32 = 11262;
constexpr std::uint16_t STR_ISO33 = 11263;
constexpr std::uint16_t STR_ISO34 = 11264;
constexpr std::uint16_t STR_ISO35 = 11265;
constexpr std::uint16_t STR_ISO36 = 11266;
constexpr std::uint16_t STR_ISO37 = 11267;
constexpr std::uint16_t STR_ISO38 = 11268;
constexpr std::uint16_t STR_ISO39 = 11269;
constexpr std::uint16_t STR_ISO40 = 11270;
constexpr std::uint16_t STR_ISO41 = 11271;
constexpr std::uint16_t STR_ISO42 = 11272;
constexpr std::uint16_t STR_ISO43 = 11273;
constexpr std::uint16_t STR_ISO44 = 11274;
constexpr std::uint16_t STR_ISO45 = 11275;
constexpr std::uint16_t STR_ISO46 = 11276;
constexpr std::uint16_t STR_ISO47 = 11277;
constexpr std::uint16_t STR_ISO48 = 11278;
constexpr std::uint16_t STR_ISO49 = 11279;
constexpr std::uint16_t STR_ISO50 = 11280;
constexpr std::uint16_t STR_ISO51 = 11281;
constexpr std::uint16_t STR_ISO52 = 11282;
constexpr std::uint16_t STR_ISO53 = 11283;
constexpr std::uint16_t STR_ISO54 = 11284;
constexpr std::uint16_t STR_ISO55 = 11285;
constexpr std::uint16_t STR_ISO56 = 11286;
constexpr std::uint16_t STR_ISO57 = 11287;
constexpr std::uint16_t STR_ISO58 = 11288;
constexpr std::uint16_t STR_ISO59 = 11289;
constexpr std::uint16_t STR_ISO60 = 11290;
constexpr std::uint16_t STR_ISO61 = 11291;
constexpr std::uint16_t STR_ISO62 = 11292;
constexpr std::uint16_t STR_ISO63 = 11293;
constexpr std::uint16_t STR_ISO64 = 11294;
constexpr std::uint16_t STR_ISO65 = 11295;
constexpr std::uint16_t STR_ISO66 = 11296;
constexpr std::uint16_t STR_ISO67 = 11297;
constexpr std::uint16_t STR_ISO68 = 11298;
constexpr std::uint16_t STR_ISO69 = 11299;
constexpr std::uint16_t STR_ISO70 = 11300;
constexpr std::uint16_t STR_ISO71 = 11301;
constexpr std::uint16_t STR_ISO72 = 11302;
constexpr std::uint16_t STR_ISO73 = 11303;
constexpr std::uint16_t STR_ISO74 = 11304;
constexpr std::uint16_t STR_ISO75 = 11305;
constexpr std::uint16_t STR_ISO76 = 11306;
constexpr std::uint16_t STR_ISO77 = 11307;
constexpr std::uint16_t STR_ISO78 = 11308;
constexpr std::uint16_t STR_ISO79 = 11309;
constexpr std::uint16_t STR_ISO80 = 11310;
constexpr std::uint16_t STR_ISO81 = 11311;
constexpr std::uint16_t STR_ISO82 = 11312;
constexpr std::uint16_t STR_ISO83 = 11313;
constexpr std::uint16_t STR_ISO84 = 11314;
constexpr std::uint16_t STR_ISO85 = 11315;
constexpr std::uint16_t STR_ISO86 = 11316;
constexpr std::uint16_t STR_ISO87 = 11317;
constexpr std::uint16_t STR_ISO88 = 11318;
constexpr std::uint16_t STR_ISO89 = 11319;
constexpr std::uint16_t STR_ISO90 = 11320;
constexpr std::uint16_t STR_ISO91 = 11321;
constexpr std::uint16_t OUT_ACT_RATE = 12000;
constexpr std::uint16_t OUT_TGT_RATE = 12001;
constexpr std::uint16_t OUT_OFFSET = 12002;
constexpr std::uint16_t OUT_BASE_RATE = 12003;
constexpr std::uint16_t OUT_TGT_LPM = 12004;
constexpr std::uint16_t OUT_SPEED = 12005;
constexpr std::uint16_t OUT_FLOW = 12006;
constexpr std::uint16_t OUT_TANK = 12007;
constexpr std::uint16_t OUT_TANK_PCT = 12008;
constexpr std::uint16_t OUT_REMAIN_HA = 12009;
constexpr std::uint16_t OUT_REMAIN_KM = 12010;
constexpr std::uint16_t OUT_SECNUM1 = 12011;
constexpr std::uint16_t OUT_SECNUM2 = 12012;
constexpr std::uint16_t OUT_SECNUM3 = 12013;
constexpr std::uint16_t OUT_SECNUM4 = 12014;
constexpr std::uint16_t OUT_SECNUM5 = 12015;
constexpr std::uint16_t OUT_SECNUM6 = 12016;
constexpr std::uint16_t OUT_SECNUM7 = 12017;
constexpr std::uint16_t OUT_SECNUM8 = 12018;
constexpr std::uint16_t OUT_SECNUM9 = 12019;
constexpr std::uint16_t OUT_SECNUM10 = 12020;
constexpr std::uint16_t OUT_SECNUM11 = 12021;
constexpr std::uint16_t OUT_SECNUM12 = 12022;
constexpr std::uint16_t OUT_SECNUM13 = 12023;
constexpr std::uint16_t OUT_SECNUM14 = 12024;
constexpr std::uint16_t OUT_SECNUM15 = 12025;
constexpr std::uint16_t OUT_SECNUM16 = 12026;
constexpr std::uint16_t OUT_PRESSURE = 12027;
constexpr std::uint16_t OUT_PWM = 12028;
constexpr std::uint16_t OUT_ERR = 12029;
constexpr std::uint16_t OUT_SECW1 = 12030;
constexpr std::uint16_t OUT_SECW2 = 12031;
constexpr std::uint16_t OUT_SECW3 = 12032;
constexpr std::uint16_t OUT_SECW4 = 12033;
constexpr std::uint16_t OUT_SECW5 = 12034;
constexpr std::uint16_t OUT_SECW6 = 12035;
constexpr std::uint16_t OUT_SECW7 = 12036;
constexpr std::uint16_t OUT_SECW8 = 12037;
constexpr std::uint16_t OUT_SECW9 = 12038;
constexpr std::uint16_t OUT_SECW10 = 12039;
constexpr std::uint16_t OUT_SECW11 = 12040;
constexpr std::uint16_t OUT_SECW12 = 12041;
constexpr std::uint16_t OUT_SECW13 = 12042;
constexpr std::uint16_t OUT_SECW14 = 12043;
constexpr std::uint16_t OUT_SECW15 = 12044;
constexpr std::uint16_t OUT_SECW16 = 12045;
constexpr std::uint16_t OUT_ACTW2 = 12046;
constexpr std::uint16_t OUT_DAY_AREA = 12047;
constexpr std::uint16_t OUT_TOT_AREA = 12048;
constexpr std::uint16_t OUT_DAY_VOL = 12049;
constexpr std::uint16_t OUT_TOT_VOL = 12050;
constexpr std::uint16_t OUT_DAY_DIST = 12051;
constexpr std::uint16_t OUT_TOT_DIST = 12052;
constexpr std::uint16_t OUT_DAY_TIME = 12053;
constexpr std::uint16_t OUT_TOT_TIME = 12054;
constexpr std::uint16_t OUT_TANK3 = 12055;
constexpr std::uint16_t OUT_REMAIN_HA2 = 12056;
constexpr std::uint16_t OUT_REMAIN_KM2 = 12057;
constexpr std::uint16_t OUT_TANK2 = 12058;
constexpr std::uint16_t OUT_TANK_SIZE = 12059;
constexpr std::uint16_t OUT_NOZ_PRESS = 12060;
constexpr std::uint16_t OUT_NOZ_RATE = 12061;
constexpr std::uint16_t OUT_NOZ_DROPLET = 12062;
constexpr std::uint16_t OUT_NOZ_RATE2 = 12063;
constexpr std::uint16_t OUT_NOZ_DROPLET2 = 12064;
constexpr std::uint16_t OUT_DIAG_OUTNUM1 = 12065;
constexpr std::uint16_t OUT_DIAG_OUTNUM2 = 12066;
constexpr std::uint16_t OUT_DIAG_OUTNUM3 = 12067;
constexpr std::uint16_t OUT_DIAG_OUTNUM4 = 12068;
constexpr std::uint16_t OUT_DIAG_OUTNUM5 = 12069;
constexpr std::uint16_t OUT_DIAG_OUTNUM6 = 12070;
constexpr std::uint16_t OUT_DIAG_OUTNUM7 = 12071;
constexpr std::uint16_t OUT_DIAG_OUTNUM8 = 12072;
constexpr std::uint16_t OUT_DIAG_OUTNUM9 = 12073;
constexpr std::uint16_t OUT_DIAG_OUTNUM10 = 12074;
constexpr std::uint16_t OUT_DIAG_OUTNUM11 = 12075;
constexpr std::uint16_t OUT_DIAG_OUTNUM12 = 12076;
constexpr std::uint16_t OUT_DIAG_OUTNUM13 = 12077;
constexpr std::uint16_t OUT_DIAG_OUTNUM14 = 12078;
constexpr std::uint16_t OUT_DIAG_OUTNUM15 = 12079;
constexpr std::uint16_t OUT_DIAG_OUTNUM16 = 12080;
constexpr std::uint16_t OUT_DIAG_OUTNUM17 = 12081;
constexpr std::uint16_t OUT_DIAG_OUTNUM18 = 12082;
constexpr std::uint16_t OUT_DIAG_OUTNUM19 = 12083;
constexpr std::uint16_t OUT_DIAG_OUTNUM20 = 12084;
constexpr std::uint16_t OUT_DIAG_OUTNUM21 = 12085;
constexpr std::uint16_t OUT_DIAG_OUTNUM22 = 12086;
constexpr std::uint16_t OUT_DIAG_OUTNUM23 = 12087;
constexpr std::uint16_t OUT_DIAG_OUTNUM24 = 12088;
constexpr std::uint16_t OUT_DIAG_OUTNUM25 = 12089;
constexpr std::uint16_t OUT_DIAG_OUTNUM26 = 12090;
constexpr std::uint16_t OUT_DIAG_OUTNUM27 = 12091;
constexpr std::uint16_t OUT_DIAG_OUTNUM28 = 12092;
constexpr std::uint16_t OUT_DIAG_OUTNUM29 = 12093;
constexpr std::uint16_t OUT_DIAG_OUTNUM30 = 12094;
constexpr std::uint16_t OUT_DIAG_OUTNUM31 = 12095;
constexpr std::uint16_t OUT_DIAG_OUTNUM32 = 12096;
constexpr std::uint16_t OUT_D_IN1 = 12097;
constexpr std::uint16_t OUT_D_IN2 = 12098;
constexpr std::uint16_t OUT_D_FLOWHZ = 12099;
constexpr std::uint16_t OUT_D_FLOWTOT = 12100;
constexpr std::uint16_t OUT_D_WHEELHZ = 12101;
constexpr std::uint16_t OUT_D_WHEELTOT = 12102;
constexpr std::uint16_t OUT_D_AIN0 = 12103;
constexpr std::uint16_t OUT_D_AIN1 = 12104;
constexpr std::uint16_t OUT_D_AIN2 = 12105;
constexpr std::uint16_t OUT_D_AIN3 = 12106;
constexpr std::uint16_t OUT_D_PMEAS = 12107;
constexpr std::uint16_t OUT_D_PTHEORY = 12108;
constexpr std::uint16_t OUT_D_ISEC = 12109;
constexpr std::uint16_t OUT_D_IDRV = 12110;
constexpr std::uint16_t OUT_D_AOGSEC = 12111;
constexpr std::uint16_t OUT_SECSUM = 12112;
constexpr std::uint16_t OUT_PRESS2 = 12113;
constexpr std::uint16_t OUT_PTHEORY2 = 12114;
constexpr std::uint16_t OUT_PVOLT = 12115;
constexpr std::uint16_t OUT_SPEED2 = 12116;
constexpr std::uint16_t OUT_WCAL_RES = 12117;
constexpr std::uint16_t OUT_FLOW2 = 12118;
constexpr std::uint16_t OUT_FCAL_PULSES = 12119;
constexpr std::uint16_t OUT_FCAL_L = 12127;
constexpr std::uint16_t OUT_FCAL_PPL = 12130;
constexpr std::uint16_t OUT_AOG_SECBITS = 12540;
constexpr std::uint16_t OUT_AOG_SPEED = 12543;
constexpr std::uint16_t OUT_DIAG_SECBITS = 12557;
constexpr std::uint16_t OUT_DIAG_PWM = 12560;
constexpr std::uint16_t OUT_DIAG_POS = 12564;
constexpr std::uint16_t OUT_DIAG_FLOWHZ = 12567;
constexpr std::uint16_t OUT_DIAG_WHEELHZ = 12570;
constexpr std::uint16_t OS_HNAME1 = 12577;
constexpr std::uint16_t OS_HST1 = 12578;
constexpr std::uint16_t OS_HNAME2 = 12579;
constexpr std::uint16_t OS_HST2 = 12580;
constexpr std::uint16_t OS_HNAME3 = 12581;
constexpr std::uint16_t OS_HST3 = 12582;
constexpr std::uint16_t OS_HNAME4 = 12583;
constexpr std::uint16_t OS_HST4 = 12584;
constexpr std::uint16_t OS_HNAME5 = 12585;
constexpr std::uint16_t OS_HST5 = 12586;
constexpr std::uint16_t OS_HNAME6 = 12587;
constexpr std::uint16_t OS_HST6 = 12588;
constexpr std::uint16_t OS_HNAME7 = 12589;
constexpr std::uint16_t OS_HST7 = 12590;
constexpr std::uint16_t OS_HNAME8 = 12591;
constexpr std::uint16_t OS_HST8 = 12592;
constexpr std::uint16_t OS_HNAME9 = 12593;
constexpr std::uint16_t OS_HST9 = 12594;
constexpr std::uint16_t OS_HMSG = 12595;
constexpr std::uint16_t RECT_SEC1 = 14012;
constexpr std::uint16_t RECT_SEC2 = 14013;
constexpr std::uint16_t RECT_SEC3 = 14014;
constexpr std::uint16_t RECT_SEC4 = 14015;
constexpr std::uint16_t RECT_SEC5 = 14016;
constexpr std::uint16_t RECT_SEC6 = 14017;
constexpr std::uint16_t RECT_SEC7 = 14018;
constexpr std::uint16_t RECT_SEC8 = 14019;
constexpr std::uint16_t RECT_SEC9 = 14020;
constexpr std::uint16_t RECT_SEC10 = 14021;
constexpr std::uint16_t RECT_SEC11 = 14022;
constexpr std::uint16_t RECT_SEC12 = 14023;
constexpr std::uint16_t RECT_SEC13 = 14024;
constexpr std::uint16_t RECT_SEC14 = 14025;
constexpr std::uint16_t RECT_SEC15 = 14026;
constexpr std::uint16_t RECT_SEC16 = 14027;
constexpr std::uint16_t RECT_NOZRNG1 = 14069;
constexpr std::uint16_t RECT_NOZACT1 = 14070;
constexpr std::uint16_t RECT_NOZRNG2 = 14071;
constexpr std::uint16_t RECT_NOZACT2 = 14072;
constexpr std::uint16_t RECT_NOZRNG3 = 14073;
constexpr std::uint16_t RECT_NOZACT3 = 14074;
constexpr std::uint16_t RECT_NOZRNG4 = 14075;
constexpr std::uint16_t RECT_NOZACT4 = 14076;
constexpr std::uint16_t RECT_NOZRNG5 = 14077;
constexpr std::uint16_t RECT_NOZACT5 = 14078;
constexpr std::uint16_t RECT_NOZRNG6 = 14079;
constexpr std::uint16_t RECT_NOZACT6 = 14080;
constexpr std::uint16_t RECT_NOZRNG7 = 14081;
constexpr std::uint16_t RECT_NOZACT7 = 14082;
constexpr std::uint16_t RECT_NOZRNG8 = 14083;
constexpr std::uint16_t RECT_NOZACT8 = 14084;
constexpr std::uint16_t RECT_NOZRNG9 = 14085;
constexpr std::uint16_t RECT_NOZACT9 = 14086;
constexpr std::uint16_t RECT_NOZRNG10 = 14087;
constexpr std::uint16_t RECT_NOZACT10 = 14088;
constexpr std::uint16_t RECT_NOZRNG11 = 14089;
constexpr std::uint16_t RECT_NOZACT11 = 14090;
constexpr std::uint16_t RECT_NOZRNG12 = 14091;
constexpr std::uint16_t RECT_NOZACT12 = 14092;
constexpr std::uint16_t RECT_NOZRNG13 = 14093;
constexpr std::uint16_t RECT_NOZACT13 = 14094;
constexpr std::uint16_t RECT_NOZRNG14 = 14095;
constexpr std::uint16_t RECT_NOZACT14 = 14096;
constexpr std::uint16_t RECT_NOZRNG15 = 14097;
constexpr std::uint16_t RECT_NOZACT15 = 14098;
constexpr std::uint16_t RECT_OUT1 = 14107;
constexpr std::uint16_t RECT_OUT2 = 14108;
constexpr std::uint16_t RECT_OUT3 = 14109;
constexpr std::uint16_t RECT_OUT4 = 14110;
constexpr std::uint16_t RECT_OUT5 = 14111;
constexpr std::uint16_t RECT_OUT6 = 14112;
constexpr std::uint16_t RECT_OUT7 = 14113;
constexpr std::uint16_t RECT_OUT8 = 14114;
constexpr std::uint16_t RECT_OUT9 = 14115;
constexpr std::uint16_t RECT_OUT10 = 14116;
constexpr std::uint16_t RECT_OUT11 = 14117;
constexpr std::uint16_t RECT_OUT12 = 14118;
constexpr std::uint16_t RECT_OUT13 = 14119;
constexpr std::uint16_t RECT_OUT14 = 14120;
constexpr std::uint16_t RECT_OUT15 = 14121;
constexpr std::uint16_t RECT_OUT16 = 14122;
constexpr std::uint16_t RECT_OUT17 = 14123;
constexpr std::uint16_t RECT_OUT18 = 14124;
constexpr std::uint16_t RECT_OUT19 = 14125;
constexpr std::uint16_t RECT_OUT20 = 14126;
constexpr std::uint16_t RECT_OUT21 = 14127;
constexpr std::uint16_t RECT_OUT22 = 14128;
constexpr std::uint16_t RECT_OUT23 = 14129;
constexpr std::uint16_t RECT_OUT24 = 14130;
constexpr std::uint16_t RECT_OUT25 = 14131;
constexpr std::uint16_t RECT_OUT26 = 14132;
constexpr std::uint16_t RECT_OUT27 = 14133;
constexpr std::uint16_t RECT_OUT28 = 14134;
constexpr std::uint16_t RECT_OUT29 = 14135;
constexpr std::uint16_t RECT_OUT30 = 14136;
constexpr std::uint16_t RECT_OUT31 = 14137;
constexpr std::uint16_t RECT_OUT32 = 14138;
constexpr std::uint16_t BAR_TANK = 18000;
constexpr std::uint16_t BAR_TANK2 = 18001;
constexpr std::uint16_t F_SMALL = 23000;
constexpr std::uint16_t F_LABEL = 23001;
constexpr std::uint16_t F_LABEL_W = 23002;
constexpr std::uint16_t F_VALUE = 23003;
constexpr std::uint16_t F_BIG = 23004;
constexpr std::uint16_t F_HUGE = 23005;
constexpr std::uint16_t F_TITLE = 23006;
constexpr std::uint16_t F_INPUT = 23007;
constexpr std::uint16_t F_INPUT_S = 23008;
constexpr std::uint16_t F_RED = 23009;
constexpr std::uint16_t F_VALUE_N = 23010;
constexpr std::uint16_t F_SMALL_W = 23011;
constexpr std::uint16_t L_BLACK = 24000;
constexpr std::uint16_t L_NAVY2 = 24001;
constexpr std::uint16_t L_BLACK2 = 24002;
constexpr std::uint16_t L_THICK = 24003;
constexpr std::uint16_t FL_WHITE = 25000;
constexpr std::uint16_t FL_NAVY = 25001;
constexpr std::uint16_t FL_SILVER = 25002;
constexpr std::uint16_t FL_BLACK = 25003;
constexpr std::uint16_t FL_NONE = 25004;
constexpr std::uint16_t FL_SEC1 = 25010;
constexpr std::uint16_t FL_SEC2 = 25011;
constexpr std::uint16_t FL_SEC3 = 25012;
constexpr std::uint16_t FL_SEC4 = 25013;
constexpr std::uint16_t FL_SEC5 = 25014;
constexpr std::uint16_t FL_SEC6 = 25015;
constexpr std::uint16_t FL_SEC7 = 25016;
constexpr std::uint16_t FL_SEC8 = 25017;
constexpr std::uint16_t FL_SEC9 = 25018;
constexpr std::uint16_t FL_SEC10 = 25019;
constexpr std::uint16_t FL_SEC11 = 25020;
constexpr std::uint16_t FL_SEC12 = 25021;
constexpr std::uint16_t FL_SEC13 = 25022;
constexpr std::uint16_t FL_SEC14 = 25023;
constexpr std::uint16_t FL_SEC15 = 25024;
constexpr std::uint16_t FL_SEC16 = 25025;
constexpr std::uint16_t FL_NOZ1 = 25050;
constexpr std::uint16_t FL_NOZ2 = 25051;
constexpr std::uint16_t FL_NOZ3 = 25052;
constexpr std::uint16_t FL_NOZ4 = 25053;
constexpr std::uint16_t FL_NOZ5 = 25054;
constexpr std::uint16_t FL_NOZ6 = 25055;
constexpr std::uint16_t FL_NOZ7 = 25056;
constexpr std::uint16_t FL_NOZ8 = 25057;
constexpr std::uint16_t FL_NOZ9 = 25058;
constexpr std::uint16_t FL_NOZ10 = 25059;
constexpr std::uint16_t FL_NOZ11 = 25060;
constexpr std::uint16_t FL_NOZ12 = 25061;
constexpr std::uint16_t FL_NOZ13 = 25062;
constexpr std::uint16_t FL_NOZ14 = 25063;
constexpr std::uint16_t FL_NOZ15 = 25064;
constexpr std::uint16_t FL_NCHIP1 = 25070;
constexpr std::uint16_t FL_NCHIP2 = 25071;
constexpr std::uint16_t FL_NCHIP3 = 25072;
constexpr std::uint16_t FL_NCHIP4 = 25073;
constexpr std::uint16_t FL_NU1 = 25074;
constexpr std::uint16_t FL_NU2 = 25075;
constexpr std::uint16_t FL_NU3 = 25076;
constexpr std::uint16_t FL_NU4 = 25077;
constexpr std::uint16_t FL_NOZ_MARK = 25078;
constexpr std::uint16_t FL_HROW1 = 25090;
constexpr std::uint16_t FL_HROW2 = 25091;
constexpr std::uint16_t FL_HROW3 = 25092;
constexpr std::uint16_t FL_HROW4 = 25093;
constexpr std::uint16_t FL_HROW5 = 25094;
constexpr std::uint16_t FL_HROW6 = 25095;
constexpr std::uint16_t FL_HROW7 = 25096;
constexpr std::uint16_t FL_HROW8 = 25097;
constexpr std::uint16_t FL_HROW9 = 25098;
constexpr std::uint16_t FL_OUT1 = 25100;
constexpr std::uint16_t FL_OUT2 = 25101;
constexpr std::uint16_t FL_OUT3 = 25102;
constexpr std::uint16_t FL_OUT4 = 25103;
constexpr std::uint16_t FL_OUT5 = 25104;
constexpr std::uint16_t FL_OUT6 = 25105;
constexpr std::uint16_t FL_OUT7 = 25106;
constexpr std::uint16_t FL_OUT8 = 25107;
constexpr std::uint16_t FL_OUT9 = 25108;
constexpr std::uint16_t FL_OUT10 = 25109;
constexpr std::uint16_t FL_OUT11 = 25110;
constexpr std::uint16_t FL_OUT12 = 25111;
constexpr std::uint16_t FL_OUT13 = 25112;
constexpr std::uint16_t FL_OUT14 = 25113;
constexpr std::uint16_t FL_OUT15 = 25114;
constexpr std::uint16_t FL_OUT16 = 25115;
constexpr std::uint16_t FL_OUT17 = 25116;
constexpr std::uint16_t FL_OUT18 = 25117;
constexpr std::uint16_t FL_OUT19 = 25118;
constexpr std::uint16_t FL_OUT20 = 25119;
constexpr std::uint16_t FL_OUT21 = 25120;
constexpr std::uint16_t FL_OUT22 = 25121;
constexpr std::uint16_t FL_OUT23 = 25122;
constexpr std::uint16_t FL_OUT24 = 25123;
constexpr std::uint16_t FL_OUT25 = 25124;
constexpr std::uint16_t FL_OUT26 = 25125;
constexpr std::uint16_t FL_OUT27 = 25126;
constexpr std::uint16_t FL_OUT28 = 25127;
constexpr std::uint16_t FL_OUT29 = 25128;
constexpr std::uint16_t FL_OUT30 = 25129;
constexpr std::uint16_t FL_OUT31 = 25130;
constexpr std::uint16_t FL_OUT32 = 25131;
constexpr std::uint16_t OP_K_MASTER = 27000;
constexpr std::uint16_t OP_K_MODE = 27001;
constexpr std::uint16_t OP_K_EDGE_L = 27002;
constexpr std::uint16_t OP_K_EDGE_R = 27003;
constexpr std::uint16_t OP_MODE = 27010;
constexpr std::uint16_t OP_RATESRC = 27011;
constexpr std::uint16_t OP_SPDSRC = 27012;
constexpr std::uint16_t OP_VALVE = 27013;
constexpr std::uint16_t OP_SECAUTO = 27014;
constexpr std::uint16_t OP_ALARM = 27015;
constexpr std::uint16_t OP_SIM = 27016;
constexpr std::uint16_t OP_MSG = 27018;
constexpr std::uint16_t OP_PSRC = 27019;
constexpr std::uint16_t OP_SECMODE = 27020;
constexpr std::uint16_t OP_SECAUTO_TXT = 27021;
constexpr std::uint16_t OP_NOZ_ACTIVE = 27023;
constexpr std::uint16_t OP_NOZ_MODE = 27024;
constexpr std::uint16_t OP_SECSUM_OK = 27030;
constexpr std::uint16_t OP_WCAL_STATE = 27031;
constexpr std::uint16_t OP_FCAL_STATE = 27032;
constexpr std::uint16_t OP_TC_STATE = 27033;
constexpr std::uint16_t OP_DIAG_MAIN = 27034;
constexpr std::uint16_t OP_DIAG_DIR = 27035;
constexpr std::uint16_t OP_AOG_STATE = 27036;
constexpr std::uint16_t OP_ALARM_TEXT = 27040;
constexpr std::uint16_t OP_D_EN = 27063;
constexpr std::uint16_t OP_D_IO = 27064;
constexpr std::uint16_t OP_D_AOG = 27065;
constexpr std::uint16_t OP_NOZROW1 = 27070;
constexpr std::uint16_t OP_NOZROW2 = 27071;
constexpr std::uint16_t OP_NOZROW3 = 27072;
constexpr std::uint16_t OP_NOZROW4 = 27073;
constexpr std::uint16_t OP_NOZROW5 = 27074;
constexpr std::uint16_t OP_NOZROW6 = 27075;
constexpr std::uint16_t OP_NOZROW7 = 27076;
constexpr std::uint16_t OP_NOZROW8 = 27077;
constexpr std::uint16_t OP_NOZROW9 = 27078;
constexpr std::uint16_t OP_NOZROW10 = 27079;
constexpr std::uint16_t OP_NOZROW11 = 27080;
constexpr std::uint16_t OP_NOZROW12 = 27081;
constexpr std::uint16_t OP_NOZROW13 = 27082;
constexpr std::uint16_t OP_NOZROW14 = 27083;
constexpr std::uint16_t OP_NOZROW15 = 27084;
constexpr std::uint16_t OP_K_NOZZLES = 27100;
constexpr std::uint16_t OP_K_DROP_PLUS = 27101;
constexpr std::uint16_t OP_K_DROP_MINUS = 27102;
constexpr std::uint16_t OP_K_LIGHT = 27103;
constexpr std::uint16_t OP_K_PAGE = 27104;
constexpr std::uint16_t OP_K_SLOT1 = 27105;
constexpr std::uint16_t OP_K_SLOT2 = 27106;
constexpr std::uint16_t OP_K_SLOT3 = 27107;
constexpr std::uint16_t OP_K_SLOT4 = 27108;
constexpr std::uint16_t OP_MACHINE = 27109;
constexpr std::uint16_t OP_EDGE_L = 27110;
constexpr std::uint16_t OP_EDGE_R = 27111;
constexpr std::uint16_t OP_NU_ISO1 = 27112;
constexpr std::uint16_t OP_NU_ISO2 = 27113;
constexpr std::uint16_t OP_NU_ISO3 = 27114;
constexpr std::uint16_t OP_NU_ISO4 = 27115;
constexpr std::uint16_t OP_NOZ_ACTIVE2 = 27116;
constexpr std::uint16_t OP_K_HYD = 27300;
constexpr std::uint16_t OP_K_HY1 = 27301;
constexpr std::uint16_t OP_K_HY2 = 27302;
constexpr std::uint16_t OP_K_HY3 = 27303;
constexpr std::uint16_t OP_K_HY4 = 27304;
constexpr std::uint16_t OP_K_HY5 = 27305;
constexpr std::uint16_t OP_K_HY6 = 27306;
constexpr std::uint16_t OP_K_HY7 = 27307;
constexpr std::uint16_t OP_K_HY8 = 27308;
constexpr std::uint16_t OP_K_HPAGE = 27309;
constexpr std::uint16_t OP_HT1 = 27320;
constexpr std::uint16_t OP_HT2 = 27321;
constexpr std::uint16_t OP_HT3 = 27322;
constexpr std::uint16_t OP_HT4 = 27323;
constexpr std::uint16_t OP_HT5 = 27324;
constexpr std::uint16_t OP_HREAR = 27330;
constexpr std::uint16_t OP_WORK = 27340;
constexpr std::uint16_t OP_K_GREASE = 27341;
constexpr std::uint16_t AUX_MASTER = 29000;
constexpr std::uint16_t AUX_RATE_PLUS = 29001;
constexpr std::uint16_t AUX_RATE_MINUS = 29002;
constexpr std::uint16_t AUX_L_CLOSE = 29003;
constexpr std::uint16_t AUX_L_OPEN = 29004;
constexpr std::uint16_t AUX_R_OPEN = 29005;
constexpr std::uint16_t AUX_R_CLOSE = 29006;
constexpr std::uint16_t AUX_SEC_AUTO = 29007;
constexpr std::uint16_t AUX_SEC_ALL = 29008;
constexpr std::uint16_t AUX_EDGE_L = 29009;
constexpr std::uint16_t AUX_EDGE_R = 29010;
constexpr std::uint16_t AUX_MODE = 29011;
constexpr std::uint16_t AUX_ACK = 29012;
constexpr std::uint16_t AUX_SEC1 = 29013;
constexpr std::uint16_t AUX_SEC2 = 29014;
constexpr std::uint16_t AUX_SEC3 = 29015;
constexpr std::uint16_t AUX_SEC4 = 29016;
constexpr std::uint16_t AUX_SEC5 = 29017;
constexpr std::uint16_t AUX_SEC6 = 29018;
constexpr std::uint16_t AUX_SEC7 = 29019;
constexpr std::uint16_t AUX_SEC8 = 29020;
constexpr std::uint16_t AUX_SEC9 = 29021;
constexpr std::uint16_t AUX_SEC10 = 29022;
constexpr std::uint16_t AUX_SEC11 = 29023;
constexpr std::uint16_t AUX_SEC12 = 29024;
constexpr std::uint16_t AUX_SEC13 = 29025;
constexpr std::uint16_t AUX_SEC14 = 29026;
constexpr std::uint16_t AUX_SEC15 = 29027;
constexpr std::uint16_t AUX_SEC16 = 29028;
constexpr std::uint16_t AUX_RATE_RESET = 29029;
constexpr std::uint16_t AUX_NOZ_AUTO = 29030;
constexpr std::uint16_t AUX_LIGHT = 29031;
constexpr std::uint16_t AUX_DROP_PLUS = 29032;
constexpr std::uint16_t AUX_DROP_MINUS = 29033;
constexpr std::uint16_t AUX_HYD_LIFT_UP = 29034;
constexpr std::uint16_t AUX_HYD_LIFT_DOWN = 29035;
constexpr std::uint16_t AUX_HYD_TILT_LEFT = 29036;
constexpr std::uint16_t AUX_HYD_TILT_RIGHT = 29037;
constexpr std::uint16_t AUX_HYD_WINGL_UP = 29038;
constexpr std::uint16_t AUX_HYD_WINGL_DOWN = 29039;
constexpr std::uint16_t AUX_HYD_WINGR_UP = 29040;
constexpr std::uint16_t AUX_HYD_WINGR_DOWN = 29041;
constexpr std::uint16_t AUX_HYD_LOCK = 29042;
constexpr std::uint16_t AUX_HYD_UNLOCK = 29043;
constexpr std::uint16_t AUX_HYD_DRAWBAR_LEFT = 29044;
constexpr std::uint16_t AUX_HYD_DRAWBAR_RIGHT = 29045;
constexpr std::uint16_t AUX_HYD_AUX1_A = 29046;
constexpr std::uint16_t AUX_HYD_AUX1_B = 29047;
constexpr std::uint16_t AUX_HYD_AUX2_A = 29048;
constexpr std::uint16_t AUX_HYD_AUX2_B = 29049;
constexpr std::uint16_t AUX_HYD_FOLD1_OPEN = 29050;
constexpr std::uint16_t AUX_HYD_FOLD1_CLOSE = 29051;
constexpr std::uint16_t AUX_HYD_FOLD2_OPEN = 29052;
constexpr std::uint16_t AUX_HYD_FOLD2_CLOSE = 29053;
constexpr std::uint16_t AUX_HYD_FOLD3_OPEN = 29054;
constexpr std::uint16_t AUX_HYD_FOLD3_CLOSE = 29055;
constexpr std::uint16_t AUX_HYD_FOLD4_OPEN = 29056;
constexpr std::uint16_t AUX_HYD_FOLD4_CLOSE = 29057;
constexpr std::uint16_t AUX_HYD_FOLD_OPEN = 29058;
constexpr std::uint16_t AUX_HYD_FOLD_CLOSE = 29059;
constexpr std::uint16_t PIC_B_ALARM = 30000;
constexpr std::uint16_t PIC_B_AUTO = 30001;
constexpr std::uint16_t PIC_B_HOLD = 30002;
constexpr std::uint16_t PIC_B_MANUAL = 30003;
constexpr std::uint16_t PIC_B_OK = 30004;
constexpr std::uint16_t PIC_B_P1 = 30005;
constexpr std::uint16_t PIC_B_P2 = 30006;
constexpr std::uint16_t PIC_B_P3 = 30007;
constexpr std::uint16_t PIC_B_SEC_AUTO = 30008;
constexpr std::uint16_t PIC_B_SEC_MANUAL = 30009;
constexpr std::uint16_t PIC_B_SIM = 30010;
constexpr std::uint16_t PIC_B_SRC_GPS = 30011;
constexpr std::uint16_t PIC_B_SRC_NONE = 30012;
constexpr std::uint16_t PIC_B_SRC_SIM = 30013;
constexpr std::uint16_t PIC_B_SRC_TRACTOR = 30014;
constexpr std::uint16_t PIC_B_SRC_WHEEL = 30015;
constexpr std::uint16_t PIC_B_TC = 30016;
constexpr std::uint16_t PIC_B_VALVE_CLOSED = 30017;
constexpr std::uint16_t PIC_B_VALVE_OPEN = 30018;
constexpr std::uint16_t PIC_B_WARNING = 30019;
constexpr std::uint16_t PIC_AL_ALARM = 30020;
constexpr std::uint16_t PIC_IC_RATE = 30021;
constexpr std::uint16_t PIC_IC_SPEED = 30022;
constexpr std::uint16_t PIC_IC_FLOW = 30023;
constexpr std::uint16_t PIC_M_DROP = 30024;
constexpr std::uint16_t PIC_B_MENU_RATE_64 = 30600;
constexpr std::uint16_t PIC_B_MENU_MACHINE_64 = 30601;
constexpr std::uint16_t PIC_B_MENU_NOZZLES_64 = 30602;
constexpr std::uint16_t PIC_B_MENU_REGULATOR_64 = 30603;
constexpr std::uint16_t PIC_B_SOFTKEY_CALIB_64 = 30604;
constexpr std::uint16_t PIC_B_SOFTKEY_SWITCH_64 = 30605;
constexpr std::uint16_t PIC_B_SOFTKEY_TC_64 = 30606;
constexpr std::uint16_t PIC_B_MENU_DIAGNOSE_64 = 30607;
constexpr std::uint16_t PIC_B_MENU_WIDTHS_64 = 30608;
constexpr std::uint16_t PIC_B_MAIN_PRESSURE_64 = 30609;
constexpr std::uint16_t PIC_B_MAIN_SPEED_64 = 30610;
constexpr std::uint16_t PIC_B_MENU_FLOW_64 = 30611;
constexpr std::uint16_t PIC_B_MENU_EDGE_64 = 30612;
constexpr std::uint16_t PIC_B_SOFTKEY_GEOM_64 = 30613;
constexpr std::uint16_t PIC_B_MENU_OFFSETS_64 = 30614;
constexpr std::uint16_t PIC_B_MENU_AOG_64 = 30615;
constexpr std::uint16_t PIC_B_MENU_DIAG_64 = 30616;
constexpr std::uint16_t PIC_M_SP_FRONT = 30700;
constexpr std::uint16_t PIC_M_SP_REAR = 30701;
constexpr std::uint16_t PIC_M_MOUNTED = 30702;
constexpr std::uint16_t PIC_M_TRAILED = 30703;
constexpr std::uint16_t PIC_EDGE_L_ON = 30704;
constexpr std::uint16_t PIC_EDGE_L_OFF = 30705;
constexpr std::uint16_t PIC_EDGE_R_ON = 30706;
constexpr std::uint16_t PIC_EDGE_R_OFF = 30707;
constexpr std::uint16_t PIC_HT_OUTER_L_IDLE = 30708;
constexpr std::uint16_t PIC_HT_OUTER_L_OPEN = 30709;
constexpr std::uint16_t PIC_HT_OUTER_L_MOVING = 30710;
constexpr std::uint16_t PIC_HT_INNER_L_IDLE = 30711;
constexpr std::uint16_t PIC_HT_INNER_L_OPEN = 30712;
constexpr std::uint16_t PIC_HT_INNER_L_MOVING = 30713;
constexpr std::uint16_t PIC_HT_CENTRE_IDLE = 30714;
constexpr std::uint16_t PIC_HT_INNER_R_IDLE = 30715;
constexpr std::uint16_t PIC_HT_INNER_R_OPEN = 30716;
constexpr std::uint16_t PIC_HT_INNER_R_MOVING = 30717;
constexpr std::uint16_t PIC_HT_OUTER_R_IDLE = 30718;
constexpr std::uint16_t PIC_HT_OUTER_R_OPEN = 30719;
constexpr std::uint16_t PIC_HT_OUTER_R_MOVING = 30720;
constexpr std::uint16_t PIC_HR_IDLE = 30721;
constexpr std::uint16_t PIC_HR_LIFT_UP = 30722;
constexpr std::uint16_t PIC_HR_LIFT_DOWN = 30723;
constexpr std::uint16_t PIC_HR_TILT_L = 30724;
constexpr std::uint16_t PIC_HR_TILT_R = 30725;
constexpr std::uint16_t PIC_HR_WINGL_UP = 30726;
constexpr std::uint16_t PIC_HR_WINGL_DOWN = 30727;
constexpr std::uint16_t PIC_HR_WINGR_UP = 30728;
constexpr std::uint16_t PIC_HR_WINGR_DOWN = 30729;
constexpr std::uint16_t PIC_HARROW_LEFT = 30730;
constexpr std::uint16_t PIC_HARROW_RIGHT = 30731;
constexpr std::uint16_t PIC_WORK_ON = 30790;
constexpr std::uint16_t PIC_WORK_OFF = 30791;
constexpr std::uint16_t KPIC_SK_MASTER_ON = 31000;
constexpr std::uint16_t KPIC_SK_MASTER_OFF = 31001;
constexpr std::uint16_t KPIC_SK_AUTO = 31002;
constexpr std::uint16_t KPIC_SK_MANUAL = 31003;
constexpr std::uint16_t KPIC_SK_EDGE_L_ON = 31004;
constexpr std::uint16_t KPIC_SK_EDGE_L_OFF = 31005;
constexpr std::uint16_t KPIC_SK_EDGE_R_ON = 31006;
constexpr std::uint16_t KPIC_SK_EDGE_R_OFF = 31007;
constexpr std::uint16_t KPIC_SK_PLUS = 31008;
constexpr std::uint16_t KPIC_SK_MINUS = 31009;
constexpr std::uint16_t KPIC_SK_SECTIONS = 31010;
constexpr std::uint16_t KPIC_SK_PRESET = 31011;
constexpr std::uint16_t KPIC_SK_INFO = 31012;
constexpr std::uint16_t KPIC_SK_MENU = 31013;
constexpr std::uint16_t KPIC_SK_BACK = 31014;
constexpr std::uint16_t KPIC_SK_SEC_ALL = 31015;
constexpr std::uint16_t KPIC_SK_SEC_AUTO = 31016;
constexpr std::uint16_t KPIC_SK_SEC_1 = 31017;
constexpr std::uint16_t KPIC_SK_SEC_2 = 31018;
constexpr std::uint16_t KPIC_SK_SEC_3 = 31019;
constexpr std::uint16_t KPIC_SK_SEC_4 = 31020;
constexpr std::uint16_t KPIC_SK_SEC_5 = 31021;
constexpr std::uint16_t KPIC_SK_SEC_6 = 31022;
constexpr std::uint16_t KPIC_SK_SEC_7 = 31023;
constexpr std::uint16_t KPIC_SK_SEC_8 = 31024;
constexpr std::uint16_t KPIC_SK_SEC_9 = 31025;
constexpr std::uint16_t KPIC_SK_SEC_10 = 31026;
constexpr std::uint16_t KPIC_SK_SEC_11 = 31027;
constexpr std::uint16_t KPIC_SK_SEC_12 = 31028;
constexpr std::uint16_t KPIC_SK_SEC_13 = 31029;
constexpr std::uint16_t KPIC_SK_SEC_14 = 31030;
constexpr std::uint16_t KPIC_SK_SEC_15 = 31031;
constexpr std::uint16_t KPIC_SK_SEC_16 = 31032;
constexpr std::uint16_t KPIC_SK_RESET = 31033;
constexpr std::uint16_t KPIC_SK_TANK = 31034;
constexpr std::uint16_t KPIC_SK_EQUAL = 31035;
constexpr std::uint16_t KPIC_SK_TANK_FULL = 31036;
constexpr std::uint16_t KPIC_SK_TANK_EMPTY = 31037;
constexpr std::uint16_t KPIC_SK_START = 31038;
constexpr std::uint16_t KPIC_SK_STOP = 31039;
constexpr std::uint16_t KPIC_SK_SAVE = 31040;
constexpr std::uint16_t KPIC_SK_CANCEL = 31041;
constexpr std::uint16_t KPIC_SK_ACK = 31042;
constexpr std::uint16_t KPIC_SK_L_CLOSE = 31043;
constexpr std::uint16_t KPIC_SK_L_OPEN = 31044;
constexpr std::uint16_t KPIC_SK_R_CLOSE = 31045;
constexpr std::uint16_t KPIC_SK_R_OPEN = 31046;
constexpr std::uint16_t KPIC_SK_ZERO = 31047;
constexpr std::uint16_t KPIC_SK_RATE_RESET = 31048;
constexpr std::uint16_t KPIC_SK_NOZZLES = 31049;
constexpr std::uint16_t KPIC_SK_DROP_PLUS = 31050;
constexpr std::uint16_t KPIC_SK_DROP_MINUS = 31051;
constexpr std::uint16_t KPIC_SK_LIGHT_ON = 31052;
constexpr std::uint16_t KPIC_SK_LIGHT_OFF = 31053;
constexpr std::uint16_t KPIC_SK_PAGE_1 = 31054;
constexpr std::uint16_t KPIC_SK_PAGE_2 = 31055;
constexpr std::uint16_t KPIC_SK_PAGE_3 = 31056;
constexpr std::uint16_t KPIC_SK_DIAGRAM = 31057;
constexpr std::uint16_t KPIC_SK_NOZ_SET = 31058;
constexpr std::uint16_t KPIC_SK_COMBOS = 31059;
constexpr std::uint16_t KPIC_SK_NOZ_1 = 31060;
constexpr std::uint16_t KPIC_SK_NOZ_2 = 31061;
constexpr std::uint16_t KPIC_SK_NOZ_3 = 31062;
constexpr std::uint16_t KPIC_SK_NOZ_4 = 31063;
constexpr std::uint16_t KPIC_SK_NOZ_AUTO = 31064;
constexpr std::uint16_t KPIC_MENU_MENU_RATE = 31065;
constexpr std::uint16_t KPIC_MENU_MENU_MACHINE = 31066;
constexpr std::uint16_t KPIC_MENU_MENU_NOZZLES = 31067;
constexpr std::uint16_t KPIC_MENU_MENU_REGULATOR = 31068;
constexpr std::uint16_t KPIC_SOFTKEYS_SOFTKEY_CALIB = 31069;
constexpr std::uint16_t KPIC_SOFTKEYS_SOFTKEY_SWITCH = 31070;
constexpr std::uint16_t KPIC_SOFTKEYS_SOFTKEY_TC = 31071;
constexpr std::uint16_t KPIC_MENU_MENU_DIAGNOSE = 31072;
constexpr std::uint16_t KPIC_MENU_MENU_WIDTHS = 31073;
constexpr std::uint16_t KPIC_MENU_MENU_COMBOS = 31074;
constexpr std::uint16_t KPIC_MAIN_MAIN_PRESSURE = 31075;
constexpr std::uint16_t KPIC_MAIN_MAIN_SPEED = 31076;
constexpr std::uint16_t KPIC_MENU_MENU_FLOW = 31077;
constexpr std::uint16_t KPIC_MENU_MENU_EDGE = 31078;
constexpr std::uint16_t KPIC_SOFTKEYS_SOFTKEY_GEOM = 31079;
constexpr std::uint16_t KPIC_MENU_MENU_OFFSETS = 31080;
constexpr std::uint16_t KPIC_MENU_MENU_AOG = 31081;
constexpr std::uint16_t KPIC_MENU_MENU_DIAG = 31082;
constexpr std::uint16_t KPIC_LOGO = 31083;
constexpr std::uint16_t KPIC_SK_GREASE_AUTO_ON = 31084;
constexpr std::uint16_t KPIC_SK_GREASE_AUTO_OFF = 31085;
constexpr std::uint16_t KPIC_SK_GREASE_ON = 31086;
constexpr std::uint16_t KPIC_SK_GREASE_OFF = 31087;
constexpr std::uint16_t KPIC_HYDRO_HYD = 31600;
constexpr std::uint16_t KPIC_HYDRO_FOLD_ALL_OPEN = 31601;
constexpr std::uint16_t KPIC_HYDRO_FOLD_ALL_CLOSE = 31602;
constexpr std::uint16_t KPIC_HYDRO_FOLD_WHOLE_OPEN = 31603;
constexpr std::uint16_t KPIC_HYDRO_FOLD_WHOLE_CLOSE = 31604;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_OPEN = 31605;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_CLOSE = 31606;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_OPEN = 31607;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_CLOSE = 31608;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_L_OPEN = 31609;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_L_CLOSE = 31610;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_R_OPEN = 31611;
constexpr std::uint16_t KPIC_HYDRO_FOLD_INNER_R_CLOSE = 31612;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_L_OPEN = 31613;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_L_CLOSE = 31614;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_R_OPEN = 31615;
constexpr std::uint16_t KPIC_HYDRO_FOLD_OUTER_R_CLOSE = 31616;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_1_OPEN = 31617;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_1_CLOSE = 31618;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_2_OPEN = 31619;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_2_CLOSE = 31620;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_3_OPEN = 31621;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_3_CLOSE = 31622;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_4_OPEN = 31623;
constexpr std::uint16_t KPIC_HYDRO_FOLDN_4_CLOSE = 31624;
constexpr std::uint16_t KPIC_HYDRO_LIFT_UP = 31625;
constexpr std::uint16_t KPIC_HYDRO_LIFT_DOWN = 31626;
constexpr std::uint16_t KPIC_HYDRO_TILT_LEFT = 31627;
constexpr std::uint16_t KPIC_HYDRO_TILT_RIGHT = 31628;
constexpr std::uint16_t KPIC_HYDRO_WINGL_UP = 31629;
constexpr std::uint16_t KPIC_HYDRO_WINGL_DOWN = 31630;
constexpr std::uint16_t KPIC_HYDRO_WINGR_UP = 31631;
constexpr std::uint16_t KPIC_HYDRO_WINGR_DOWN = 31632;
constexpr std::uint16_t KPIC_HYDRO_LOCK_LOCK = 31633;
constexpr std::uint16_t KPIC_HYDRO_LOCK_UNLOCK = 31634;
constexpr std::uint16_t KPIC_HYDRO_DRAWBAR_LEFT = 31635;
constexpr std::uint16_t KPIC_HYDRO_DRAWBAR_RIGHT = 31636;
constexpr std::uint16_t KPIC_HYDRO_AUX1_A = 31637;
constexpr std::uint16_t KPIC_HYDRO_AUX1_B = 31638;
constexpr std::uint16_t KPIC_HYDRO_AUX2_A = 31639;
constexpr std::uint16_t KPIC_HYDRO_AUX2_B = 31640;
constexpr std::uint16_t KPIC_HYDRO_PAGE_1_2 = 31641;
constexpr std::uint16_t KPIC_HYDRO_PAGE_2_2 = 31642;
constexpr std::uint16_t KPIC_HYDRO_PAGE_1_3 = 31643;
constexpr std::uint16_t KPIC_HYDRO_PAGE_2_3 = 31644;
constexpr std::uint16_t KPIC_HYDRO_PAGE_3_3 = 31645;
constexpr std::uint16_t KPIC_HYDRO_PAGE_1_4 = 31646;
constexpr std::uint16_t KPIC_HYDRO_PAGE_2_4 = 31647;
constexpr std::uint16_t KPIC_HYDRO_PAGE_3_4 = 31648;
constexpr std::uint16_t KPIC_HYDRO_PAGE_4_4 = 31649;

constexpr std::uint16_t CONT_SEC[16] = {3000, 3001, 3002, 3003, 3004, 3005, 3006, 3007, 3008, 3009, 3010, 3011, 3012, 3013, 3014, 3015};
constexpr std::uint16_t RECT_SEC[16] = {14012, 14013, 14014, 14015, 14016, 14017, 14018, 14019, 14020, 14021, 14022, 14023, 14024, 14025, 14026, 14027};
constexpr std::uint16_t OUT_SECNUM[16] = {12011, 12012, 12013, 12014, 12015, 12016, 12017, 12018, 12019, 12020, 12021, 12022, 12023, 12024, 12025, 12026};
constexpr std::uint16_t CONT_DROP[16] = {3020, 3021, 3022, 3023, 3024, 3025, 3026, 3027, 3028, 3029, 3030, 3031, 3032, 3033, 3034, 3035};
constexpr std::uint16_t FL_SEC[16] = {25010, 25011, 25012, 25013, 25014, 25015, 25016, 25017, 25018, 25019, 25020, 25021, 25022, 25023, 25024, 25025};
constexpr std::uint16_t CONT_SECROW[16] = {3040, 3041, 3042, 3043, 3044, 3045, 3046, 3047, 3048, 3049, 3050, 3051, 3052, 3053, 3054, 3055};
constexpr std::uint16_t CONT_SECW[16] = {3060, 3061, 3062, 3063, 3064, 3065, 3066, 3067, 3068, 3069, 3070, 3071, 3072, 3073, 3074, 3075};
constexpr std::uint16_t CONT_SECX[16] = {3100, 3101, 3102, 3103, 3104, 3105, 3106, 3107, 3108, 3109, 3110, 3111, 3112, 3113, 3114, 3115};
constexpr std::uint16_t K_SEC[16] = {5011, 5012, 5013, 5014, 5015, 5016, 5017, 5018, 5019, 5020, 5021, 5022, 5023, 5024, 5025, 5026};
constexpr std::uint16_t SK_SECTIONS[16] = {4011, 4012, 4013, 4014, 4015, 4016, 4017, 4018, 4019, 4020, 4021, 4022, 4023, 4024, 4025, 4026};
constexpr std::uint16_t FL_OUT[32] = {25100, 25101, 25102, 25103, 25104, 25105, 25106, 25107, 25108, 25109, 25110, 25111, 25112, 25113, 25114, 25115, 25116, 25117, 25118, 25119, 25120, 25121, 25122, 25123, 25124, 25125, 25126, 25127, 25128, 25129, 25130, 25131};
constexpr std::uint16_t K_NOZ[4] = {5061, 5062, 5063, 5064};
constexpr std::uint16_t STR_COMBO[16] = {11062, 11063, 11064, 11065, 11066, 11067, 11068, 11069, 11070, 11071, 11072, 11073, 11074, 11075, 11076, 11077};
constexpr std::uint16_t STR_COMBOS[16] = {11078, 11079, 11080, 11081, 11082, 11083, 11084, 11085, 11086, 11087, 11088, 11089, 11090, 11091, 11092, 11093};
constexpr std::uint16_t CONT_NOZROW[15] = {3140, 3141, 3142, 3143, 3144, 3145, 3146, 3147, 3148, 3149, 3150, 3151, 3152, 3153, 3154};
constexpr std::uint16_t RECT_NOZRNG[15] = {14069, 14071, 14073, 14075, 14077, 14079, 14081, 14083, 14085, 14087, 14089, 14091, 14093, 14095, 14097};
constexpr std::uint16_t RECT_NOZACT[15] = {14070, 14072, 14074, 14076, 14078, 14080, 14082, 14084, 14086, 14088, 14090, 14092, 14094, 14096, 14098};
constexpr std::uint16_t OP_NOZROW[15] = {27070, 27071, 27072, 27073, 27074, 27075, 27076, 27077, 27078, 27079, 27080, 27081, 27082, 27083, 27084};
constexpr std::uint16_t FL_NOZ[15] = {25050, 25051, 25052, 25053, 25054, 25055, 25056, 25057, 25058, 25059, 25060, 25061, 25062, 25063, 25064};
constexpr std::uint16_t SK_MAIN_PAGES[3] = {4000, 4033, 4034};
constexpr std::uint16_t K_SLOT[4] = {5054, 5055, 5056, 5057};
constexpr std::uint16_t OP_K_SLOT[4] = {27105, 27106, 27107, 27108};
constexpr std::uint16_t FL_NCHIP[4] = {25070, 25071, 25072, 25073};
constexpr std::uint16_t CONT_NCHIP[4] = {3172, 3175, 3178, 3181};
constexpr std::uint16_t CONT_NCHIP_ON[4] = {3170, 3173, 3176, 3179};
constexpr std::uint16_t PIC_MACHINE[4] = {30700, 30701, 30702, 30703};
constexpr std::uint16_t STR_ISO[92] = {11230, 11231, 11232, 11233, 11234, 11235, 11236, 11237, 11238, 11239, 11240, 11241, 11242, 11243, 11244, 11245, 11246, 11247, 11248, 11249, 11250, 11251, 11252, 11253, 11254, 11255, 11256, 11257, 11258, 11259, 11260, 11261, 11262, 11263, 11264, 11265, 11266, 11267, 11268, 11269, 11270, 11271, 11272, 11273, 11274, 11275, 11276, 11277, 11278, 11279, 11280, 11281, 11282, 11283, 11284, 11285, 11286, 11287, 11288, 11289, 11290, 11291, 11292, 11293, 11294, 11295, 11296, 11297, 11298, 11299, 11300, 11301, 11302, 11303, 11304, 11305, 11306, 11307, 11308, 11309, 11310, 11311, 11312, 11313, 11314, 11315, 11316, 11317, 11318, 11319, 11320, 11321};
constexpr std::uint16_t FL_NU[4] = {25074, 25075, 25076, 25077};
constexpr std::uint16_t CONT_NU[4] = {3185, 3189, 3193, 3197};
constexpr std::uint16_t CONT_NU_DROP[4] = {3182, 3186, 3190, 3194};
constexpr std::uint16_t CONT_NU_AUTO[4] = {3183, 3187, 3191, 3195};
constexpr std::uint16_t OP_NU_ISO[4] = {27112, 27113, 27114, 27115};
constexpr std::uint16_t CONT_DIAG_EXTS[3] = {3093, 3198, 3199};
constexpr std::uint16_t CONT_NCHIP_CP[4] = {3171, 3174, 3177, 3180};
constexpr std::uint16_t CONT_NU_CP[4] = {3184, 3188, 3192, 3196};
constexpr std::uint16_t STR_ALARM[17] = {11009, 11010, 11011, 11012, 11013, 11014, 11015, 11016, 11017, 11018, 11019, 11020, 11021, 11022, 11023, 11024, 11025};
constexpr std::uint16_t STR_ALARMBIG[17] = {11026, 11027, 11028, 11029, 11030, 11031, 11032, 11033, 11034, 11035, 11036, 11037, 11038, 11039, 11040, 11041, 11042};
constexpr std::uint16_t STR_CAL[3] = {11043, 11044, 11045};
constexpr std::uint16_t K_HY[8] = {5901, 5902, 5903, 5904, 5905, 5906, 5907, 5908};
constexpr std::uint16_t OP_K_HY[8] = {27301, 27302, 27303, 27304, 27305, 27306, 27307, 27308};
constexpr std::uint16_t FL_HROW[9] = {25090, 25091, 25092, 25093, 25094, 25095, 25096, 25097, 25098};
constexpr std::uint16_t CONT_HROW[9] = {3244, 3245, 3246, 3247, 3248, 3249, 3250, 3251, 3252};
constexpr std::uint16_t OS_HNAME[9] = {12577, 12579, 12581, 12583, 12585, 12587, 12589, 12591, 12593};
constexpr std::uint16_t OS_HST[9] = {12578, 12580, 12582, 12584, 12586, 12588, 12590, 12592, 12594};
constexpr std::uint16_t OP_HT[5] = {27320, 27321, 27322, 27323, 27324};
/// A fúvókaválasztó lista színe (VT 256 színű paletta index): ISO színkód, a CP4916 lapkák sötétszürkék
constexpr std::uint8_t ISO_COLOUR[92] = {214, 2, 220, 140, 33, 131, 160, 136, 8, 1, 153, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59, 59};

/// Beállítóoldalak: maszk, érintőgomb és softkey a csoport almenüjében (0 = egyoldalas csoport / aloldal),
/// csoport, szülő (aloldalnál: PAGE_PARENT_NOZ = a FÚVÓKÁK maszk, PAGE_PARENT_DIAG = a diagram; 255 = nincs)
constexpr std::uint8_t PAGE_PARENT_NONE = 255, PAGE_PARENT_NOZ = 254, PAGE_PARENT_DIAG = 253;
struct PageInfo { const char *id; std::uint16_t mask; std::uint16_t button; std::uint16_t key; std::uint8_t group; std::uint8_t parent; };
constexpr PageInfo PAGES[17] = {
    {"rate", 1040, 0, 0, 0, PAGE_PARENT_NONE},
    {"machine", 1041, 6204, 5075, 1, PAGE_PARENT_NONE},
    {"sections_w", 1042, 6205, 5076, 1, PAGE_PARENT_NONE},
    {"nozzles", 1043, 0, 0, 2, PAGE_PARENT_NOZ},
    {"combos", 1044, 0, 0, 2, PAGE_PARENT_DIAG},
    {"pressure", 1045, 6209, 5079, 2, PAGE_PARENT_NONE},
    {"regulator", 1046, 0, 0, 3, PAGE_PARENT_NONE},
    {"speed", 1047, 6216, 5081, 4, PAGE_PARENT_NONE},
    {"flow_cal", 1048, 6217, 5082, 4, PAGE_PARENT_NONE},
    {"outputs", 1049, 6220, 5083, 5, PAGE_PARENT_NONE},
    {"edge", 1050, 6221, 5084, 5, PAGE_PARENT_NONE},
    {"geometry", 1051, 6224, 5085, 6, PAGE_PARENT_NONE},
    {"sections_x", 1052, 6225, 5086, 6, PAGE_PARENT_NONE},
    {"aog", 1053, 6226, 5087, 6, PAGE_PARENT_NONE},
    {"sim", 1054, 6229, 5088, 7, PAGE_PARENT_NONE},
    {"io", 1080, 6228, 5089, 7, PAGE_PARENT_NONE},
    {"noz_unit", 1061, 6208, 5090, 2, PAGE_PARENT_NONE},
};
constexpr int PAGE_NOZZLES = 3, PAGE_COMBOS = 4, PAGE_NOZ_UNIT = 16;
/// Beállítás-csoportok: almenü maszk (0 = egyoldalas: az első oldal nyílik), menügomb, softkey, első oldal
struct GroupInfo { const char *id; std::uint16_t mask; std::uint16_t button; std::uint16_t key; std::uint8_t first_page; };
constexpr GroupInfo GROUPS[8] = {
    {"rate", 0, 6000, 5066, 0},
    {"machine", 1091, 6001, 5067, 1},
    {"nozzle", 1092, 6002, 5068, 16},
    {"regulator", 0, 6003, 5069, 6},
    {"calib", 1094, 6004, 5070, 7},
    {"outputs", 1095, 6005, 5071, 9},
    {"tc", 1096, 6006, 5072, 11},
    {"service", 1097, 6007, 5073, 15},
};

/// Gépfüggő (rejthető) paramétersorok: paraméter index → konténer
struct HideRow { std::uint16_t param; std::uint16_t container; };
constexpr HideRow HIDE_ROWS[36] = {
    {12, 3200}, // section_ctrl
    {15, 3201}, // work_sw_tc
    {90, 3202}, // noz_iso_b
    {91, 3203}, // noz_iso_c
    {92, 3204}, // noz_iso_d
    {93, 3205}, // noz_auto_a
    {94, 3206}, // noz_auto_b
    {95, 3207}, // noz_auto_c
    {96, 3208}, // noz_auto_d
    {100, 3209}, // cp_p_min
    {101, 3210}, // cp_p_max
    {105, 3211}, // noz_overlap_ms
    {104, 3212}, // noz_max
    {106, 3213}, // comb1
    {107, 3214}, // comb2
    {108, 3215}, // comb3
    {109, 3216}, // comb4
    {110, 3217}, // comb5
    {111, 3218}, // comb6
    {112, 3219}, // comb7
    {113, 3220}, // comb8
    {114, 3221}, // comb9
    {115, 3222}, // comb10
    {116, 3223}, // comb11
    {117, 3224}, // comb12
    {118, 3225}, // comb13
    {119, 3226}, // comb14
    {120, 3227}, // comb15
    {128, 3228}, // noz_out_a
    {129, 3229}, // noz_out_b
    {130, 3230}, // noz_out_c
    {131, 3231}, // noz_out_d
    {133, 3232}, // edge_l_sec
    {134, 3233}, // edge_l_out
    {136, 3234}, // edge_r_sec
    {137, 3235}, // edge_r_out
};

/// Hidraulika: softkey-ikonok parancsonként (Func / FOLD_ALL) és irányonként; a nyitószelepeké a nyitási
/// változat (1–4 szelep) szerint: HYD_FOLD_ICON[szelepszám][szelep][irány]; lapozó: HYD_PAGE_ICON[lapok][lap]
constexpr std::uint16_t HYD_KEY_BASE = 61440;
constexpr int HYD_ROWS = 9;
constexpr std::uint16_t HYD_ICON[13][2] = {{31625, 31626}, {31627, 31628}, {31629, 31630}, {31631, 31632}, {31633, 31634}, {31635, 31636}, {31637, 31638}, {31639, 31640}, {31617, 31618}, {31619, 31620}, {31621, 31622}, {31623, 31624}, {31601, 31602}};
constexpr std::uint16_t HYD_FOLD_ICON[5][4][2] = {{{0, 0}, {0, 0}, {0, 0}, {0, 0}}, {{31603, 31604}, {0, 0}, {0, 0}, {0, 0}}, {{31605, 31606}, {31607, 31608}, {0, 0}, {0, 0}}, {{31605, 31606}, {31613, 31614}, {31615, 31616}, {0, 0}}, {{31609, 31610}, {31611, 31612}, {31613, 31614}, {31615, 31616}}};
constexpr std::uint16_t HYD_PAGE_ICON[5][5] = {{0, 0, 0, 0, 0}, {0, 0, 0, 0, 0}, {0, 31641, 31642, 0, 0}, {0, 31643, 31644, 31645, 0}, {0, 31646, 31647, 31648, 31649}};
/// a Hidraulika maszk rajzának csempéi: [bal külső, bal belső, közép, jobb belső, jobb külső][állapot];
/// kar: 0 áll, 1 kinyitva, 2 nyílik, 3 csukódik; közép: 0 áll, 1 emel, 2 süllyeszt, 3 balra, 4 jobbra
constexpr std::uint16_t HYD_TILE[5][3] = {{30708, 30709, 30710}, {30711, 30712, 30713}, {30714, 0, 0}, {30715, 30716, 30717}, {30718, 30719, 30720}};
/// hátulnézet: 0 áll, 1 emel, 2 süllyeszt, 3 balra billen, 4 jobbra, 5 bal szárny fel, 6 le, 7 jobb fel, 8 le
constexpr std::uint16_t HYD_REAR[9] = {30721, 30722, 30723, 30724, 30725, 30726, 30727, 30728, 30729};
/// mozgásnyilak: [rész (bal külső, bal belső, közép, jobb belső, jobb külső)][0 nyit, 1 csuk]; 0 = nincs
constexpr std::uint16_t HYD_ARROW[5][2] = {{3238, 3239}, {3236, 3237}, {0, 0}, {3240, 3241}, {3242, 3243}};

/// AUX-N funkciók: funkció objektum → az azonos műveletű softkey; hold: lenyomás/tartás/elengedés is
struct AuxFunction { std::uint16_t id; std::uint16_t softkey; bool hold; };
constexpr AuxFunction AUX_FUNCTIONS[60] = {
    {29000, 5000, false}, // AUX_MASTER
    {29001, 5002, true}, // AUX_RATE_PLUS
    {29002, 5003, true}, // AUX_RATE_MINUS
    {29003, 5041, false}, // AUX_L_CLOSE
    {29004, 5042, false}, // AUX_L_OPEN
    {29005, 5044, false}, // AUX_R_OPEN
    {29006, 5043, false}, // AUX_R_CLOSE
    {29007, 5010, false}, // AUX_SEC_AUTO
    {29008, 5009, false}, // AUX_SEC_ALL
    {29009, 5045, false}, // AUX_EDGE_L
    {29010, 5046, false}, // AUX_EDGE_R
    {29011, 5001, false}, // AUX_MODE
    {29012, 5040, false}, // AUX_ACK
    {29013, 5011, false}, // AUX_SEC1
    {29014, 5012, false}, // AUX_SEC2
    {29015, 5013, false}, // AUX_SEC3
    {29016, 5014, false}, // AUX_SEC4
    {29017, 5015, false}, // AUX_SEC5
    {29018, 5016, false}, // AUX_SEC6
    {29019, 5017, false}, // AUX_SEC7
    {29020, 5018, false}, // AUX_SEC8
    {29021, 5019, false}, // AUX_SEC9
    {29022, 5020, false}, // AUX_SEC10
    {29023, 5021, false}, // AUX_SEC11
    {29024, 5022, false}, // AUX_SEC12
    {29025, 5023, false}, // AUX_SEC13
    {29026, 5024, false}, // AUX_SEC14
    {29027, 5025, false}, // AUX_SEC15
    {29028, 5026, false}, // AUX_SEC16
    {29029, 5048, false}, // AUX_RATE_RESET
    {29030, 5065, false}, // AUX_NOZ_AUTO
    {29031, 5052, false}, // AUX_LIGHT
    {29032, 5050, false}, // AUX_DROP_PLUS
    {29033, 5051, false}, // AUX_DROP_MINUS
    {29034, 61440, true}, // AUX_HYD_LIFT_UP
    {29035, 61441, true}, // AUX_HYD_LIFT_DOWN
    {29036, 61442, true}, // AUX_HYD_TILT_LEFT
    {29037, 61443, true}, // AUX_HYD_TILT_RIGHT
    {29038, 61444, true}, // AUX_HYD_WINGL_UP
    {29039, 61445, true}, // AUX_HYD_WINGL_DOWN
    {29040, 61446, true}, // AUX_HYD_WINGR_UP
    {29041, 61447, true}, // AUX_HYD_WINGR_DOWN
    {29042, 61448, true}, // AUX_HYD_LOCK
    {29043, 61449, true}, // AUX_HYD_UNLOCK
    {29044, 61450, true}, // AUX_HYD_DRAWBAR_LEFT
    {29045, 61451, true}, // AUX_HYD_DRAWBAR_RIGHT
    {29046, 61452, true}, // AUX_HYD_AUX1_A
    {29047, 61453, true}, // AUX_HYD_AUX1_B
    {29048, 61454, true}, // AUX_HYD_AUX2_A
    {29049, 61455, true}, // AUX_HYD_AUX2_B
    {29050, 61456, true}, // AUX_HYD_FOLD1_OPEN
    {29051, 61457, true}, // AUX_HYD_FOLD1_CLOSE
    {29052, 61458, true}, // AUX_HYD_FOLD2_OPEN
    {29053, 61459, true}, // AUX_HYD_FOLD2_CLOSE
    {29054, 61460, true}, // AUX_HYD_FOLD3_OPEN
    {29055, 61461, true}, // AUX_HYD_FOLD3_CLOSE
    {29056, 61462, true}, // AUX_HYD_FOLD4_OPEN
    {29057, 61463, true}, // AUX_HYD_FOLD4_CLOSE
    {29058, 61464, true}, // AUX_HYD_FOLD_OPEN
    {29059, 61465, true}, // AUX_HYD_FOLD_CLOSE
};

// Egyedi (nem paraméter) beviteli mezők: id, lépés, min, max
struct CustomInput { std::uint16_t id; float step, min, max; };
constexpr CustomInput VT_IN_WCAL_DIST_DEF = {9500, 1.0f, 10.0f, 1000.0f};
constexpr CustomInput VT_IN_WCAL_PULSES_DEF = {9501, 1.0f, 0.0f, 1000000.0f};
constexpr CustomInput VT_IN_CAL_BEFORE_DEF = {9502, 0.1f, 0.0f, 60000.0f};
constexpr CustomInput VT_IN_CAL_AFTER_DEF = {9503, 0.1f, 0.0f, 60000.0f};
constexpr CustomInput VT_IN_CAL_LITERS_DEF = {9504, 0.1f, 0.0f, 20000.0f};
constexpr CustomInput VT_IN_TANK_NEW_DEF = {9505, 1.0f, 0.0f, 20000.0f};
} // namespace vt
