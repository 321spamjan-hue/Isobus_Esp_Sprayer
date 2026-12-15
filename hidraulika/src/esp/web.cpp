#include "web.hpp"

#include "app.hpp"
#include "board.hpp"
#include "io.hpp"
#include "storage.hpp"

#include "esp_event.h"
#include "esp_http_server.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"

#include <algorithm>
#include <array>
#include <cstdarg>
#include <cstdlib>
#include <cstdio>
#include <cstring>
#include <string>

#ifndef HYDRO_FW_VERSION
#define HYDRO_FW_VERSION "0.0.0-dev"
#endif

extern const char index_html_start[] asm("_binary_index_html_start");
extern const char index_html_end[] asm("_binary_index_html_end");

namespace web {
namespace {
constexpr const char *TAG = "HYDRO";
constexpr std::size_t LOG_CAPACITY = 60;
constexpr std::size_t LOG_SIZE = 140;
struct LogLine {
    std::uint32_t ms;
    char severity[8];
    char text[LOG_SIZE];
};
SemaphoreHandle_t log_lock = nullptr;
std::array<LogLine, LOG_CAPACITY> lines{};
std::size_t count = 0, head = 0;
httpd_handle_t server = nullptr;
char ssid[33] = "HIDRAULIKA";

std::string esc(const char *s) {
    std::string o;
    for (; *s; ++s) {
        if (*s == '"' || *s == '\\') o += '\\', o += *s;
        else if (static_cast<unsigned char>(*s) < 0x20) o += ' ';
        else o += *s;
    }
    return o;
}

esp_err_t send(httpd_req_t *req, const std::string &body, const char *type = "application/json; charset=utf-8",
               const char *status = nullptr) {
    if (status) httpd_resp_set_status(req, status);
    httpd_resp_set_type(req, type);
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    return httpd_resp_send(req, body.c_str(), body.size());
}

esp_err_t send_error(httpd_req_t *req, const std::string &msg) {
    return send(req, "{\"ok\":false,\"error\":\"" + esc(msg.c_str()) + "\"}", "application/json; charset=utf-8",
                "400 Bad Request");
}

bool read_body(httpd_req_t *req, std::string &out, std::size_t max = 6000) {
    if (req->content_len <= 0 || static_cast<std::size_t>(req->content_len) > max) return false;
    out.resize(req->content_len);
    std::size_t got = 0;
    int timeouts = 0;
    while (got < out.size()) {
        const int r = httpd_req_recv(req, &out[got], out.size() - got);
        if (r == HTTPD_SOCK_ERR_TIMEOUT && timeouts++ < 3) continue;
        if (r <= 0) return false;
        got += static_cast<std::size_t>(r);
    }
    return true;
}

/// "a=1&b=x" → érték (nincs URL-dekódolás: csak egyszerű kulcsokat küldünk)
std::string form_value(const std::string &body, const char *key) {
    const std::string k = std::string(key) + "=";
    std::size_t p = 0;
    while (p < body.size()) {
        std::size_t e = body.find('&', p);
        if (e == std::string::npos) e = body.size();
        if (body.compare(p, k.size(), k) == 0) return body.substr(p + k.size(), e - p - k.size());
        p = e + 1;
    }
    return "";
}

esp_err_t page_index(httpd_req_t *req) {
    httpd_resp_set_type(req, "text/html; charset=utf-8");
    httpd_resp_set_hdr(req, "Cache-Control", "no-store");
    const std::size_t len = static_cast<std::size_t>(index_html_end - index_html_start);
    return httpd_resp_send(req, index_html_start, len > 0 ? len - 1 : 0);
}

esp_err_t api_status(httpd_req_t *req) {
    std::string hyd;
    {
        auto &s = app::shared();
        std::lock_guard<std::mutex> g(s.lock);
        hyd = s.ctl.status_json(s.in);
    }
    const io::Diag io = io::diag();
    const app::BusDiag can = app::bus_diag();
    char buf[700];
    std::snprintf(buf, sizeof(buf),
                  ",\"sys\":{\"fw\":\"%s\",\"board\":\"%s\",\"ssid\":\"%s\",\"up\":%lu,\"heap\":%lu,"
                  "\"io\":{\"i2c\":%s,\"relay\":%s,\"ext\":%s,\"i2c_err\":%lu,\"written\":%u},"
                  "\"can\":{\"started\":%s,\"state\":\"%s\",\"addr\":%d,\"ctrl\":%s,\"cmds\":%u},"
                  "\"log\":%u}}",
                  HYDRO_FW_VERSION, board::NAME, ssid, static_cast<unsigned long>(app::now_ms() / 1000),
                  static_cast<unsigned long>(esp_get_free_heap_size()), io.i2c_ok ? "true" : "false",
                  io.relay_ok ? "true" : "false", io.ext_ok ? "true" : "false",
                  static_cast<unsigned long>(io.i2c_errors), static_cast<unsigned>(io.written),
                  can.started ? "true" : "false", can.state, can.address, can.controller ? "true" : "false",
                  can.commands, static_cast<unsigned>(count));
    return send(req, "{\"hyd\":" + hyd + buf);
}

esp_err_t api_config_get(httpd_req_t *req) {
    std::string text;
    {
        auto &s = app::shared();
        std::lock_guard<std::mutex> g(s.lock);
        text = hydro::config_to_text(s.ctl.config());
    }
    return send(req, text, "text/plain; charset=utf-8");
}

esp_err_t api_config_post(httpd_req_t *req) {
    std::string body;
    if (!read_body(req, body)) return send_error(req, "Hibás kérés");
    std::vector<std::string> errors;
    if (app::apply_config(body, errors)) return send(req, "{\"ok\":true}");
    std::string out = "{\"ok\":false,\"errors\":[";
    for (std::size_t i = 0; i < errors.size(); ++i) out += (i ? ",\"" : "\"") + esc(errors[i].c_str()) + "\"";
    return send(req, out + "]}");
}

esp_err_t api_hold(httpd_req_t *req) {
    std::string body;
    if (!read_body(req, body, 200)) return send_error(req, "Hibás kérés");
    const std::string c = form_value(body, "c"), t = form_value(body, "t");
    const int dir = form_value(body, "d") == "1" ? 1 : 0;
    const bool rel = form_value(body, "r") == "1";   // felengedés: azonnal megáll
    auto &s = app::shared();
    std::lock_guard<std::mutex> g(s.lock);
    const std::uint32_t now = app::now_ms();
    if (!t.empty()) {
        s.ctl.hold_test(std::atoi(t.c_str()), now);
    } else {
        int cmd = -1;
        for (int i = 0; i < hydro::CMD_COUNT; ++i)
            if (c == hydro::func_key(i)) cmd = i;
        if (cmd < 0) return send_error(req, "Ismeretlen funkció");
        if (rel) s.ctl.release(cmd, dir);
        else s.ctl.hold(cmd, dir, now);
    }
    return send(req, "{\"ok\":true}");
}

esp_err_t api_stop(httpd_req_t *req) {
    {
        auto &s = app::shared();
        std::lock_guard<std::mutex> g(s.lock);
        s.ctl.stop(app::now_ms());
    }
    log("WARN", "STOP a webes felületről");
    return send(req, "{\"ok\":true}");
}

esp_err_t api_log(httpd_req_t *req) {
    std::string out;
    if (log_lock && xSemaphoreTake(log_lock, pdMS_TO_TICKS(100)) == pdTRUE) {
        const std::size_t first = (head + LOG_CAPACITY - count) % LOG_CAPACITY;
        char buf[LOG_SIZE + 40];
        for (std::size_t i = 0; i < count; ++i) {
            const LogLine &l = lines[(first + i) % LOG_CAPACITY];
            std::snprintf(buf, sizeof(buf), "%7lu.%03lu %-5s %s\n", static_cast<unsigned long>(l.ms / 1000),
                          static_cast<unsigned long>(l.ms % 1000), l.severity, l.text);
            out += buf;
        }
        xSemaphoreGive(log_lock);
    }
    return send(req, out, "text/plain; charset=utf-8");
}

esp_err_t api_pins(httpd_req_t *req) {
    std::string out = "[";
    bool first = true;
    for (const auto &p : board::PINMAP) {
        out += first ? "" : ",";
        first = false;
        out += "[\"" + esc(p.pin) + "\",\"" + esc(p.use) + "\",\"" + esc(p.note) + "\"]";
    }
    return send(req, out + "]");
}

void delayed_restart(void *) {
    vTaskDelay(pdMS_TO_TICKS(1500));
    esp_restart();
}

esp_err_t api_restart(httpd_req_t *req) {
    log("WARN", "Újraindítás a webes felületről");
    send(req, "{\"ok\":true}");
    xTaskCreate(delayed_restart, "restart", 2048, nullptr, 4, nullptr);
    return ESP_OK;
}

esp_err_t api_wifi(httpd_req_t *req) {
    std::string body;
    if (!read_body(req, body, 100)) return send_error(req, "Hibás kérés");
    const std::string pass = form_value(body, "pass");
    if (pass.size() < 8 || pass.size() > 32) return send_error(req, "A jelszó 8–32 karakter legyen");
    for (char ch : pass)
        if (static_cast<unsigned char>(ch) < 0x21 || static_cast<unsigned char>(ch) > 0x7E)
            return send_error(req, "Csak ékezet és szóköz nélküli karakterek");
    if (!storage::save_text("wifi", pass)) return send_error(req, "Mentési hiba");
    log("WARN", "Wi-Fi jelszó módosítva – újraindítás után érvényes");
    return send(req, "{\"ok\":true}");
}

esp_err_t api_ota(httpd_req_t *req) {
    {
        auto &s = app::shared();
        std::lock_guard<std::mutex> g(s.lock);
        if (s.ctl.outputs() != 0) return send_error(req, "Frissítés előtt állítsd le a hidraulikát!");
        s.ctl.stop(app::now_ms());   // frissítés alatt semmi sem mozdulhat
    }
    const esp_partition_t *target = esp_ota_get_next_update_partition(nullptr);
    if (!target || req->content_len < 4096 || static_cast<std::size_t>(req->content_len) > target->size)
        return send_error(req, "Érvénytelen OTA fájlméret");
    log("WARN", "OTA feltöltés indul (%u bájt)", static_cast<unsigned>(req->content_len));
    esp_ota_handle_t handle = 0;
    esp_err_t err = esp_ota_begin(target, OTA_SIZE_UNKNOWN, &handle);
    if (err != ESP_OK) return send_error(req, "OTA indítás sikertelen");
    std::array<char, 2048> buffer{};
    std::array<unsigned char, 36> prefix{};
    std::size_t prefix_count = 0;
    int left = req->content_len;
    bool validated = false;
    int timeouts = 0;
    while (left > 0) {
        const int amount = httpd_req_recv(req, buffer.data(), std::min<int>(buffer.size(), left));
        if (amount == HTTPD_SOCK_ERR_TIMEOUT && timeouts++ < 5) continue;
        if (amount <= 0) {
            err = ESP_FAIL;
            break;
        }
        timeouts = 0;
        if (!validated) {
            // alkalmazás-kép: app descriptor magic a 32. bájton (a FULL_0x0.bin itt elutasítva)
            const std::size_t copied = std::min<std::size_t>(prefix.size() - prefix_count, amount);
            std::memcpy(prefix.data() + prefix_count, buffer.data(), copied);
            prefix_count += copied;
            if (prefix_count == prefix.size()) {
                static const unsigned char MAGIC[] = {0x32, 0x54, 0xCD, 0xAB};
                if (prefix[0] != 0xE9 || std::memcmp(prefix.data() + 32, MAGIC, 4) != 0) {
                    err = ESP_ERR_INVALID_ARG;
                    break;
                }
                validated = true;
                err = esp_ota_write(handle, prefix.data(), prefix.size());
                if (err == ESP_OK && static_cast<std::size_t>(amount) > copied)
                    err = esp_ota_write(handle, buffer.data() + copied, amount - copied);
                if (err != ESP_OK) break;
            }
        } else {
            err = esp_ota_write(handle, buffer.data(), amount);
            if (err != ESP_OK) break;
        }
        left -= amount;
    }
    if (!validated) err = ESP_ERR_INVALID_ARG;
    if (err != ESP_OK || left != 0) {
        esp_ota_abort(handle);
        log("ERROR", "OTA hiba 0x%x, hiányzó %d bájt", err, left);
        return send_error(req, "Hibás vagy nem OTA alkalmazás BIN (a FULL_0x0.bin ide nem tölthető fel)");
    }
    if (esp_ota_end(handle) != ESP_OK) return send_error(req, "A firmware kép ellenőrzése sikertelen");
    if (esp_ota_set_boot_partition(target) != ESP_OK) return send_error(req, "Boot partíció váltás sikertelen");
    log("INFO", "OTA kész, újraindítás");
    send(req, "{\"ok\":true,\"message\":\"OTA sikeres, újraindulás...\"}");
    xTaskCreate(delayed_restart, "ota_restart", 2048, nullptr, 4, nullptr);
    return ESP_OK;
}
} // namespace

void init_log() {
    if (!log_lock) log_lock = xSemaphoreCreateMutex();
}

void log(const char *severity, const char *format, ...) {
    char text[LOG_SIZE] = {0};
    va_list args;
    va_start(args, format);
    std::vsnprintf(text, sizeof(text), format, args);
    va_end(args);
    ESP_LOGI(TAG, "[%s] %s", severity, text);
    if (!log_lock || xSemaphoreTake(log_lock, pdMS_TO_TICKS(50)) != pdTRUE) return;
    LogLine &l = lines[head];
    l.ms = app::now_ms();
    std::snprintf(l.severity, sizeof(l.severity), "%s", severity);
    std::snprintf(l.text, sizeof(l.text), "%s", text);
    head = (head + 1) % LOG_CAPACITY;
    if (count < LOG_CAPACITY) ++count;
    xSemaphoreGive(log_lock);
}

bool start(const std::string &wifi_password) {
    std::uint8_t mac[6]{};
    esp_read_mac(mac, ESP_MAC_WIFI_SOFTAP);
    std::snprintf(ssid, sizeof(ssid), "HIDRAULIKA-%02X%02X", mac[4], mac[5]);
    esp_err_t err = esp_netif_init();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) return false;
    err = esp_event_loop_create_default();
    if (err != ESP_OK && err != ESP_ERR_INVALID_STATE) return false;
    if (!esp_netif_create_default_wifi_ap()) return false;
    wifi_init_config_t wi = WIFI_INIT_CONFIG_DEFAULT();
    if (esp_wifi_init(&wi) != ESP_OK) return false;
    wifi_config_t conf{};
    const std::size_t ssid_len = std::strlen(ssid);
    std::memcpy(conf.ap.ssid, ssid, ssid_len);
    conf.ap.ssid_len = ssid_len;
    std::snprintf(reinterpret_cast<char *>(conf.ap.password), sizeof(conf.ap.password), "%s", wifi_password.c_str());
    conf.ap.channel = 11;   // a permetezővezérlő AP-ja a 6-oson
    conf.ap.max_connection = 3;
    conf.ap.authmode = WIFI_AUTH_WPA2_PSK;
    if (esp_wifi_set_mode(WIFI_MODE_AP) != ESP_OK || esp_wifi_set_config(WIFI_IF_AP, &conf) != ESP_OK ||
        esp_wifi_start() != ESP_OK)
        return false;

