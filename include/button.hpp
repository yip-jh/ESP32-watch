#pragma once
#include "config.hpp"
#include <array>

struct Button {
    enum class State {
        NOT_PRESSED,
        PRESSED,
        HELD,
    };

    enum class Event {
        NONE,
        PRESSED,
        HELD,
        RELEASED,
    };

    config::ButtonName name {};
    size_t index {};

    bool rawValue {};             ///< Last raw sampled value
    unsigned long rawEdgeTime {}; ///< Time of last raw edge, for debouncing

    bool pressed {};              ///< Debounced press state
    unsigned long pressedTime {}; ///< Time of last debounced press, for hold detection

    State state {};
    Event event {};

    Button() = default;
    Button(config::ButtonName n, size_t idx) : name {n}, index {idx} {}
};

/// Manages input for all buttons defined in config, processing raw values into events for
/// handling. Usage:
/// 1. Call init() in setup.
/// 2. Call update() then access button events using `getEvent(name)` and handle them.
/// Each `update()` wipes the previous event.
class ButtonManager {
private:
    std::array<Button, config::BUTTON_COUNT> buttons;

public:
    void init();
    void update();
    Button::Event getEvent(config::ButtonName name);
};