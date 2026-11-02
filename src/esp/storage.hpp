#pragma once
// Tartós tárolás NVS-ben: beállítások JSON-ként (kulcs alapú, firmware-frissítésnél is megmarad),
// számlálók/tartályszint bináris blobként (magic + verzió ellenőrzéssel).
#include "sprayer/sprayer.hpp"

#include <cstdint>
#include <vector>

namespace storage {

bool init();
bool load_settings(sprayer::Settings &out);
bool save_settings(const sprayer::Settings &s);
bool load_persistent(sprayer::Persistent &out);
bool save_persistent(const sprayer::Persistent &p);
bool factory_reset();
/// Tetszőleges bináris blob (pl. AUX-N hozzárendelések).
std::vector<std::uint8_t> load_blob(const char *key);
bool save_blob(const char *key, const std::vector<std::uint8_t> &data);

} // namespace storage
