#pragma once
#include <string>

namespace storage {
bool init();
bool load_text(const char *key, std::string &out);
bool save_text(const char *key, const std::string &text);
} // namespace storage
