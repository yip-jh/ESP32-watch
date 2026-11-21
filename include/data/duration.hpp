#pragma once
#include <cstdint>

/// Struct for hours, minutes, seconds and milliseconds, capped at 23:59:59.999
struct Duration {
    uint16_t ms {};
    uint8_t s {};
    uint8_t m {};
    uint8_t h {};

    static Duration fromMs(unsigned long ms) {
        Duration out {};
        constexpr unsigned long msInOneDay = 24UL * 60 * 60 * 1000;
        if (ms >= msInOneDay)
            ms = msInOneDay - 1;

        // Fill fields
        out.h  = ms / (60UL * 60 * 1000);
        ms     = ms % (60UL * 60 * 1000);
        out.m  = ms / (60UL * 1000);
        ms     = ms % (60UL * 1000);
        out.s  = ms / 1000UL;
        out.ms = ms % 1000UL;
        return out;
    }

    unsigned long toMs() const {
        return ((h * 60UL + m) * 60 + s) * 1000 + ms;
    }
};
