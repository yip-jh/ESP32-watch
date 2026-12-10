#pragma once
#include "other/config.hpp"

#include <array>
#include <cstdint>

struct Button {
    using enum config::ButtonName;

    enum class State {
        NOT_PRESSING, ///< Inactive
        PRESSING,     /// Active for shorter than threshold
        HOLDING,      /// Active for longer than threshold
    };

    /// One-time events
    enum class Event {
        NONE,
        PRESSED,  ///< NOT_PRESSED -> PRESSED
        CLICKED,  ///< PRESSED -> NOT_PRESSED
        HELD,     ///< PRESSED -> HELD
        RELEASED, ///< HELD -> NOT_PRESSED
    };

    config::ButtonName name {};
    uint8_t pin {};

    volatile bool oldRawValue {}; ///< Raw value seen in previous update
    volatile bool newRawValue {}; ///< Current raw value set by interrupt
    unsigned long rawEdgeTime {}; ///< Time of last raw edge, for debouncing

    bool pressed {};              ///< Debounced press state
    unsigned long pressedTime {}; ///< Time of last debounced press, for hold detection

    State state {};
    Event event {};

    Button() = default;
    Button(config::ButtonName n, uint8_t pinNo) : name {n}, pin {pinNo} {}
};

/// Manages input for all buttons defined in config, processing raw values into events for
/// handling. Usage:
/// 1. Call init() in setup.
/// 2. Call update() then access button states and events using the "is" methods and handle them.
/// Each `update()` wipes the previous event.
class ButtonManager {
private:
    std::array<Button, config::BUTTON_COUNT> buttons;
    unsigned long lastActivity {0}; ///< Time of the last button event, for idle detection

    Button::State getState(config::ButtonName name) const;
    Button::Event getEvent(config::ButtonName name) const;

public:
    void init();
    void update();

    /// Time of the last button event (press, click, hold or release).
    unsigned long getLastActivity() const;

    /// Set the time of last button activity
    void setLastActivity();

    bool isPressed(config::ButtonName name) const;
    bool isClicked(config::ButtonName name) const;
    bool isHeld(config::ButtonName name) const;
    bool isReleased(config::ButtonName name) const;

    bool isNotPressing(config::ButtonName name) const;
    bool isPressing(config::ButtonName name) const;
    bool isHolding(config::ButtonName name) const;
};