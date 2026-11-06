#pragma once
#include "Arduino.h"
#include <cstddef>

// Interface for any program. Must hold a `Stream&` and implement `getUsage()` and `handle(argc, argv)`.
class Program {
protected:
    Stream& stream; // for output

public:
    explicit Program(Stream& s) :
        stream{s} {} // explicit prevents Stream from being treated as Program

    virtual ~Program() = default;                // default virtual destructor for heritable class
    Program(const Program&) = delete;            // disable copy construction
    Program& operator=(const Program&) = delete; // disable copy assignment

    virtual const char* getUsage() const = 0; // get one-line usage string
    virtual const char* getInfo() const = 0;  // get detailed usage info

    virtual void handle(size_t argc,
                        const char* const* argv) = 0; // process command. argv[0] is always the command name
};