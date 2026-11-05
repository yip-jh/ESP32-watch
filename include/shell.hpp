#pragma once
#include "config.hpp"
#include "Arduino.h"
#include <cstddef>

// Continually processes and parses stream input into tokenized char* arguments in an array.
class Shell {
public:
    enum class Result {
        NONE,    // line is incomplete
        VALID,   // `count` and `args` currently valid
        REJECTED // `count` and `args` are invalid
    };

private:
    Stream& stream; // input/output stream

    char line[config::SHELL_LINE_MAX]; // input buffer
    size_t length = 0;                 // active characters in buffer, insertion index
    bool discarding = false;           // used to discard until newline if command too long
    char last = 0;                     // last char, for handling CRLF

    size_t argCount = 0; // number of args, 0 indicates empty
    char* args[config::SHELL_MAX_ARGS];

public:
    Shell(Stream& stream) :
        stream(stream) {}

    size_t getArgCount() const;         // get the number of intended arguments in the arg array
    const char* const* getArgs() const; // get array of arguments

    // processes available input and returns the result (NONE, VALID, REJECTED).
    // calling this invalidates the previous value of `count`.
    [[nodiscard]] Result poll();
};