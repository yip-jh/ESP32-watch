#pragma once
#include <cstddef>
#include <cstdint>
#include <iterator>

namespace config {
    // ======== DISPLAY ========
    inline constexpr int16_t TFT_WIDTH  = 240;
    inline constexpr int16_t TFT_HEIGHT = 240;

    // XIAO ESP32S3 Plus               GPIO    DX
    inline constexpr uint8_t TFT_SCL = 1; ///< D0
    inline constexpr uint8_t TFT_SDA = 2; ///< D1
    inline constexpr uint8_t TFT_RES = 3; ///< D2
    inline constexpr uint8_t TFT_DC  = 4; ///< D3
    inline constexpr uint8_t TFT_CS  = 5; ///< D4
    inline constexpr uint8_t TFT_BLK = 6; ///< D5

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

    /// Warning: Button pins must be RTC pins for them to wake the chip from deep sleep
    struct ButtonConfig {
        ButtonName name;
        uint8_t pin;
    };

    inline constexpr ButtonConfig BUTTONS[] = {
        //                 GPIO       DX
        {ButtonName::LEFT, 9},   ///< D10
        {ButtonName::CENTER, 8}, ///< D9
        {ButtonName::RIGHT, 7},  ///< D8
    };

    inline constexpr size_t BUTTON_COUNT              = std::size(BUTTONS);
    inline constexpr bool BUTTON_ACTIVE_LOW           = true;
    inline constexpr unsigned long BUTTON_DEBOUNCE_MS = 20;
    inline constexpr unsigned long BUTTON_HOLD_MS     = 500;
    inline constexpr unsigned long REPEAT_INTERVAL_MS = 100;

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
    inline constexpr const char* NTP_SERVER = "pool.ntp.org";
    inline constexpr const char* TZ         = "SGT-8";

    // ======== BLE ========
    inline constexpr const char* BLE_DEVICE_NAME  = "My Watch";
    inline constexpr const char* BLE_MANUFACTURER = "Seeed";
    inline constexpr uint8_t BLE_BATTERY_LEVEL    = 100; ///< Cosmetic, never changes

    // ======== STOPWATCH ========
    inline constexpr size_t STOPWATCH_MAX_LAPS         = 100;
    inline constexpr unsigned long STOPWATCH_MAX_HOURS = 100;

    // ======== TIMER ========
    inline constexpr unsigned long TIMER_MAX_HOURS = 100; ///< Max time 99:59:59

    // ======== LOOP ========
    inline constexpr unsigned long UPDATE_INTERVAL_MS = 100; ///< Max time 99:59:59.999

    // ======== POWER ========

    /// Time without button input before turning the screen off and entering light sleep
    inline constexpr unsigned long IDLE_SLEEP_MS = 60 * 1000;

    // ======== DISPLAY ========

    /// Width/height of tiles used to track dirty regions.
    inline constexpr int TILE_SIZE = 16;

    /// Maximum chars in a single line of framebuffer-printed text in one Framebuffer::print() call
    inline constexpr size_t MAX_PRINT_LINE_LENGTH = 255;
    /// Maximum chars for the entire text (all lines) printed in one Framebuffer::print() call
    inline constexpr size_t MAX_PRINT_TEXT_LENGTH = 255;

    inline constexpr int MIN_YEAR          = 2000;
    inline constexpr int MAX_YEAR          = 2099;
    inline constexpr bool DEFAULT_USE_24HR = false;
}
