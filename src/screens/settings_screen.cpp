#include "screens/settings_screen.hpp"
#include "other/sleep.hpp"

#include <algorithm>

// ======== PRIVATE METHODS ========

void SettingsScreen::onFocus() {
    init            = true;
    adjusting       = false;
    shutdownPending = false;
    field           = Field::BRIGHTNESS;
    brightness      = display.getBrightness();
}

void SettingsScreen::onUnfocus() {
    adjusting       = false;
    shutdownPending = false;
}

void SettingsScreen::adjust() {
    // Center click: cycle field
    if (buttonManager.isClicked(config::ButtonName::CENTER)) {
        field = (field == Field::BRIGHTNESS)  ? Field::ALWAYS_ON
                : (field == Field::ALWAYS_ON) ? Field::SHUTDOWN
                                              : Field::BRIGHTNESS;
    }

    // Center hold: exit adjustment mode
    if (buttonManager.isHeld(config::ButtonName::CENTER)) {
        adjusting = false;
        return;
    }

    if (field == Field::BRIGHTNESS) {
        // Left/right press (hold to repeat): decrease/increase brightness
        if (buttonManager.isPressed(config::ButtonName::LEFT) || leftRepeater.isRepeated()) {
            brightness = static_cast<uint8_t>(std::max(1, static_cast<int>(brightness) - brightnessStep));
            display.setBrightness(brightness);
        } else if (buttonManager.isPressed(config::ButtonName::RIGHT) || rightRepeater.isRepeated()) {
            brightness = static_cast<uint8_t>(std::min(255, static_cast<int>(brightness) + brightnessStep));
            display.setBrightness(brightness);
        }
    } else if (field == Field::ALWAYS_ON) {
        // Left/right press: toggle enabled/disabled (no repeat while holding)
        if (buttonManager.isPressed(config::ButtonName::LEFT) || buttonManager.isPressed(config::ButtonName::RIGHT))
            alwaysOn = !alwaysOn;
    } else {
        // holding left and right prepares shutdown
        // shutdown is only triggered when both buttons are released to prevent immediate wake on release
        if (buttonManager.isHolding(config::ButtonName::LEFT) && buttonManager.isHolding(config::ButtonName::RIGHT)) {
            shutdownPending = true;
            display.setBrightness(0);
        }
    }
}

bool SettingsScreen::isAlwaysOn() const {
    return alwaysOn;
}

// ======== PUBLIC METHODS ========

Screen::Request SettingsScreen::update() {
    leftRepeater.updateFrom(buttonManager);
    rightRepeater.updateFrom(buttonManager);

    Screen::Request request {Screen::Request::NONE};
    if (!focused)
        return request;

    // Shutdown pending: deep sleep only once every button is released
    if (shutdownPending) {
        bool anyDown {false};
        for (size_t i {0}; i < config::BUTTON_COUNT; ++i)
            if (!buttonManager.isNotPressing(config::BUTTONS[i].name))
                anyDown = true;
        if (!anyDown)
            Sleep::deep(display);
        return request;
    }

    if (!adjusting) {
        // Center hold: enter adjustment mode (always starting on brightness)
        if (buttonManager.isHeld(config::ButtonName::CENTER)) {
            adjusting = true;
            field     = Field::BRIGHTNESS;
        }
        // Left/right: exit
        else if (buttonManager.isPressed(config::ButtonName::LEFT))
            request = Screen::Request::EXIT_LEFT;
        else if (buttonManager.isPressed(config::ButtonName::RIGHT))
            request = Screen::Request::EXIT_RIGHT;
    } else
        adjust();

    return request;
}

void SettingsScreen::draw() {
    SettingsView::Info info {};
    info.field      = field;
    info.adjusting  = adjusting;
    info.brightness = brightness;
    info.alwaysOn   = alwaysOn;

    if (init) {
        init = false;
        view.init(info);
    }
    view.update(info);
}
