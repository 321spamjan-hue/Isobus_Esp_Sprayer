#pragma once
// Waveshare ESP32-S3-ETH-8DI-8RO-C – a hidraulikamodul lábkiosztása
#include <cstdint>

namespace board {

constexpr const char *NAME = "Waveshare ESP32-S3-ETH-8DI-8RO-C (hidraulikamodul)";

// izolált CAN (ISOBUS, 250 kbit/s), 120 Ω lezárás jumperrel
constexpr int CAN_TX_GPIO = 17;
constexpr int CAN_RX_GPIO = 18;

// I2C: a 8 relé TCA9554-en (0x20); opcionális relébővítő: TCA9554 / PCA9554 a 0x21 címen
constexpr int I2C_SDA = 42;
constexpr int I2C_SCL = 41;
constexpr std::uint8_t RELAY_ADDR = 0x20;
constexpr std::uint8_t RELAY_EXT_ADDR = 0x21;

// optocsatolt bemenetek DI1..DI8 (feszültség a bemeneten → a láb alacsony)
constexpr int DI_GPIO[8] = {4, 5, 6, 7, 8, 9, 10, 11};

// Őrrelé életjel: csak mozgás közben, hibátlan működésnél váltakozik (50 Hz). Lefagyáskor / újraindításkor
// megáll → a külső őráramkör elengedi az őrrelét, és minden hidraulikatekercs tápja megszűnik.
constexpr int GUARD_GPIO = 47;
constexpr int BUZZER_GPIO = 46;   // a panel hangjelzője: hibánál rövid csipogás

struct PinInfo {
    const char *pin;
    const char *use;
    const char *note;
};
constexpr PinInfo PINMAP[] = {
    {"CAN TX / RX – GPIO17 / GPIO18", "ISOBUS (250 kbit/s)", "sebesség a traktortól; később a permetezővezérlő parancsai"},
    {"DI1 … DI8 – GPIO4 … GPIO11", "Végálláskapcsolók", "optós bemenet, 5–36 V; NO vagy NC (Beállítás)"},
    {"Relé 1 … 8", "Hidraulikaszelepek", "TCA9554 (0x20) – a kiosztás a Beállítás oldalon"},
    {"Relé 9 … 16", "Hidraulikaszelepek (bővítő)", "TCA9554 / PCA9554 relépanel a 0x21 címen (opcionális)"},
    {"GPIO47", "Őrrelé életjel", "50 Hz négyszög mozgás közben → őráramkör → őrrelé (a tekercsek közös tápja)"},
    {"GPIO46", "Hangjelző", "hibánál csipog"},
    {"I2C SDA42 / SCL41", "Relék", "400 kHz"},
};

} // namespace board
