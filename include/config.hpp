#pragma once
#include <cstddef>
#include <cstdint>

namespace config {
    constexpr uint32_t SERIAL_BAUD = 115200;

    constexpr size_t SHELL_LINE_MAX = 32; // max command length including terminator
    constexpr size_t SHELL_MAX_ARGS = 8;  // max space-separated args including cmd itself
    constexpr const char* SHELL_PROMPT = "> ";

    constexpr size_t MAX_PROGRAMS = 16;

    constexpr const char* WIFI_SSID = "TEST_NETWORK";
    constexpr const char* WIFI_PASSWORD = "TEST_12345678";
    constexpr size_t WIFI_MAX_CLIENTS = 16;
    constexpr unsigned long WIFI_TIMEOUT_MS = 5 * 1000; // 5 seconds
    constexpr unsigned long WIFI_RETRY_MS = 15 * 1000;  // 15 seconds
}
