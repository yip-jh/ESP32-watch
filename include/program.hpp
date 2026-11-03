#pragma once
#include "Arduino.h"
#include <cstddef>

// interface for any program, must handle commands and hold a stream
class Program {
protected:
    Stream& stream; // for output

public:
    explicit Program(Stream& s) :
        stream{s} {}                          // explicit prevents Stream from being treated as Program
    virtual ~Program() = default;             // virtual destructor for heritable class
    virtual const char* getUsage() const = 0; // get one-line usage string
    virtual void handle(size_t argc,
                        const char* const* argv) = 0; // process command. argv[0] is always the command name
};