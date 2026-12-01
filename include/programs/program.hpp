#pragma once
#include "other/config.hpp"

#include "Arduino.h"

#include <array>
#include <cstddef>
#include <string_view>

using ArgArray = std::array<std::string_view, config::SHELL_MAX_ARGS>;

/// Interface for shell program.
class Program {
protected:
    Stream& stream; // Stream for printing shell output
    explicit Program(Stream& s) : stream {s} {}

public:
    virtual ~Program()                 = default; // Default virtual destructor
    Program(const Program&)            = delete;  // Delete copy construction
    Program& operator=(const Program&) = delete;  // Delete copy assignment

    virtual const char* getUsage() const     = 0; // One-line usage string
    virtual const char* getFullUsage() const = 0; // Full multiple-line usage info

    /// @brief Handle a command from the shell internally.
    /// @param argc The number of arguments.
    /// @param argv An array of string arguments, of which only the first `argc` are
    /// valid. `argv[0]` always refers to the program and can be ignored.
    virtual void handle(size_t argc, const ArgArray& argv) = 0;
};