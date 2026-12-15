#pragma once
#include <string>

namespace web {
void init_log();
void log(const char *severity, const char *format, ...) __attribute__((format(printf, 2, 3)));
bool start(const std::string &wifi_password);
void confirm_running_firmware();
} // namespace web
