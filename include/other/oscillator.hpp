#pragma once

#include "other/helpers.hpp"

#include <Arduino.h>
#include <cmath>
#include <numbers>

/// Returns a value that oscillates in different modes between start/end values across a period.
/// Any type T can be used as long as it supports addition, subtraction and multiplication with a float
/// (operator+, operator-, operator*(float))
template <typename T>
class Oscillator {
public:
    enum class Mode {
        SQUARE,        ///< High for half period, then low for half period
        SAWTOOTH,      ///< Sweep low to high once per period
        TRIANGLE,      ///< Sweep low to high, then back to low in one period
        SINE,          ///< Low to high to low in one period
        RANDOM_JUMP,   ///< Jumps to a random value every period
        RANDOM_SMOOTH, ///< Smoothly travels to a different random value every period
    };

private:
    /// ======== PARAMETERS ========

    T startValue;
    T endValue;
    unsigned long period;
    Mode mode;

    /// ======== INTERNAL VALUES ========

    bool running {true};

    float turns {0};      ///< Phase as a float from 0 to 1
    float turnsOffset {}; ///< Turns offset due to start phase

    unsigned long cycleStart {}; ///< Millis when the current cycle started

    float random1 {random0To1()}; ///< Random value, float from 0 to 1
    float random2 {random0To1()}; ///< Random value, float from 0 to 1

    /// ========= STATIC PRIVATE ========

    /// Convert degrees to turns (0 to 1)
    static float toTurns(int degrees) { return wrapInt(degrees, 0, 360) / 360.0f; }

    /// Get a random 3 d.p. float between 0.000 and 1.000 inclusive
    static float random0To1() {
        const long randomValue = random(0, 1001);
        return static_cast<float>(randomValue) / 1000.0f;
    }

public:
    Oscillator(T start, T end, unsigned long period, Mode mode, int degrees = 0) :
        startValue {start},
        endValue {end},
        period {period},
        mode {mode},
        turnsOffset {toTurns(degrees)},
        cycleStart {millis()} {
        turns = turnsOffset;
    }

    // ======== SETTERS ========

    /// Change the start value. Value may jump.
    void setStart(int s) { startValue = s; }

    /// Change the end value. Value may jump.
    void setEnd(int e) { endValue = e; }

    /// Change the period. Value may jump.
    void setPeriod(unsigned long p) { period = p; }

    /// Change the oscillation mode. Value may jump.
    void setMode(Mode m) { mode = m; }

    // ======== PUBLIC METHODS ========

    /// Start or resume the oscillation from the current phase
    void start() {
        float currentPhase = turns - turnsOffset;
        if (currentPhase < 0.0f)
            currentPhase += 1.0f;

        cycleStart = millis() - static_cast<unsigned long>(currentPhase * period);
        running    = true;
    }

    /// Stop the oscillation, holding the current phase
    void stop() { running = false; }

    /// Reset the phase (in degrees), retaining the started/stopped state
    void reset(int degrees) {
        turnsOffset = toTurns(degrees);
        turns       = turnsOffset;
        cycleStart  = millis();
    }

    void update() {
        if (!running || period == 0)
            return;

        const unsigned long now          = millis();
        unsigned long delta              = now - cycleStart;
        const unsigned long cyclesPassed = delta / period;

        // Update cycleStart
        if (cyclesPassed > 0) {
            cycleStart += period * cyclesPassed;
            delta %= period;

            // Update random (no jumping)
            if (mode == Mode::RANDOM_JUMP || mode == Mode::RANDOM_SMOOTH) {
                random1 = random2;
                random2 = random0To1();
            }
        }

        // Update turns
        turns = static_cast<float>(delta) / static_cast<float>(period) + turnsOffset;
        if (turns >= 1.0f)
            turns -= 1.0f;
    }

    T getValue() const {
        /// Convert turns + mode to a scalar value between 0.0 and 1.0
        auto getScalar = [&]() -> float {
            switch (mode) {
                case Mode::SQUARE:   return (turns < 0.5f) ? 1.0f : 0.0f;
                case Mode::SAWTOOTH: return turns;
                case Mode::TRIANGLE: return (turns < 0.5f) ? turns * 2.0f : 2.0f - 2.0f * turns;
                case Mode::SINE: return (std::sin((turns - 0.25f) * 2.0f * std::numbers::pi_v<float>) + 1.0f) / 2.0f;
                case Mode::RANDOM_JUMP:   return random1;
                case Mode::RANDOM_SMOOTH: return random1 + turns * (random2 - random1);
            }
            return 0.0f;
        };

        // Convert to T
        return startValue + (endValue - startValue) * getScalar();
    }
};
