#pragma once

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
