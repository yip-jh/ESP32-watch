#pragma once
#include "other/config.hpp"
#include "programs/program.hpp"

#include "Arduino.h"

#include <array>
#include <cstddef>
#include <string_view>

/// Continually processes and parses stream input into tokenized char* arguments in an
/// array. Usage:
/// 1. Call `poll()` for Result.
/// 2. If Result is:
/// `NONE`: wait.
/// `VALID`: access `getArgs()` and `getArgCount()` and handle the command.
/// `INVALID`: retry.
/// 3. Call `poll()` again. (invalidates argCount)
class Shell {
public:
    enum class Result {
        NONE,    ///< Current line is incomplete
        VALID,   ///< Stored arguments and count are currently valid
        REJECTED ///< Stored arguments and count are invalid
    };

private:
    Stream& stream;
    std::array<char, config::SHELL_LINE_MAX> lineBuffer {};
    size_t lineLength {0};
    bool discarding {false};
    bool lastCharWasCR {false};
    ArgArray args {};
    size_t argCount {0};

public:
    Shell(Stream& s) : stream(s) {}
    Shell(const Shell&)            = delete; // Delete copy construction
    Shell& operator=(const Shell&) = delete; // Delete copy assignment
    size_t getArgCount() const;
    const ArgArray& getArgs() const;

    /// Process available input from the stream registered during construction.
    /// Invalidates the previous value of `argCount`.
    /// @return The result of the poll
    [[nodiscard]] Result poll();
};