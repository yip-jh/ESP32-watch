#pragma once
#include "screens/screen.hpp"
#include "button/repeater.hpp"
#include "views/settings_view.hpp"
#include "display/display.hpp"
#include "other/config.hpp"

#include <cstdint>

/// Settings screen.
/// Controls:
/// - When focused and not adjusting:
///     - press left/right to change screen.
///     - hold middle button to enter adjustment mode.
/// - In adjustment mode (always starting on brightness):
///     - click middle button to cycle field (brightness / always on / shutdown).
///     - on brightness: press/hold left/right to decrease/increase backlight brightness
///     - on always on: press left/right to toggle enabled/disabled (disabled by default)
///     - on shutdown: hold left + right to shut down (wake on any button)
///     - hold middle button to exit adjustment mode.
class SettingsScreen : public Screen {
public:
    using Field = SettingsView::Field;

private:
    Display& display;
    Framebuffer& fb;
    SettingsView view;
    bool init {false};

    bool adjusting {false};
    bool shutdownPending {false}; ///< Shutdown armed by hold, waiting for buttons to be released
    Field field {Field::BRIGHTNESS};
    uint8_t brightness {config::TFT_BLK_DEFAULT_LEVEL};
    bool alwaysOn {false}; ///< Disables light sleep while enabled

    Repeater leftRepeater {config::ButtonName::LEFT, config::REPEAT_INTERVAL_MS};
    Repeater rightRepeater {config::ButtonName::RIGHT, config::REPEAT_INTERVAL_MS};

    void onFocus() override;
    void onUnfocus() override;

    static constexpr uint8_t brightnessStep {10};

    void adjust();

public:
    SettingsScreen(ButtonManager& bm, Display& display)
        : Screen {bm}, display {display}, fb {display.getFramebuffer()}, view {fb} {}

    /// Whether light sleep is disabled by the always-on setting.
    bool isAlwaysOn() const;

    Request update() override;
    void draw() override;
};
