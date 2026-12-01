#pragma once

#include "button/button.hpp"
#include <Arduino.h>

/// Monitors a button and converts its HOLDING state into repeated ticks.
/// Usage:
/// 1. Construct a Repeater from a button name and interval.
/// 2. Call updateFrom(buttonManager) after buttonManager.update().
/// 3. Call isRepeated() to check if a repeat occurred this update.
class Repeater {
private:
    unsigned long lastRepeatTime {};
    bool holding {false};
    bool repeated {false};

public:
    config::ButtonName name;
    unsigned long interval;

    Repeater(config::ButtonName name, unsigned long interval) : name {name}, interval {interval} {}

    void updateFrom(const ButtonManager& bm) {
        const unsigned long now = millis();

        repeated = false;

        if (bm.isHolding(name)) {
            if (!holding) {
                // Entered HOLDING this update
                holding        = true;
                lastRepeatTime = now;
            } else {
                // Already HOLDING
                if (now - lastRepeatTime >= interval) {
                    lastRepeatTime = now;
                    repeated       = true;
                }
            }
        } else {
            holding = false;
        }
    }

    bool isRepeated() const { return repeated; }
};