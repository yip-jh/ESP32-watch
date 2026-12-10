#pragma once
#include "other/config.hpp"
#include "programs/program.hpp"

#include "HijelHID_BLEKeyboard.h"

/// BLE HID media controller.
/// Monitors BLE connection to an external device and sends media commands.
/// Usage:
/// 1. Call `begin()` in setup to init and start advertising.
/// 2. Call `update()` in loop (updates BLE connection state).
/// 3. Call `end()` to stop advertising.
class MediaController : public Program {
private:
    HijelHID_BLEKeyboard keyboard;
    bool active {false}; ///< True if begin() was called and end() not yet called, regardless of connection state
    bool connected {false};

public:
    explicit MediaController(Stream& s) :
        Program {s},
        keyboard {config::BLE_DEVICE_NAME, config::BLE_MANUFACTURER, config::BLE_BATTERY_LEVEL} {}

    constexpr const char* getUsage() const override {
        return "media [begin|end|play|prev|next|forward|rewind|louder|softer|help]";
    }

    constexpr const char* getFullUsage() const override {
        return "media         | Get BLE connection status\n"
               "media begin   | Start BLE advertising\n"
               "media end     | Stop BLE advertising\n"
               "media play    | Play / pause\n"
               "media prev    | Previous track\n"
               "media next    | Next track\n"
               "media forward | Fast forward\n"
               "media rewind  | Rewind\n"
               "media louder  | Volume up\n"
               "media softer  | Volume down\n"
               "media help    | View full usage";
    }

    void begin();  ///< Start BLE advertising
    void end();    ///< Stop BLE advertising
    void update(); ///< Update BLE connection state
    void handle(size_t argc, const ArgArray& argv) override;

    void press();   ///< Send play/pause command if connected
    void prev();    ///< Send previous track command if connected
    void next();    ///< Send next track command if connected
    void forward(); ///< Send fast forward command if connected
    void rewind();  ///< Send rewind command if connected
    void louder();  ///< Send volume up command if connected
    void softer();  ///< Send volume down command if connected

    bool isConnected() const;
    bool isActive() const; ///< True if the device is advertising or connected
};
