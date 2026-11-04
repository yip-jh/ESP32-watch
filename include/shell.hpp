#pragma once
#include "config.hpp"
#include "Arduino.h"
#include <cstdint>

// Continually processes and parses stream input into tokenized char* arguments in an array.
class Shell {
private:
    Stream& stream; // input/output stream

    // line processing
    char line[config::SHELL_LINE_MAX]; // input buffer
    size_t length = 0;                 // active characters in buffer, insertion index
    bool discarding = false;           // used to discard until newline if command too long
    char last = 0;                     // last char, for handling CRLF

    // output and state
    int count = 0; // number of args: 0 indicates empty, -1 indicates too long/too many args
    char* args[config::SHELL_MAX_ARGS];
    bool ready = false; // whether count and args are valid

public:
    Shell(Stream& stream) :
        stream(stream) {};

    bool isReady() const;
    int getCount() const;
    const char* const* getArgs() const;
    void poll();   // parse serial input, sets ready
    void finish(); // call after processing result, invalidates last result
};