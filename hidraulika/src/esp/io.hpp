#pragma once
// Hidraulikamodul – bemenetek, relék, őrrelé életjel
#include <cstdint>

namespace io {

struct Diag {
    bool i2c_ok = false;
    bool relay_ok = false;      ///< a panel 8 reléje (TCA9554, 0x20)
    bool ext_ok = false;        ///< relébővítő (0x21), ha be van kapcsolva
    std::uint32_t i2c_errors = 0;
    std::uint16_t written = 0;  ///< a relékre utoljára kiírt állapot
};

bool init();
/// bit 0 = DI1; 1 = feszültség van a bemeneten
std::uint8_t read_inputs();
/// kimenetek (bit k = relé k+1); ext: a 9–16. kimenet a bővítőn. Ciklikusan hívandó (újraírás, újracsatlakozás).
void write_outputs(std::uint16_t mask, bool ext, std::uint32_t now_ms);
/// őrrelé életjel: active esetén minden hívásnál vált, különben alacsony
void guard(bool active);
void buzzer(bool on);
Diag diag();

} // namespace io
