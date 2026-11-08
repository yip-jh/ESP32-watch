#include "button.hpp"
#include "config.hpp"
#include "Arduino.h"

// ======== HELPERS ========

static volatile bool rawValues[config::BUTTON_COUNT] {};

static void IRAM_ATTR onChange(void* arg) {
    const int i         = (int)(intptr_t)arg;
    const bool rawValue = digitalRead(config::BUTTONS[i].pin) == HIGH;
    rawValues[i]        = rawValue ^ config::BUTTON_ACTIVE_LOW;
}

static void updateButton(Button& b) {
    const unsigned long now {millis()};
    const bool oldRawValue = b.rawValue;
    const bool oldPressed  = b.pressed;

    // Update raw value
    const bool newRawValue = rawValues[b.index];
    b.rawValue             = newRawValue;
    if (oldRawValue != newRawValue) b.rawEdgeTime = now;

    // Update pressed if raw value is consistent
    else if (now - b.rawEdgeTime >= config::BUTTON_DEBOUNCE_MS) {
        b.pressed = newRawValue;
        if (!oldPressed && newRawValue) b.pressedTime = now;
    }

    // Update state
    if (!b.pressed) b.state = Button::State::NOT_PRESSED;
    else {
        b.state = Button::State::PRESSED;
        if (now - b.pressedTime > config::BUTTON_HOLD_MS) b.state = Button::State::HELD;
    }

    // Step 3: Update event
    if (b.state == Button::State::HELD) b.event = Button::Event::HELD;
    else if (!oldPressed && b.pressed) b.event = Button::Event::PRESSED;
    else if (oldPressed && !b.pressed) b.event = Button::Event::RELEASED;
    else b.event = Button::Event::NONE;
}

// ======== PUBLIC METHODS ========

void ButtonManager::init() {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        pinMode(config::BUTTONS[i].pin, INPUT_PULLUP);   // Set pin modes
        buttons[i] = Button(config::BUTTONS[i].name, i); // Add buttons
        attachInterruptArg(
            // Set up interrupts
            digitalPinToInterrupt(config::BUTTONS[i].pin),
            onChange,
            (void*)(intptr_t)i,
            CHANGE);
    }
}

void ButtonManager::update() {
    for (auto& button : buttons) updateButton(button);
}

Button::Event ButtonManager::getEvent(config::ButtonName name) {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i)
        if (config::BUTTONS[i].name == name) return buttons[i].event;
    return Button::Event::NONE;
}