#include "storage.hpp"

#include "nvs.h"
#include "nvs_flash.h"

#include <memory>

namespace storage {
namespace {
constexpr const char *NS = "hydro";
}

bool init() {
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND) {
        if (nvs_flash_erase() != ESP_OK) return false;
        err = nvs_flash_init();
    }
    return err == ESP_OK;
}

bool load_text(const char *key, std::string &out) {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READONLY, &h) != ESP_OK) return false;
    size_t len = 0;
    bool ok = false;
    if (nvs_get_str(h, key, nullptr, &len) == ESP_OK && len > 0 && len < 4000) {
        std::unique_ptr<char[]> buf(new char[len]);
        if (nvs_get_str(h, key, buf.get(), &len) == ESP_OK) {
            out.assign(buf.get());
            ok = true;
        }
    }
    nvs_close(h);
    return ok;
}

bool save_text(const char *key, const std::string &text) {
    nvs_handle_t h;
    if (nvs_open(NS, NVS_READWRITE, &h) != ESP_OK) return false;
    const bool ok = nvs_set_str(h, key, text.c_str()) == ESP_OK && nvs_commit(h) == ESP_OK;
    nvs_close(h);
    return ok;
}

} // namespace storage
