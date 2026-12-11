#include "other/sleep.hpp"

#include "other/config.hpp"

#include <Arduino.h>
#include "driver/gpio.h"
#include "driver/rtc_io.h"
#include "esp_sleep.h"

#include <cstddef>

// ======== PRIVATE HELPERS ========

static gpio_num_t toGpio(uint8_t pin) {
    return static_cast<gpio_num_t>(pin);
}

// ======== PUBLIC METHODS ========

void Sleep::light(Display& display, ButtonManager& buttonManager) {
    // Turn off display
    display.setBrightness(0);

    // Set up button wake
    for (size_t i {0}; i < config::BUTTON_COUNT; ++i)
        gpio_wakeup_enable(toGpio(config::BUTTONS[i].pin),
                           config::BUTTON_ACTIVE_LOW ? GPIO_INTR_LOW_LEVEL : GPIO_INTR_HIGH_LEVEL);
    esp_sleep_enable_gpio_wakeup();

    // Sleep until wakeup
    esp_light_sleep_start();

    // Disable button wake
    for (size_t i {0}; i < config::BUTTON_COUNT; ++i)
        gpio_wakeup_disable(toGpio(config::BUTTONS[i].pin));
    esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_GPIO);

    // gpio_wakeup_enable() changes interrupt type to wakeup level, restore edge interrupts for normal use
    for (size_t i {0}; i < config::BUTTON_COUNT; ++i)
        gpio_set_intr_type(toGpio(config::BUTTONS[i].pin), GPIO_INTR_ANYEDGE);

    buttonManager.setLastActivity();
    display.setBrightness(config::TFT_BLK_DEFAULT_LEVEL);
}

void Sleep::deep(Display& display) {
    display.setBrightness(0);

    // Drive the backlight pin low and hold it so display stays off during deep sleep
    pinMode(config::TFT_BLK, OUTPUT);
    digitalWrite(config::TFT_BLK, LOW);
    gpio_hold_en(toGpio(config::TFT_BLK));

    // Keep button pull-ups active in deep sleep so button pin levels don't change and wake the chip
    esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_ON);
    for (size_t i {0}; i < config::BUTTON_COUNT; ++i) {
        pinMode(config::BUTTONS[i].pin, config::BUTTON_ACTIVE_LOW ? INPUT_PULLUP : INPUT_PULLDOWN);
        const auto pin = toGpio(config::BUTTONS[i].pin);
        if (config::BUTTON_ACTIVE_LOW) {
            rtc_gpio_pullup_en(pin);
            rtc_gpio_pulldown_dis(pin);
        } else {
            rtc_gpio_pulldown_en(pin);
            rtc_gpio_pullup_dis(pin);
        }
    }

    // Wake on any button press (pin must be an RTC pin)
    uint64_t mask {0};
    for (size_t i {0}; i < config::BUTTON_COUNT; ++i)
        mask |= (1ULL << config::BUTTONS[i].pin);
    esp_sleep_enable_ext1_wakeup_io(mask,
                                    config::BUTTON_ACTIVE_LOW ? ESP_EXT1_WAKEUP_ANY_LOW : ESP_EXT1_WAKEUP_ANY_HIGH);

    esp_deep_sleep_start();
}
