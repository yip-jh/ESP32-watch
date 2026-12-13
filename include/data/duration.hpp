#pragma once
#include <cstdint>

/// Struct for hours, minutes, seconds and milliseconds.
struct Duration {
    uint16_t ms {};
    uint8_t s {};
    uint8_t m {};
    uint8_t h {};

    static Duration fromMs(unsigned long ms, unsigned long maxHours) {
        Duration out {};
        const unsigned long maxMs = (maxHours * 60UL * 60 * 1000 - 1);
        if (ms > maxMs)
            ms = maxMs;

        // Fill fields
        out.h  = ms / (60UL * 60 * 1000);
        ms     = ms % (60UL * 60 * 1000);
        out.m  = ms / (60UL * 1000);
        ms     = ms % (60UL * 1000);
        out.s  = ms / 1000UL;
        out.ms = ms % 1000UL;
        return out;
    }

    unsigned long toMs() const { return ((h * 60UL + m) * 60 + s) * 1000 + ms; }
};
