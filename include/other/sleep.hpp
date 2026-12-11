#pragma once
#include "button/button.hpp"
#include "display/display.hpp"

class Sleep {
private:
    Sleep() = delete;

public:
    /// Turn the display backlight off and enter light sleep. Wake on button press.
    static void light(Display& display, ButtonManager& buttonManager);

    /// Turn the display backlight off and enter deep sleep.
    /// Restart the chip on button press.
    static void deep(Display& display);
};
