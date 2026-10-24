#pragma once
// Hardverprofilok. A fordítási környezet (platformio.ini) választja ki:
//   SPRAYER_BOARD_AGISOAUX  – AgIsoAuxInputs ESP32-S3R8N8 panel (8 MB flash, beépített CAN, GPIO10/11)
//                              Ezen fut az ESC monitor prototípusa is.
//   (alapértelmezett)        – Waveshare ESP32-S3-ETH-8DI-8RO-C (N16R8, 16 MB flash, CAN GPIO17/18)
//
// FIGYELEM: a kimeneteket (relék, PWM, DIR) SZÁNDÉKOSAN nem vezéreljük; a számított értékek
// csak a webes / VT diagnosztikán látszanak.
#include <cstdint>

namespace board {

#ifdef SPRAYER_BOARD_AGISOAUX
constexpr const char *NAME = "AgIsoAuxInputs ESP32-S3 (8 MB)";
constexpr int CAN_TX_GPIO = 10;   // beépített CAN transceiver
constexpr int CAN_RX_GPIO = 11;
// Impulzusbemenet ezen a panelen nincs kijelölve (szimulációval tesztelünk): -1 = nem használt
constexpr int FLOW_GPIO = -1;
constexpr int WHEEL_GPIO = -1;
#else
constexpr const char *NAME = "Waveshare ESP32-S3-ETH-8DI-8RO-C (16 MB)";
constexpr int CAN_TX_GPIO = 17;   // izolált CAN, 120 Ω lezárás jumperrel
constexpr int CAN_RX_GPIO = 18;
// Optocsatolt digitális bemenetek: DI1..DI8 = GPIO4..GPIO11
constexpr int DI_GPIO[8] = {4, 5, 6, 7, 8, 9, 10, 11};
constexpr int FLOW_GPIO = DI_GPIO[0];   // DI1: átfolyásmérő
constexpr int WHEEL_GPIO = DI_GPIO[1];  // DI2: kerékszenzor
// Nem használt perifériák: relék TCA9554-en (I2C 0x20), RTC (SCL 41 / SDA 42), WS2812 GPIO38,
// berregő GPIO46, W5500 Ethernet (12–16), TF kártya (45/47/48).
#endif

// Pergésszűrés: ennél rövidebb impulzusközt eldobunk
constexpr std::uint32_t FLOW_MIN_PERIOD_US = 200;    // max. ~5 kHz
constexpr std::uint32_t WHEEL_MIN_PERIOD_US = 2000;

} // namespace board
