#pragma once
#include "Arduino.h"
#include "program.hpp"
#include <cstddef>
#include "WiFi.h"

// manages wifi connection and maintains wifi state
class WiFiConnection : public Program {
public:
    enum State {
        INIT,          // triggers initialization on update()
        NOT_CONNECTED, // not connected, auto retry after retry window
        CONNECTING,    // attempting connection
        CONNECTED,     // currently connected
    };

private:
    State state = INIT;
    unsigned long last = 0; // for timeout/auto retry
public:
    // constructor
    explicit WiFiConnection(Stream& s) :
        Program{s} {}

    // public methods
    void retry();           // disconnect, retry connection
    void timeout();         // abandon connection attempt
    void update();          // update connection state
    State getState() const; // get connection state

    // for program interface
    const char* getUsage() const override;                      // get one-line usage string
    void handle(size_t argc, const char* const* argv) override; // process command

    // static state to string function
    static constexpr std::string_view toString(State state) {
        // constexpr functions must be in the header file
        switch (state) {
            case INIT:
                return "INIT";
            case NOT_CONNECTED:
                return "NOT_CONNECTED";
            case CONNECTING:
                return "CONNECTING";
            case CONNECTED:
                return "CONNECTED";
            default:
                return "UNKNOWN";
        }
    }
};