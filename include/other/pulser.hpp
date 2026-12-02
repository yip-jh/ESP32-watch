#pragma once

#include <Arduino.h>

/// A high-low pulser with variable pulse width. Starts pulsing immediately starting with high.
/// Freezes at current value (high by default) if period is zero.
class Pulser {
private:
    bool high {true};
    unsigned long highMs {};
    unsigned long lowMs {};
    unsigned long lastEdge {};

public:
    Pulser(unsigned long highMs, unsigned long lowMs) : highMs {highMs}, lowMs {lowMs}, lastEdge {millis()} {}
    Pulser(unsigned long period) : Pulser {period / 2, period / 2} {}

    void setHighMs(unsigned long ms) { highMs = ms; }

    void setLowMs(unsigned long ms) { lowMs = ms; }

    void setPeriod(unsigned long period) {
        highMs = period / 2;
        lowMs  = period / 2;
    }

    /// Reset the pulser to the specified level
    void reset(bool high = true) {
        lastEdge   = (high) ? millis() : millis() - highMs;
        this->high = high;
    }

    void update() {
        const unsigned long period = highMs + lowMs;
        if (period == 0)
            return;

        unsigned long now {millis()};

        lastEdge += ((now - lastEdge) / period) * period;
        high = (now - lastEdge) < highMs;
    }

    /// Get current level
    bool isHigh() const { return high; }
};