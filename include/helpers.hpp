#pragma once

#include <array>
#include <charconv>
#include <string_view>

inline bool parseInt(std::string_view v, int& out) {
    int value {};
    auto [ptr, errorCode] = std::from_chars(v.data(), v.data() + v.size(), value);
    if (errorCode == std::errc {} && ptr == v.data() + v.size()) {
        out = value;
        return true;
    }
    return false;
}

/// Distribute `items` items across `count` slots in `out` with a
/// maximum difference of 1 between slots, writing to array `out`.
template <size_t N>
void distribute(const int items, const int slots, std::array<int, N>& out) {
    // Reject invalid slot count
    if (items < 0 || slots == 0 || slots > N)
        return;

    // fill the array with the base amount
    int base      = items / slots;
    int remainder = items % slots;

    // if remaining items is more than half the number of slots, correct remainder by subtraction instead
    // prevents double-add on center slot due to rounding later
    int correction {1};
    if (remainder > slots / 2) {
        ++base;
        correction = -1;
        remainder  = slots - remainder;
    }

    out.fill(base);

    // if remaining items is odd, leave one in the center 1/2 slots
    // center is either the single center slot, or the right slot of the center 2
    if (remainder % 2 == 1) {
        out[slots / 2] += correction;
        remainder -= 1;
    }

    // halve remainder and slots for each side of the mirror
    const int halfRemainder = remainder / 2;
    const int halfSlots     = slots / 2;

    // mirror over first half slots (exclude center), then copy to the other side
    for (int i {0}; i < halfRemainder; ++i) {
        // Index is the distribution float rounded to the nearest integer
        int index = (halfSlots * i + halfRemainder / 2) / halfRemainder;
        out[index] += correction;
        out[slots - 1 - index] += correction;
    }
}