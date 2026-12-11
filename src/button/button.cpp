#include "button/button.hpp"
#include "other/config.hpp"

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
    const bool oldRawValue       = b.oldRawValue;
    const bool newRawValue       = b.newRawValue;
    const bool oldPressed        = b.pressed;
    const Button::State oldState = b.state;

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
    b.state = (!b.pressed)                                     ? Button::State::NOT_PRESSING
              : (now - b.pressedTime < config::BUTTON_HOLD_MS) ? Button::State::PRESSING
                                                               : Button::State::HOLDING;

    // One-time events on state transitions
    if (oldState == Button::State::NOT_PRESSING && b.state == Button::State::PRESSING)
        b.event = Button::Event::PRESSED;
    else if (oldState == Button::State::PRESSING && b.state == Button::State::NOT_PRESSING)
        b.event = Button::Event::CLICKED;
    else if (oldState == Button::State::PRESSING && b.state == Button::State::HOLDING)
        b.event = Button::Event::HELD;
    else if (oldState == Button::State::HOLDING && b.state == Button::State::NOT_PRESSING)
        b.event = Button::Event::RELEASED;
    else
        b.event = Button::Event::NONE;

    b.oldRawValue = b.newRawValue;
}

// ======== PRIVATE METHODS ========

Button::State ButtonManager::getState(config::ButtonName name) const {
    const size_t index = static_cast<size_t>(name);
    if (index < config::BUTTON_COUNT)
        return buttons[index].state;
    else
        return Button::State::NOT_PRESSING;
}

Button::Event ButtonManager::getEvent(config::ButtonName name) const {
    size_t index = static_cast<size_t>(name);
    if (index < config::BUTTON_COUNT)
        return buttons[index].event;
    else
        return Button::Event::NONE;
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

    // Without this, idle fires immediately after deep sleep
    // because millis() continues during deep sleep
    setLastActivity();
}

void ButtonManager::update() {
    for (size_t i = 0; i < config::BUTTON_COUNT; ++i) {
        updateButton(buttons[i]);
        if (buttons[i].state != Button::State::NOT_PRESSING)
            setLastActivity();
    }
}

unsigned long ButtonManager::getLastActivity() const {
    return lastActivity;
}

void ButtonManager::setLastActivity() {
    lastActivity = millis();
}

bool ButtonManager::isPressed(config::ButtonName name) const {
    return ButtonManager::getEvent(name) == Button::Event::PRESSED;
}

bool ButtonManager::isClicked(config::ButtonName name) const {
    return ButtonManager::getEvent(name) == Button::Event::CLICKED;
}

bool ButtonManager::isHeld(config::ButtonName name) const {
    return ButtonManager::getEvent(name) == Button::Event::HELD;
}

bool ButtonManager::isReleased(config::ButtonName name) const {
    return ButtonManager::getEvent(name) == Button::Event::RELEASED;
}

bool ButtonManager::isNotPressing(config::ButtonName name) const {
    return ButtonManager::getState(name) == Button::State::NOT_PRESSING;
}

bool ButtonManager::isPressing(config::ButtonName name) const {
    return ButtonManager::getState(name) == Button::State::PRESSING;
}

bool ButtonManager::isHolding(config::ButtonName name) const {
    return ButtonManager::getState(name) == Button::State::HOLDING;
}