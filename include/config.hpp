#pragma once
#include <cstdint>

namespace config {
    constexpr uint32_t SERIAL_BAUD = 115200;

    constexpr uint32_t SHELL_LINE_MAX = 32; // max command length including terminator
    constexpr uint32_t SHELL_MAX_ARGS = 8;  // max space-separated args including cmd itself
    constexpr char* SHELL_PROMPT = "> ";
}
