#pragma once
#include "button.hpp"
#include "display/display.hpp"

/// Interface for a screen.
/// On `update()`:
/// - Retrieves and acts on button events from a ButtonManager.
/// - Calls display API methods from a Display.
class Screen {
public:
    enum class Exit {
        LEFT,
        NONE,
        RIGHT,
    };

protected:
    const ButtonManager& buttonManager;
    Display& display;
    Screen(ButtonManager& bm, Display& d) : buttonManager {bm}, display {d} {}

    virtual ~Screen() = default; // Default virtual destructor

public:
    virtual void focus()  = 0;
    virtual Exit update() = 0;
};