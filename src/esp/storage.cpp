#include "storage.hpp"

#include "nvs.h"
#include "nvs_flash.h"

#include <memory>
#include <string>

namespace storage {
namespace {
constexpr const char *NS = "sprayer";
constexpr const char *KEY_SETTINGS = "settings";
constexpr const char *KEY_PERSIST = "persist";
} // namespace

bool init() {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        if (nvs_flash_erase() != ESP_OK) return false;
        err = nvs_flash_init();
    }
    return err == ESP_OK;
}

bool load_settings(sprayer::Settings &out) {
    out = sprayer::default_settings();
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READONLY, &h) != ESP_OK) return false;
    size_t len = 0;
    bool ok = false;
    if (nvs_get_str(h, KEY_SETTINGS, nullptr, &len) == ESP_OK && len > 2 && len < 8192) {
        std::unique_ptr<char[]> buf(new char[len]);
        if (nvs_get_str(h, KEY_SETTINGS, buf.get(), &len) == ESP_OK)
            ok = sprayer::settings_from_json(out, buf.get()) >= 0;
    }
    nvs_close(h);
    return ok;
}

bool save_settings(const sprayer::Settings &s) {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) return false;
    const std::string js = sprayer::settings_to_json(s);
    bool ok = nvs_set_str(h, KEY_SETTINGS, js.c_str()) == ESP_OK && nvs_commit(h) == ESP_OK;
    nvs_close(h);
    return ok;
}

bool load_persistent(sprayer::Persistent &out) {
    out = sprayer::Persistent{};
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READONLY, &h) != ESP_OK) return false;
    sprayer::Persistent p;
    size_t len = sizeof(p);
    bool ok = nvs_get_blob(h, KEY_PERSIST, &p, &len) == ESP_OK && len == sizeof(p) &&
              p.magic == sprayer::Persistent::MAGIC && p.version == sprayer::Persistent::VERSION;
    nvs_close(h);
    if (ok) out = p;
    return ok;
}

bool save_persistent(const sprayer::Persistent &p) {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) return false;
    bool ok = nvs_set_blob(h, KEY_PERSIST, &p, sizeof(p)) == ESP_OK && nvs_commit(h) == ESP_OK;
    nvs_close(h);
    return ok;
}

bool factory_reset() {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) return false;
    bool ok = nvs_erase_key(h, KEY_SETTINGS) != ESP_FAIL;
    ok = nvs_commit(h) == ESP_OK && ok;
    nvs_close(h);
    return ok;
}

std::vector<std::uint8_t> load_blob(const char *key) {
    std::vector<std::uint8_t> out;
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READONLY, &h) != ESP_OK) return out;
    std::size_t len = 0;
    if (nvs_get_blob(h, key, nullptr, &len) == ESP_OK && len > 0 && len < 4096) {
        out.resize(len);
        if (nvs_get_blob(h, key, out.data(), &len) != ESP_OK) out.clear();
    }
    nvs_close(h);
    return out;
}

bool save_blob(const char *key, const std::vector<std::uint8_t> &data) {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) return false;
    const bool ok = nvs_set_blob(h, key, data.data(), data.size()) == ESP_OK && nvs_commit(h) == ESP_OK;
    nvs_close(h);
    return ok;
}

} // namespace storage
