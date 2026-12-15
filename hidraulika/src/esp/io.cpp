#include "io.hpp"

#include "board.hpp"
#include "web.hpp"

#include "driver/gpio.h"
#include "driver/i2c_master.h"

namespace io {
namespace {
constexpr int I2C_TIMEOUT_MS = 20;
constexpr std::uint8_t REG_OUT = 0x01, REG_CFG = 0x03;   // TCA9554 / PCA9554
constexpr std::uint32_t REFRESH_MS = 100;                // a relék újraírása (zavar után is helyreáll)
constexpr std::uint32_t RETRY_MS = 1000;                 // hiányzó bővítő keresése

i2c_master_bus_handle_t bus = nullptr;

struct Expander {
    std::uint8_t addr = 0;
    i2c_master_dev_handle_t dev = nullptr;
    bool configured = false;
    std::uint8_t last = 0;
    std::uint32_t last_ms = 0;
    std::uint32_t retry_ms = 0;
    bool present = false;
};
Expander relays, ext;
Diag d;
bool guard_level = false;

bool reg_write(Expander &e, std::uint8_t reg, std::uint8_t v) {
    std::uint8_t buf[2] = {reg, v};
    if (e.dev && i2c_master_transmit(e.dev, buf, 2, I2C_TIMEOUT_MS) == ESP_OK) return true;
    ++d.i2c_errors;
    return false;
}

bool attach(Expander &e) {
    if (!bus) return false;
    if (!e.dev) {
        if (i2c_master_probe(bus, e.addr, I2C_TIMEOUT_MS) != ESP_OK) return false;
        i2c_device_config_t c{};
        c.dev_addr_length = I2C_ADDR_BIT_LEN_7;
        c.device_address = e.addr;
        c.scl_speed_hz = 400000;
        if (i2c_master_bus_add_device(bus, &c, &e.dev) != ESP_OK) {
            e.dev = nullptr;
            return false;
        }
    }
    // előbb a kimeneti regiszter (minden relé elenged), utána kimenetre állítás
    e.configured = reg_write(e, REG_OUT, 0) && reg_write(e, REG_CFG, 0x00);
    e.last = 0;
    return e.configured;
}

void service(Expander &e, bool wanted, std::uint8_t value, std::uint32_t now) {
    if (!wanted) {
        e.present = false;
        return;
    }
    if (!e.configured) {
        if (static_cast<std::uint32_t>(now - e.retry_ms) < RETRY_MS && e.retry_ms != 0) return;
        e.retry_ms = now ? now : 1;
        if (!attach(e)) {
            e.present = false;
            return;
        }
        web::log("INFO", "Relépanel megtalálva (0x%02X)", e.addr);
    }
    if (value != e.last || static_cast<std::uint32_t>(now - e.last_ms) >= REFRESH_MS) {
        if (reg_write(e, REG_OUT, value)) {
            e.last = value;
            e.last_ms = now;
        } else {
            e.configured = false;   // újracsatlakozás (a regiszterek is újra)
            web::log("WARN", "Relépanel (0x%02X) nem válaszol", e.addr);
        }
    }
    e.present = e.configured;
}
} // namespace

bool init() {
    relays.addr = board::RELAY_ADDR;
    ext.addr = board::RELAY_EXT_ADDR;
    gpio_config_t out{};
    out.pin_bit_mask = (1ULL << board::GUARD_GPIO) | (1ULL << board::BUZZER_GPIO);
    out.mode = GPIO_MODE_OUTPUT;
    gpio_config(&out);
    gpio_set_level(static_cast<gpio_num_t>(board::GUARD_GPIO), 0);
    gpio_set_level(static_cast<gpio_num_t>(board::BUZZER_GPIO), 0);

    gpio_config_t in{};
    for (int g : board::DI_GPIO) in.pin_bit_mask |= 1ULL << g;
    in.mode = GPIO_MODE_INPUT;
    in.pull_up_en = GPIO_PULLUP_ENABLE;   // az optó GND-re húz
    bool ok = gpio_config(&in) == ESP_OK;

    i2c_master_bus_config_t cfg{};
    cfg.i2c_port = I2C_NUM_0;
    cfg.sda_io_num = static_cast<gpio_num_t>(board::I2C_SDA);
    cfg.scl_io_num = static_cast<gpio_num_t>(board::I2C_SCL);
    cfg.clk_source = I2C_CLK_SRC_DEFAULT;
    cfg.glitch_ignore_cnt = 7;
    cfg.flags.enable_internal_pullup = true;
    if (i2c_new_master_bus(&cfg, &bus) != ESP_OK) {
        bus = nullptr;
        web::log("ERROR", "I2C busz hiba (SDA GPIO%d, SCL GPIO%d)", board::I2C_SDA, board::I2C_SCL);
        return false;
    }
    d.i2c_ok = true;
    // a relék azonnal elengednek (szoftveres újraindulás után a TCA9554 megtartaná az előző állapotot)
    if (!attach(relays)) web::log("ERROR", "A panel relé-bővítője (TCA9554, 0x%02X) nem található", board::RELAY_ADDR);
    return ok;
}

std::uint8_t read_inputs() {
    std::uint8_t v = 0;
    for (int i = 0; i < 8; ++i)
        if (gpio_get_level(static_cast<gpio_num_t>(board::DI_GPIO[i])) == 0) v = static_cast<std::uint8_t>(v | (1u << i));
    return v;
}

void write_outputs(std::uint16_t mask, bool ext_wanted, std::uint32_t now_ms) {
    service(relays, true, static_cast<std::uint8_t>(mask & 0xFF), now_ms);
    service(ext, ext_wanted, static_cast<std::uint8_t>(mask >> 8), now_ms);
    d.relay_ok = relays.present;
    d.ext_ok = ext.present;
    d.written = static_cast<std::uint16_t>((relays.present ? relays.last : 0) | ((ext.present ? ext.last : 0) << 8));
}

void guard(bool active) {
    guard_level = active ? !guard_level : false;
    gpio_set_level(static_cast<gpio_num_t>(board::GUARD_GPIO), guard_level ? 1 : 0);
}

void buzzer(bool on) { gpio_set_level(static_cast<gpio_num_t>(board::BUZZER_GPIO), on ? 1 : 0); }

Diag diag() { return d; }

} // namespace io
