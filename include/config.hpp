#pragma once
#include <cstddef>
#include <cstdint>
#include <iterator>

namespace config {
    // ======== DISPLAY ========
    inline constexpr int16_t TFT_WIDTH  = 240;
    inline constexpr int16_t TFT_HEIGHT = 240;

    inline constexpr uint8_t TFT_SCK  = 4;
    inline constexpr uint8_t TFT_MOSI = 16;
    inline constexpr uint8_t TFT_CS   = 18;
    inline constexpr uint8_t TFT_DC   = 5;
    inline constexpr uint8_t TFT_RST  = 17;
    inline constexpr uint8_t TFT_BLK  = 19;

    inline constexpr uint8_t TFT_ROTATION          = 2;
    inline constexpr uint8_t TFT_BLK_DEFAULT_LEVEL = 80;

    // ======== SCREENS ========
    inline constexpr uint8_t MAX_SCREENS = 16;

    // ======== BUTTON ========
    enum class ButtonName {
        LEFT,
        CENTER,
        RIGHT,
    };

    struct ButtonConfig {
        ButtonName name;
        uint8_t pin;
    };

    inline constexpr ButtonConfig BUTTONS[] = {
        {ButtonName::LEFT, 21},
        {ButtonName::CENTER, 22},
        {ButtonName::RIGHT, 23},
    };

    inline constexpr size_t BUTTON_COUNT              = std::size(BUTTONS);
    inline constexpr bool BUTTON_ACTIVE_LOW           = true;
    inline constexpr unsigned long BUTTON_DEBOUNCE_MS = 20;
    inline constexpr unsigned long BUTTON_HOLD_MS     = 1000;

    // ======== SERIAL ========
    inline constexpr uint32_t SERIAL_BAUD = 115200;

    // ======== SHELL ========
    inline constexpr size_t SHELL_LINE_MAX    = 32; ///< Maximum command char length, incl. \0
    inline constexpr size_t SHELL_MAX_ARGS    = 8;  ///< Maximum arguments in a command, incl. name
    inline constexpr const char* SHELL_PROMPT = "> ";

    // ======== REGISTRY ========
    inline constexpr size_t MAX_PROGRAMS = 16;

    // ======== WIFI ========
    constexpr const char* WIFI_SSID         = "TEST_NETWORK";
    constexpr const char* WIFI_PASSWORD     = "TEST_12345678";
    constexpr size_t WIFI_MAX_CLIENTS       = 16;
    constexpr unsigned long WIFI_TIMEOUT_MS = 5 * 1000;
    constexpr unsigned long WIFI_RETRY_MS   = 15 * 1000;

    // ======== CLOCK ========
    inline constexpr const char* NTP_SERVER              = "pool.ntp.org";
    inline constexpr const char* TZ                      = "SGT-8";
    inline constexpr unsigned long CLOCK_SYNC_TIMEOUT_MS = 60 * 1000;

    // ======== BLE ========
    inline constexpr const char* BLE_DEVICE_NAME  = "My Watch";
    inline constexpr const char* BLE_MANUFACTURER = "Espressif";
    inline constexpr uint8_t BLE_BATTERY_LEVEL    = 100; ///< Cosmetic, never changes

    // ======== STOPWATCH ========
    inline constexpr size_t STOPWATCH_MAX_LAPS = 5;

    // ======== OTHER ========
    inline constexpr unsigned long UPDATE_INTERVAL_MS = 100;
}
