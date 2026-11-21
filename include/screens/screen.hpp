#pragma once
#include "button.hpp"
#include "display/display.hpp"

/// Interface for a screen.
/// On `update()`:
/// - Retrieves and acts on button events from the ButtonManager.
/// - Performs internal state logic.
/// - Calls display API methods from a Display.
/// The ScreenManager will call `focus()` and `unfocus()` on screen transition.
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

    virtual ~Screen() = default; ///< Default virtual destructor

    bool focused {false}; ///< Whether screen is in focus. All activity should be gated by this

public:
    virtual void focus()   = 0; ///< Perform focus enter init, then set focused to true
    virtual void unfocus() = 0; ///< Perform focus exit cleanup, then set focused to false
    virtual Exit update()  = 0;
};