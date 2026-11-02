#pragma once
// A webes felület JSON API-ja, platformfüggetlenül (ESP32 httpd és PC-s tesztszerver is ezt hívja).
//   GET  /api/state   – élő állapot (vezérlő + ISOBUS + hardver)
//   GET  /api/schema  – paraméterleírás (csoportok, mértékegység, tartomány)
//   GET  /api/config  – beállítások JSON
//   POST /api/config  – beállítások importja (teljes vagy részleges JSON)
//   POST /api/param   – {"key":"rate1","value":200}
//   POST /api/cmd     – {"cmd":"master","value":1}
//   GET  /api/vt      – a virtuális terminál képernyője (Windows-program)
//   POST /api/vt/event – {"kind":"key|button|num|aux","id":5003,"act":0,"value":0}
// (a /api/pool bináris poolt a platform szolgálja ki)
#include "sprayer_app.hpp"

#include <string>

namespace app {

struct ApiResult {
    int status = 404;
    std::string body;
    const char *content_type = "application/json; charset=utf-8";
};

/// @param hw_json  a platform hardverdiagnosztikája JSON objektumként (pl. {"can_state":"RUNNING"})
/// @returns status=404, ha az útvonalat nem ez a modul kezeli
ApiResult handle_api(Shared &shared, SprayerApp *isobus, const std::string &method, const std::string &path,
                     const std::string &body, const std::string &hw_json, const char *fw_version, const char *ssid,
                     const std::string &aog_json = std::string());

std::string isobus_diag_json(const IsobusDiag &d);

} // namespace app
