#pragma once

#include "other/config.hpp"
#include "display/display.hpp"

#include <array>

class Screen;
class Display;
enum Screen::Request;

/// Stores pointers to screens, added with `add()`.
/// On `update()`, updates all screens, then
/// puts screens in and out of focus and requests screen draws.
class ScreenManager {
private:
    std::array<Screen*, config::MAX_SCREENS> screens;
    std::array<Screen::Request, config::MAX_SCREENS> requests;
    size_t screenCount {0};
    size_t currentScreenIndex {0};

public:
    /// Updates all screens in order.
    /// FORCE_CURRENT by current screen takes precedence, otherwise the first one encountered.
    /// Draws the new screen first, then any overlays.
    void update();

    bool add(Screen& screen); ///< Register a screen through its pointer.
};