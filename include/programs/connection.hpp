#pragma once
#include "other/config.hpp"
#include "programs/program.hpp"

#include <array>
#include <cstddef>
#include <string_view>

/// Manages WiFi connection and maintains WiFi state.
/// Usage:
/// 1. `init()` must be called before use.
/// 2. Request connection using `request()`.
/// 3. Call `update()` repeatedly. If `getState()` returns:
/// `NOT_CONNECTED`: Unsuccessful, retries automatically if there are still programs
/// requesting connection. `CONNECTING` Still attempting connection. `CONNECTED`:
/// Successfully connected.
/// 4. When connection is no longer required, call `finish()`.
class WiFiConnection : public Program {
public:
    enum class State {
        NOT_CONNECTED, ///< Not connected
        CONNECTING,    ///< Attempting connection
        CONNECTED,     ///< Currently connected
    };

private:
    State state {State::NOT_CONNECTED};
    unsigned long connectionStartTime {0}; ///< For timeout detection
    unsigned long lastConnectionTime {0};  ///< For retry gating
    size_t clientCount {0};
    std::array<Program*, config::WIFI_MAX_CLIENTS> clients {};

    void retry();      ///< Attempt connection
    void timeout();    ///< Abandon connection attempt
    void disconnect(); ///< Drop connection or abandon connection attempt

public:
    explicit WiFiConnection(Stream& s) : Program {s} {}

    constexpr const char* getUsage() const override {
        return "wifi [state|ip|rssi|connect|disconnect]";
    }

    constexpr const char* getFullUsage() const override {
        return "wifi state      | Get current connection state (not connected, "
               "connecting or connected)\n"
               "wifi ip         | Get IP address of the current active connection\n"
               "wifi rssi       | Get RSSI of the current active connection\n"
               "wifi connect    | Request a connection using this program as the client\n"
               "wifi disconnect | Revoke theconnection request made by this program";
    }

    void handle(size_t argc, const ArgArray& argv) override;
    void init();

    /// Request a WiFi connection.
    /// @param program The requesting program (programs should use `this`)
    /// @return `true` if the request is successful, else `false`.
    bool request(Program* program);

    /// Revoke a WiFi connection request.
    /// @param program The requesting program (programs should use `this`)
    void finish(Program* program);

    void update();
    State getState() const;
};