#pragma once

#include "config.hpp"

#include <array>

class Screen;

/// Stores pointers to screens, added with `add()`
/// tracks the current screen in focus.
/// On `update()`, calls `update()` on the current screen and monitors its return value.
/// - If it returns "exit left" or "exit right":
///     - put the current screen out of focus
///     - put the next screen in focus
///     - return.
class ScreenManager {
private:
    std::array<Screen*, config::MAX_SCREENS> screens;
    size_t screenCount {0};
    size_t currentScreenIndex {0};

    void moveLeft();  ///< Modify `currentScreenIndex` right (wraps)
    void moveRight(); ///< Modify `currentScreenIndex` left (wraps)

public:
    /// Calls `update()` on only the current screen and gets its return value (a `Screen::Exit`).
    /// Based on the value, changes the current screen index.
    /// Calls `focus()` on a screen the first time whenever it becomes the new current screen.
    void update();

    bool add(Screen& screen); ///< Register a screen via pointer
};