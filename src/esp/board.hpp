#pragma once
// Hardverprofil: Waveshare ESP32-S3-ETH-8DI-8RO-C (ESP32-S3-WROOM-1U-N16R8, 16 MB flash, 8 MB PSRAM)
// Forrás: https://www.waveshare.com/wiki/ESP32-S3-ETH-8DI-8RO-C
//
// FIGYELEM: a kimeneteket (relék, PWM, DIR) ebben a változatban SZÁNDÉKOSAN nem vezéreljük.
// A szabályzó és szelep-kimenetek értékei csak a webes / VT diagnosztikán látszanak.
#include <cstdint>

namespace board {

// CAN (izolált, a panelen 120 Ω lezáró jumperrel)
constexpr int CAN_TX_GPIO = 17;
constexpr int CAN_RX_GPIO = 18;

// Optocsatolt digitális bemenetek: DI1..DI8 = GPIO4..GPIO11
constexpr int DI_GPIO[8] = {4, 5, 6, 7, 8, 9, 10, 11};

// Felhasználás
constexpr int FLOW_INPUT_DI = 1;   // DI1: átfolyásmérő impulzus
constexpr int WHEEL_INPUT_DI = 2;  // DI2: kerékszenzor impulzus
constexpr int FLOW_GPIO = DI_GPIO[FLOW_INPUT_DI - 1];
constexpr int WHEEL_GPIO = DI_GPIO[WHEEL_INPUT_DI - 1];

// Pergésszűrés: ennél rövidebb impulzusközt eldobunk (max. ~5 kHz)
constexpr std::uint32_t FLOW_MIN_PERIOD_US = 200;
constexpr std::uint32_t WHEEL_MIN_PERIOD_US = 2000;

// A panelen lévő, NEM használt perifériák (információ): relék TCA9554 I/O bővítőn (I2C 0x20),
// RTC PCF85063 (SCL 41 / SDA 42), WS2812 LED GPIO38, berregő GPIO46, W5500 Ethernet (12–16),
// TF kártya (45/47/48), BOOT gomb GPIO0.

} // namespace board
