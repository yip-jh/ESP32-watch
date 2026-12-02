#pragma once

#include <charconv>
#include <cmath>
#include <string_view>
#include <type_traits>

inline bool parseInt(std::string_view v, int& out) {
    int value {};
    auto [ptr, errorCode] = std::from_chars(v.data(), v.data() + v.size(), value);
    if (errorCode == std::errc {} && ptr == v.data() + v.size()) {
        out = value;
        return true;
    }
    return false;
}

/// Wrap an integer to [start, end)
inline int wrapInt(int value, int start, int end) {
    const int range = end - start;
    if (range <= 0)
        return start;

    if (value < start)
        value += range * (((start - value - 1) / range) + 1);
    else if (value >= end)
        value -= range * (((value - end) / range) + 1);
    return value;
}
