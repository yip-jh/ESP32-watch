#pragma once
#include "config.hpp"
#include "Arduino.h"
#include <cstddef>

/// Continually processes and parses stream input into tokenized char* arguments in an array.
/// Usage:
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
    char lineBuffer[config::SHELL_LINE_MAX] {};
    size_t lineLength {0};
    bool discarding {false};
    bool lastCharWasCR {false};
    char* args[config::SHELL_MAX_ARGS] {};
    size_t argCount {0};

public:
    Shell(Stream& s) : stream(s) {}
    Shell(const Shell&)            = delete; // Delete copy construction
    Shell& operator=(const Shell&) = delete; // Delete copy assignment
    size_t getArgCount() const;
    const char* const* getArgs() const;

    /// Process available input from the stream registered during construction.
    /// Invalidates the previous value of `argCount`.
    /// @return The result of the poll
    [[nodiscard]] Result poll();
};