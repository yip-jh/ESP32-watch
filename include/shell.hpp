#pragma once
#include "config.hpp"
#include "Arduino.h"
#include <cstdint>

class Shell {
private:
    Stream& stream; // input/output stream

    char line[config::SHELL_LINE_MAX]; // input buffer
    uint8_t length = 0;                // active characters in buffer, insertion index
    bool discarding = false;           // used to discard until newline if command too long
    uint8_t last = 0;                  // last char, for handling CRLF

public:
    uint8_t count = 0;
    char* args[config::SHELL_MAX_ARGS];
    bool ready = false;

    Shell(Stream& stream) :
        stream(stream) {};
    void poll();  // parse serial input, returns pointer to Command if ready else nullptr
    void reset(); // reset count, set ready to false, and print prompt
};