    httpd_config_t cfg = HTTPD_DEFAULT_CONFIG();
    cfg.stack_size = 8192;
    cfg.max_uri_handlers = 16;
    cfg.recv_wait_timeout = 20;
    cfg.send_wait_timeout = 15;
    cfg.lru_purge_enable = true;
    if (httpd_start(&server, &cfg) != ESP_OK) return false;
    struct Route {
        const char *uri;
        httpd_method_t method;
        esp_err_t (*fn)(httpd_req_t *);
    };
    static const Route routes[] = {
        {"/", HTTP_GET, page_index},
        {"/api/status", HTTP_GET, api_status},
        {"/api/config", HTTP_GET, api_config_get},
        {"/api/config", HTTP_POST, api_config_post},
        {"/api/hold", HTTP_POST, api_hold},
        {"/api/stop", HTTP_POST, api_stop},
        {"/api/log", HTTP_GET, api_log},
        {"/api/pins", HTTP_GET, api_pins},
        {"/api/wifi", HTTP_POST, api_wifi},
        {"/api/ota", HTTP_POST, api_ota},
        {"/api/restart", HTTP_POST, api_restart},
    };
    for (const auto &r : routes) {
        httpd_uri_t u{};
        u.uri = r.uri;
        u.method = r.method;
        u.handler = r.fn;
        if (httpd_register_uri_handler(server, &u) != ESP_OK) return false;
    }
    ESP_LOGW(TAG, "Wi-Fi AP: %s  cím: http://192.168.4.1", ssid);
    log("INFO", "Wi-Fi AP és webszerver kész: %s", ssid);
    return true;
}

void confirm_running_firmware() {
    const esp_partition_t *running = esp_ota_get_running_partition();
    esp_ota_img_states_t state = ESP_OTA_IMG_UNDEFINED;
    if (running && esp_ota_get_state_partition(running, &state) == ESP_OK && state == ESP_OTA_IMG_PENDING_VERIFY) {
        const esp_err_t e = esp_ota_mark_app_valid_cancel_rollback();
        log(e == ESP_OK ? "INFO" : "ERROR", "Új firmware jóváhagyva: %s", esp_err_to_name(e));
    }
}

} // namespace web
