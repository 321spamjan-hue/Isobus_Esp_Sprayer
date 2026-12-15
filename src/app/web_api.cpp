#include "web_api.hpp"

#include "sprayer/nozzles.hpp"

#include <cstdio>

namespace app {
namespace {
ApiResult ok(std::string body) {
    ApiResult r;
    r.status = 200;
    r.body = std::move(body);
    return r;
}
ApiResult error(const std::string &msg) {
    ApiResult r;
    r.status = 400;
    r.body = "{\"ok\":false,\"error\":\"" + sprayer::json_escape(msg.c_str()) + "\"}";
    return r;
}
const char *b(bool v) { return v ? "true" : "false"; }
} // namespace

std::string isobus_diag_json(const IsobusDiag &d) {
    char buf[600];
    std::snprintf(buf, sizeof(buf),
                  "{\"claimed\":%s,\"address\":%d,\"vt_found\":%s,\"vt_connected\":%s,\"vt_w\":%u,\"vt_h\":%u,"
                  "\"sk_w\":%u,\"sk_h\":%u,\"phys_keys\":%u,\"virt_keys\":%u,\"vt_version\":%d,\"tc_found\":%s,"
                  "\"tc_connected\":%s,\"ddop_uploads\":%u,\"vt_sent\":%u,\"vt_failed\":%u,\"page\":\"%s\","
                  "\"keys\":[%u,%u,%u]}",
                  b(d.address_claimed), d.address, b(d.vt_found), b(d.vt_connected), d.vt_width, d.vt_height,
                  d.vt_softkey_w, d.vt_softkey_h, d.vt_phys_keys, d.vt_virt_keys, d.vt_version, b(d.tc_found),
                  b(d.tc_connected), d.ddop_uploads, d.vt_cmd_sent, d.vt_cmd_failed,
                  sprayer::json_escape(d.page.c_str()).c_str(), d.vt_key_pressed, d.vt_key_held, d.vt_key_released);
    return buf;
}

ApiResult handle_api(Shared &shared, SprayerApp *isobus, const std::string &method, const std::string &path,
                     const std::string &body, const std::string &hw_json, const char *fw_version, const char *ssid,
                     const std::string &aog_json) {
    if (method == "GET" && path == "/api/state") {
        std::string st, cfg, noz;
        {
            std::lock_guard<std::mutex> g(shared.lock);
            st = shared.core.status_json();
            noz = sprayer::nozzles_json(shared.core.settings());
        }
        const IsobusDiag d = isobus ? isobus->diag() : IsobusDiag{};
        return ok("{\"status\":" + st + ",\"noz_list\":" + noz + ",\"isobus\":" + isobus_diag_json(d) +
                  ",\"aux\":" + (isobus ? isobus->aux_json() : std::string("{}")) +
                  (aog_json.empty() ? std::string() : ",\"aog\":" + aog_json) + ",\"hw\":" +
                  (hw_json.empty() ? std::string("{}") : hw_json) + ",\"fw\":\"" + sprayer::json_escape(fw_version) +
                  "\",\"ssid\":\"" + sprayer::json_escape(ssid) + "\"}");
    }
    if (method == "GET" && path == "/api/schema") return ok(sprayer::schema_json());
    if (method == "GET" && path == "/api/config") {
        std::lock_guard<std::mutex> g(shared.lock);
        return ok(sprayer::settings_to_json(shared.core.settings()));
    }
    if (method == "POST" && path == "/api/config") {
        std::string err;
        int applied = 0;
        {
            std::lock_guard<std::mutex> g(shared.lock);
            sprayer::Settings s = shared.core.settings();
            applied = sprayer::settings_from_json(s, body.c_str(), &err);
            if (applied > 0) shared.core.replace_settings(s);
        }
        if (applied < 0) return error(err);
        return ok("{\"ok\":true,\"applied\":" + std::to_string(applied) + "}");
    }
    if (method == "POST" && path == "/api/param") {
        std::string key, sval;
        if (!sprayer::json_get_string(body.c_str(), "key", key)) return error("Hiányzó 'key'");
        const int id = sprayer::param_find(key.c_str());
        if (id < 0) return error("Ismeretlen paraméter: " + key);
        bool done = false;
        std::string cfg;
        {
            std::lock_guard<std::mutex> g(shared.lock);
            if (sprayer::PARAMS[id].kind == sprayer::ParamKind::Str) {
                done = sprayer::json_get_string(body.c_str(), "value", sval) &&
                       shared.core.set_param_str(static_cast<std::uint16_t>(id), sval.c_str());
            } else {
                double v = 0;
                done = sprayer::json_get_number(body.c_str(), "value", v);
                if (done) shared.core.set_param(static_cast<std::uint16_t>(id), static_cast<float>(v));
            }
            cfg = sprayer::settings_to_json(shared.core.settings());
        }
        if (!done) return error("Érvénytelen érték");
        return ok("{\"ok\":true,\"config\":" + cfg + "}");
    }
    if (method == "GET" && path == "/api/vt") {
        if (!isobus) return error("Nincs virtuális terminál");
        return ok(isobus->virtual_vt_json());
    }
    if (method == "POST" && path == "/api/vt/event") {
        if (!isobus) return error("Nincs virtuális terminál");
        std::string kind;
        double id = 0, act = 0, value = 0;
        if (!sprayer::json_get_string(body.c_str(), "kind", kind) || !sprayer::json_get_number(body.c_str(), "id", id))
            return error("Hiányzó 'kind' / 'id'");
        sprayer::json_get_number(body.c_str(), "act", act);
        sprayer::json_get_number(body.c_str(), "value", value);
        if (id < 0 || id > 65535 || act < 0 || act > 3 || value < 0) return error("Érvénytelen esemény");
        if (!isobus->virtual_vt_event(kind, static_cast<std::uint16_t>(id), static_cast<std::uint8_t>(act),
                                      static_cast<std::uint32_t>(value)))
            return error("Ismeretlen esemény: " + kind);
        return ok("{\"ok\":true}");
    }
    if (method == "GET" && path == "/api/hydro") return ok(isobus ? isobus->hydro_json() : std::string("{\"link\":false}"));
    if (method == "POST" && path == "/api/hydro/hold") {
        if (!isobus) return error("Nincs ISOBUS");
        std::string key;
        double d = 0, r = 0;
        if (!sprayer::json_get_string(body.c_str(), "c", key)) return error("Hiányzó 'c'");
        sprayer::json_get_number(body.c_str(), "d", d);
        sprayer::json_get_number(body.c_str(), "r", r);
        if (!isobus->hydro_hold(key, d > 0.5 ? 1 : 0, r > 0.5)) return error("Ismeretlen funkció: " + key);
        return ok("{\"ok\":true}");
    }
    if (method == "POST" && path == "/api/hydro/stop") {
        if (isobus) isobus->hydro_stop();
        return ok("{\"ok\":true}");
    }
    if (method == "POST" && path == "/api/cmd") {
        std::string cmd, err;
        if (!sprayer::json_get_string(body.c_str(), "cmd", cmd)) return error("Hiányzó 'cmd'");
        double v = 0;
        sprayer::json_get_number(body.c_str(), "value", v);
        bool done = false;
        {
            std::lock_guard<std::mutex> g(shared.lock);
            done = sprayer::apply_command(shared.core, cmd, v, err);
        }
        if (!done) return error(err);
        return ok("{\"ok\":true}");
    }
    return ApiResult{};
}

} // namespace app
