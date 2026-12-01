#pragma once

#include "other/config.hpp"

#include <array>

class Screen;

/// Stores pointers to screens, added with `add()`, and puts screens in and out of focus.
class ScreenManager {
private:
    std::array<Screen*, config::MAX_SCREENS> screens;
    size_t screenCount {0};
    size_t currentScreenIndex {0};

public:
    /// Calls `update()` on the current screen. If screen `update()` returns "Exit::LEFT" or "Exit::RIGHT":
    /// - Calls `unfocus()` on current screen.
    /// - Calls `focus()` on next screen.
    void update();

    bool add(Screen& screen); ///< Register a screen through its pointer.
};