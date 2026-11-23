#include "button.hpp"
#include "config.hpp"

#include "Arduino.h"

#include <cstddef>

// ======== HELPERS ========

static void IRAM_ATTR onChange(void* params) {
    auto* b         = static_cast<Button*>(params);
    const bool high = digitalRead(b->pin) == HIGH;
    b->newRawValue  = high ^ config::BUTTON_ACTIVE_LOW;
}

static void updateButton(Button& b) {
    const unsigned long now {millis()};
    const bool oldRawValue            = b.oldRawValue;
    const bool newRawValue            = b.newRawValue;
    const bool oldPressed             = b.pressed;
    const Button::State previousState = b.state;

    // Update raw value
    if (oldRawValue != b.newRawValue)
        b.rawEdgeTime = now;

    // Update pressed if raw value is consistent
    else if (now - b.rawEdgeTime >= config::BUTTON_DEBOUNCE_MS) {
        b.pressed = newRawValue;
        if (!oldPressed && newRawValue)
            b.pressedTime = now;
    }

    // Update state
    b.state = (!b.pressed)                                      ? Button::State::NOT_PRESSED
              : (now - b.pressedTime >= config::BUTTON_HOLD_MS) ? Button::State::HELD
                                                                : Button::State::PRESSED;

    // Step 3: Update event
    if (!oldPressed && b.pressed)
        b.event = Button::Event::PRESSED;
    else if (oldPressed && !b.pressed)
        b.event = (previousState == Button::State::HELD) ? Button::Event::HOLD_RELEASED : Button::Event::PRESS_RELEASED;
    else if (previousState == Button::State::PRESSED && b.state == Button::State::HELD)
        b.event = Button::Event::HELD;
    else if (b.state == Button::State::HELD)
        b.event = Button::Event::HELD_DOWN;
    else
        b.event = Button::Event::NONE;

    // Step 4: Update last raw value
    b.oldRawValue = b.newRawValue;
}

// ======== PUBLIC METHODS ========

void ButtonManager::init() {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        // Set pin modes
        pinMode(config::BUTTONS[i].pin, config::BUTTON_ACTIVE_LOW ? INPUT_PULLUP : INPUT_PULLDOWN);

        // Add buttons
        buttons[i] = Button {config::BUTTONS[i].name, config::BUTTONS[i].pin};

        // Set up interrupts
        attachInterruptArg(digitalPinToInterrupt(config::BUTTONS[i].pin), onChange, (void*)&buttons[i], CHANGE);
    }
}

void ButtonManager::update() {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) updateButton(buttons[i]);
}

Button::Event ButtonManager::getEvent(config::ButtonName name) const {
    size_t index = static_cast<size_t>(name);
    if (index < config::BUTTON_COUNT)
        return buttons[index].event;
    else
        return Button::Event::NONE;
}