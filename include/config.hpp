#pragma once
#include <cstddef>
#include <cstdint>

namespace config {
    // ======== SERIAL ========
    constexpr uint32_t SERIAL_BAUD = 115200;

    // ======== SHELL ========
    constexpr size_t SHELL_LINE_MAX    = 32; ///< Maximum command char length, including null terminator
    constexpr size_t SHELL_MAX_ARGS    = 8;  ///< Maximum arguments in a command, including the command name
    constexpr const char* SHELL_PROMPT = "> ";

    // ======== REGISTRY ========
    constexpr size_t MAX_PROGRAMS = 16;

    // ======== WIFI ========
    constexpr const char* WIFI_SSID         = "TEST_NETWORK";
    constexpr const char* WIFI_PASSWORD     = "TEST_12345678";
    constexpr size_t WIFI_MAX_CLIENTS       = 16;
    constexpr unsigned long WIFI_TIMEOUT_MS = 5 * 1000;
    constexpr unsigned long WIFI_RETRY_MS   = 15 * 1000;

    // ======== CLOCK ========
    constexpr const char* NTP_SERVER              = "pool.ntp.org";
    constexpr const char* TZ                      = "SGT-8";
    constexpr unsigned long CLOCK_SYNC_TIMEOUT_MS = 60 * 1000;

    // ======== OTHER ========
    constexpr unsigned long UPDATE_INTERVAL_MS = 100;
}
