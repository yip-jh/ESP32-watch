#pragma once
#include "button/button.hpp"

/// Interface for a screen.
/// On `update()`:
/// - Retrieves and acts on button events from the ButtonManager.
/// - Performs internal state logic.
/// The ScreenManager will call `focus()` and `unfocus()` on screen transition,
/// update screens and call `draw()` on necessary screens.
class Screen {
public:
    enum class Request {
        NONE,
        EXIT_LEFT,
        EXIT_RIGHT,
        FORCE_CURRENT,
        OVERLAY,
    };

protected:
    const ButtonManager& buttonManager;
    Screen(ButtonManager& bm) : buttonManager {bm} {}

    virtual ~Screen() = default; ///< Default virtual destructor

    bool focused {false}; ///< Whether screen is in focus. Set by focus()/unfocus(), read by update()

    virtual void onFocus()   = 0; ///< Focus enter init, called by focus() after focused is set to true
    virtual void onUnfocus() = 0; ///< Focus exit cleanup, called by unfocus() after focused is set to false

public:
    virtual void focus() final {
        focused = true;
        onFocus();
    }

    virtual void unfocus() final {
        focused = false;
        onUnfocus();
    }

    virtual Request update() = 0;

    virtual void draw() = 0;
};
