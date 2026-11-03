#pragma once
// Beállítások kezelése a generált paramétertábla (params_gen.hpp) alapján.
// Hordozható kód: ESP-IDF és PC (teszt/szimuláció) alatt is fordul.
#include "sprayer/params_gen.hpp"

#include <cstdint>
#include <string>

namespace sprayer {

Settings default_settings();

/// Paraméter keresése kulcs alapján. -1, ha nincs ilyen.
int param_find(const char *key);

/// Számszerű érték (enum/bool/int is float-ként). Str típusnál 0.
float param_get(const Settings &s, std::uint16_t id);
const char *param_get_str(const Settings &s, std::uint16_t id);

/// Érték beírása tartományra vágással és lépésközre kerekítéssel.
/// Nem futtatja a normalize() mellékhatásait, ezt a hívó végzi (apply_param).
bool param_set(Settings &s, std::uint16_t id, float value);
bool param_set_str(Settings &s, std::uint16_t id, const char *value);

/// Egy paraméter módosítása + a függő értékek rendbetétele. Igazat ad, ha bármi változott.
bool apply_param(Settings &s, std::uint16_t id, float value);

/// Összefüggések kikényszerítése (tartományok, sebességküszöbök, szakaszszélességek).
/// changed_id: az éppen módosított paraméter (-1 = teljes ellenőrzés).
void normalize(Settings &s, int changed_id = -1);

/// Munkaszélesség egyenlő elosztása a szakaszok között cm-re kerekítve; a kerekítési
/// maradékot a középső szakasz kapja, így az összeg pontosan kiadja a munkaszélességet.
void equalize_sections(Settings &s);
float section_width_sum(const Settings &s);
bool section_widths_ok(const Settings &s);

float preset_rate(const Settings &s);
int section_count(const Settings &s);

std::string settings_to_json(const Settings &s);
/// Lapos JSON objektum beolvasása ({"kulcs":érték,...}). Ismeretlen kulcsot kihagy.
/// Visszaad: az alkalmazott kulcsok száma, hiba esetén -1.
int settings_from_json(Settings &s, const char *json, std::string *error = nullptr);
/// A web felület űrlapjaihoz: csoportok + paraméterek leírása.
std::string schema_json();
/// Ugyanez darabokban (a vezérlő így részletekben küldi – kevés szabad RAM mellett nem kell egyben
/// felépíteni a ~35 kB-os választ): fej + paraméterenként egy elem + zárás.
std::string schema_head_json();
std::string schema_param_json(std::uint16_t index);
const char *schema_tail_json();

/// A TC eszközleíró (DDOP) szempontjából lényeges mezők ellenőrzőösszege.
/// Változásakor a DDOP-t újra kell tölteni a TC-re.
std::uint32_t ddop_relevant_hash(const Settings &s);

/// "a.b.c.d" IPv4 cím értelmezése.
bool parse_ipv4(const char *text, std::uint8_t out[4]);

/// Egyszerű JSON segédek (a status/config JSON-hoz).
std::string json_escape(const char *text);

} // namespace sprayer
