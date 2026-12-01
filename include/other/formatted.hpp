#pragma once
#include "other/config.hpp"

#include <cstdio>
#include <utility>

/// Wrapper for snprintf formatting, with an object-lifetime buffer of size `Capacity`
/// to hold the string for immediate use in an expression.
/// For example: `Formatted<12> {"%s %s", "Hello", "world"}.string()`
template <size_t Capacity>
class Formatted {
private:
    char buf[Capacity] {};

public:
    template <typename... Args>
    explicit Formatted(const char* formatString, Args&&... args) {
        std::snprintf(buf, sizeof(buf), formatString, std::forward<Args>(args)...);
    }

    const char* string() const {
        return buf;
    }
};
