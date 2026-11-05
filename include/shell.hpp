#pragma once
#include "config.hpp"
#include "Arduino.h"
#include <cstddef>

// Continually processes and parses stream input into tokenized char* arguments in an array.
class Shell {
public:
    enum State {
        IDLE,    // receiving inputs
        READY,   // input processed, shell paused, count and args currently valid
        REJECTED // input processed, shell paused, count and args are invalid
    };

private:
    Stream& stream; // input/output stream

    char line[config::SHELL_LINE_MAX]; // input buffer
    size_t length = 0;                 // active characters in buffer, insertion index
    bool discarding = false;           // used to discard until newline if command too long
    char last = 0;                     // last char, for handling CRLF

    size_t count = 0; // number of args, 0 indicates empty
    char* args[config::SHELL_MAX_ARGS];
    State state = IDLE;

public:
    Shell(Stream& stream) :
        stream(stream) {};

    State getState() const;
    size_t getCount() const;
    const char* const* getArgs() const;
    void poll();   // parse serial input, sets state
    void finish(); // call after processing result, invalidates last result
};