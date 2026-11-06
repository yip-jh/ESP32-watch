#pragma once
#include "program.hpp"
#include <cstddef>
#include "config.hpp"
#include <string_view>

// Manages wifi connection and maintains wifi state.
// `init()` must be called before use.
class WiFiConnection : public Program {
public:
    enum class State {
        NOT_CONNECTED, // not connected
        CONNECTING,    // attempting connection
        CONNECTED,     // currently connected
    };

private:
    State state = State::NOT_CONNECTED;
    unsigned long start = 0;                    // connection attempt start time, for timeout
    unsigned long last = 0;                     // time of last connection attempt failure, for retry
    Program* clients[config::WIFI_MAX_CLIENTS]; // holds pointers to client programs
    size_t clientCount = 0;                     // number of clients

    void retry();      // attempt connection, update state
    void timeout();    // abandon connection attempt, update last and state
    void disconnect(); // drop connection, update state

public:
    // constructor
    explicit WiFiConnection(Stream& s) :
        Program{s} {}

    void init();                    // initialize wifi settings
    bool request(Program* program); // indicate interest in wifi connection. returns false if waiting list is full
    void finish(Program* program);  // drop interest in wifi connection
    void update();                  // update connection state

    State getState() const; // get connection state

    const char* getUsage() const override { // get one-line usage string
        return "wifi [state|ip|rssi|debug connect|debug disconnect]";
    }

    const char* getInfo() const override { // get detailed usage info
        return "wifi state            | Current connection state (not connected, connecting or connected)\n"
               "wifi ip               | IP address of the current active connection\n"
               "wifi rssi             | RSSI of the current active connection\n"
               "wifi debug connect    | Initiate a connection using this program as the client\n"
               "wifi debug disconnect | Terminate the connection for this program\n";
    }

    void handle(size_t argc, const char* const* argv) override; // process command

    // converts `State` to string view
    static constexpr std::string_view toString(State state) {
        // constexpr functions must be in the header file
        switch (state) {
            case State::NOT_CONNECTED:
                return "Not connected";
            case State::CONNECTING:
                return "Connecting";
            case State::CONNECTED:
                return "Connected";
        }
        return "Unknown";
    }
};