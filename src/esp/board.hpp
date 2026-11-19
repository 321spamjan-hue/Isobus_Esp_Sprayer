#pragma once
// Hardverprofilok. A fordítási környezet (platformio.ini) választja ki:
//   SPRAYER_BOARD_AGISOAUX  – AgIsoAuxInputs ESP32-S3R8N8 panel (8 MB flash, beépített CAN, GPIO10/11)
//                              Ezen fut az ESC monitor prototípusa is.
//   SPRAYER_BOARD_RCV17     – ESP32S3 RCv1.7 (AgOpenGPS Rate Controller panel, Vági F. / Gunics B.)
//                              ESP32-S3-WROOM-1U, 16 MB flash, NINCS PSRAM. Valódi kimenetekkel.
//   (alapértelmezett)        – Waveshare ESP32-S3-ETH-8DI-8RO-C (N16R8, 16 MB flash, CAN GPIO17/18)
//
// A gépkimeneteket csak a HAS_OUTPUTS = true panelen vezéreljük (és ott is csak akkor, ha a
// 'Kimenetek engedélyezése' be van kapcsolva); a többi panelen a számított értékek csak a
// webes / VT diagnosztikán látszanak.
#include <cstdint>

namespace board {

/// Lábkiosztás a webes felülethez és a Windows-programhoz (Rendszer → Lábkiosztás)
struct PinInfo {
    const char *pin;        ///< csatlakozó / GPIO
    const char *function;   ///< funkció
    const char *note;       ///< bekötés, megjegyzés
};

#if defined(SPRAYER_BOARD_RCV17)
constexpr const char *NAME = "ESP32S3 RCv1.7 (16 MB, PSRAM nélkül)";
constexpr bool HAS_OUTPUTS = true;
// ISOBUS CAN, MCP2562 transceiver, 120 Ω lezárás jumperrel a sorkapocs mellett
constexpr int CAN_TX_GPIO = 17;
constexpr int CAN_RX_GPIO = 16;
// Átfolyásmérő bemenetek (Sensor0 / Sensor1). A Sensor1 bemenet egyelőre nem használt.
constexpr int FLOW_GPIO = 21;
constexpr int WORK_GPIO = 40;     ///< WORK1 (optós): munkakapcsoló, zárt = alacsony szint
constexpr int FLOW2_GPIO = 47;
constexpr bool FLOW_RISING_EDGE = true;   // az eredeti RC firmware-hez hasonlóan felfutó él
// Keréksebesség-bemenet: a panelen nincs kijelölve -> egyelőre nincs (ISOBUS sebesség)
constexpr int WHEEL_GPIO = -1;
// Szabályzó (Sensor0 H-híd): IN1/IN2 PWM, Cytron engedélyező
constexpr int REG_IN1_GPIO = 15;
constexpr int REG_IN2_GPIO = 7;
constexpr int REG2_IN1_GPIO = 4;          // Sensor1 – nem használt
constexpr int REG2_IN2_GPIO = 5;
constexpr int CYTRON_EN_GPIO = 13;
// I2C busz: PCA9685 (0x40) szakasz-/szelepkimenetek, ADS1115 (0x48) analóg, PCF8574 (0x20)
constexpr int I2C_SDA_GPIO = 8;
constexpr int I2C_SCL_GPIO = 18;
constexpr std::uint8_t PCA9685_ADDR = 0x40;
constexpr int PCA9685_MAX = 4;   ///< alap + legfeljebb 3 bővítő (0x41–0x43): 32 kimenet
constexpr std::uint8_t ADS1115_ADDR = 0x48;
constexpr std::uint8_t PCF8574_ADDR = 0x20;
// PCA9685: kimenetenként egy H-híd, két csatorna (kétvezetékes szelep: nyit/zár irány).
// Kimenet k (0..7) -> csatornák 2k és 2k+1 (az eredeti RC firmware kiosztása).
constexpr int OUTPUT_COUNT = 8;
// Ethernet W5500 (SPI2): AgOpenGPS / AgIO hálózat, a web és a Windows-program is elérhető rajta
constexpr bool HAS_ETH = true;
constexpr int ETH_MISO = 37, ETH_MOSI = 35, ETH_SCLK = 36, ETH_CS = 38, ETH_INT = 45, ETH_RST = 48;
constexpr PinInfo PINMAP[] = {
    {"CAN TX / RX – GPIO17 / GPIO16", "ISOBUS (250 kbit/s)", "MCP2562, 120 Ω lezárás jumperrel"},
    {"FLOW Sensor0 – GPIO21", "Átfolyásmérő", "felfutó él, belső felhúzás"},
    {"FLOW Sensor1 – GPIO47", "Tartalék impulzusbemenet", ""},
    {"F1: IN1 / IN2 – GPIO15 / GPIO7", "Szabályzó (motoros szelep / arányos szelep, hidromotor)", "H-híd PWM"},
    {"F2: IN1 / IN2 – GPIO4 / GPIO5", "Tartalék H-híd", "alacsony szinten"},
    {"GPIO13", "Cytron engedélyezés", "a kimenetek engedélyezésekor magas"},
    {"PCA9685 (I2C 0x40), csatorna 2k / 2k+1", "Szelepkimenet k+1 (1–8)", "főelzáró, szakaszok, szélszórók, fúvókasorok – Beállítások / Kimenetek"},
    {"WORK1 – GPIO40", "Munkakapcsoló", "optós; NO vagy NC (Beállítások → Gép)"},
    {"PCA9685 bővítők (I2C 0x41 / 0x42 / 0x43)", "Szelepkimenet 9–16 / 17–24 / 25–32", "opcionális, Beállítások / Kimenetek / Kimeneti bővítő"},
    {"ADS1115 (I2C 0x48) AIN0–AIN3", "Analóg bemenetek", "nyomásszenzor (0–5 V / 4–20 mA)"},
    {"I2C SDA8 / SCL18", "PCA9685, ADS1115, PCF8574", "400 kHz"},
    {"GPIO6 / GPIO14 (ADC)", "Áramszenzor: szakaszok / Cytron", "diagnosztika"},
    {"W5500: MISO37 MOSI35 SCLK36 CS38 INT45 RST48", "Ethernet", "AgOpenGPS, web, Windows-program"},
    {"IO1 IO2 IO3 IO9 IO10 IO11 IO12 IO46", "Szabad", ""},
};
// FONTOS: a GPIO45 strapping láb a W5500 INT-re kötött, ezért a flash VDD_SPI eFuse-t 3,3 V-ra kell
// égetni az első feltöltés előtt (espefuse.py set_flash_voltage 3.3V), lásd docs/HARDVER_RCV17_HU.md.
#elif defined(SPRAYER_BOARD_AGISOAUX)
constexpr const char *NAME = "AgIsoAuxInputs ESP32-S3 (8 MB)";
constexpr bool HAS_OUTPUTS = false;
constexpr int OUTPUT_COUNT = 0;
constexpr bool HAS_ETH = false;
constexpr int ETH_MISO = -1, ETH_MOSI = -1, ETH_SCLK = -1, ETH_CS = -1, ETH_INT = -1, ETH_RST = -1;
constexpr int CAN_TX_GPIO = 10;   // beépített CAN transceiver
constexpr int CAN_RX_GPIO = 11;
// Impulzusbemenet ezen a panelen nincs kijelölve (szimulációval tesztelünk): -1 = nem használt
constexpr int FLOW_GPIO = -1;
constexpr int WORK_GPIO = -1;     ///< nincs munkakapcsoló-bemenet
constexpr int WHEEL_GPIO = -1;
constexpr bool FLOW_RISING_EDGE = false;
constexpr PinInfo PINMAP[] = {
    {"CAN TX / RX – GPIO10 / GPIO11", "ISOBUS (250 kbit/s)", "beépített adó-vevő"},
    {"–", "Kimenetek", "ezen a panelen nincsenek (csak számolt értékek)"},
};
#else
constexpr const char *NAME = "Waveshare ESP32-S3-ETH-8DI-8RO-C (16 MB)";
constexpr bool HAS_OUTPUTS = false;
constexpr int OUTPUT_COUNT = 0;
constexpr bool HAS_ETH = true;
constexpr int ETH_SCLK = 15, ETH_MOSI = 13, ETH_MISO = 14, ETH_CS = 16, ETH_INT = 12, ETH_RST = -1;
constexpr int CAN_TX_GPIO = 17;   // izolált CAN, 120 Ω lezárás jumperrel
constexpr int CAN_RX_GPIO = 18;
// Optocsatolt digitális bemenetek: DI1..DI8 = GPIO4..GPIO11
constexpr int DI_GPIO[8] = {4, 5, 6, 7, 8, 9, 10, 11};
constexpr int FLOW_GPIO = DI_GPIO[0];   // DI1: átfolyásmérő
constexpr int WORK_GPIO = -1;     ///< nincs munkakapcsoló-bemenet
constexpr int WHEEL_GPIO = DI_GPIO[1];  // DI2: kerékszenzor
constexpr bool FLOW_RISING_EDGE = false; // optocsatoló: aktív alacsony
constexpr PinInfo PINMAP[] = {
    {"CAN TX / RX – GPIO17 / GPIO18", "ISOBUS (250 kbit/s)", ""},
    {"DI1 – GPIO4", "Átfolyásmérő", "optós bemenet"},
    {"DI2 – GPIO5", "Kerékszenzor", "optós bemenet"},
};
// Nem használt perifériák: relék TCA9554-en (I2C 0x20), RTC (SCL 41 / SDA 42), WS2812 GPIO38,
// berregő GPIO46, TF kártya (45/47/48).
#endif

// Pergésszűrés: ennél rövidebb impulzusközt eldobunk
constexpr std::uint32_t FLOW_MIN_PERIOD_US = 200;    // max. ~5 kHz
constexpr std::uint32_t WHEEL_MIN_PERIOD_US = 2000;

} // namespace board
