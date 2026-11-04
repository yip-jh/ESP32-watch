#pragma once
#include "Arduino.h"
#include "program.hpp"
#include <cstddef>
#include "WiFi.h"

// Manages wifi connection and maintains wifi state.
// `init()` must be called before use.
class WiFiConnection : public Program {
public:
    enum State {
        NOT_CONNECTED, // not connected
        CONNECTING,    // attempting connection
        CONNECTED,     // currently connected
    };

private:
    State state = NOT_CONNECTED;
    unsigned long start = 0; // connection attempt start time
    void timeout();          // abandon connection attempt

public:
    // constructor
    explicit WiFiConnection(Stream& s) :
        Program{s} {}

    void init();       // initialize wifi settings
    void connect();    // attempt connection if offline
    void disconnect(); // disconnect or abandon connection attempt
    void update();     // update connection state

    State getState() const; // get connection state

    const char* getUsage() const override;                      // get one-line usage string
    void handle(size_t argc, const char* const* argv) override; // process command

    // converts `State` to string view
    static constexpr std::string_view toString(State state) {
        // constexpr functions must be in the header file
        switch (state) {
            case NOT_CONNECTED:
                return "Not connected";
            case CONNECTING:
                return "Connecting";
            case CONNECTED:
                return "Connected";
            default:
                return "Unknown";
        }
    }
};