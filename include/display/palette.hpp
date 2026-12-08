#pragma once
#include <cstdint>

using Color = uint16_t;

namespace palette {
    constexpr inline Color black     = 0x0000;
    constexpr inline Color grey      = 0x8410;
    constexpr inline Color white     = 0xFFFF;
    constexpr inline Color red       = 0xF800;
    constexpr inline Color green     = 0x07E0;
    constexpr inline Color blue      = 0x001F;
    constexpr inline Color yellow    = 0xFFE0;
    constexpr inline Color orange    = 0xFD20;
    constexpr inline Color orangered = 0xFA20;
    constexpr inline Color cyan      = 0x07FF;
    constexpr inline Color magenta   = 0xF81F;
}
