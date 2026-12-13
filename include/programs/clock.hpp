#pragma once
#include "programs/connection.hpp"
#include "programs/program.hpp"

#include <array>
#include <ctime>
#include <string_view>
#include <time.h>

class Clock;

#include "data/time_fields.hpp"

/// Access time, manages sync state and executes timeserver synchronization.
/// Usage:
/// 1. Call `init()` to set the timeserver from config.
/// 2. Call `requestSync()` to trigger time sync. The Clock program will request a WiFi
/// connection to do this.
class Clock : public Program {
public:
    enum class State {
        UNSET,  ///< Not synced nor manually set
        SYNCED, ///< Last synced with a timeserver
        MANUAL, ///< Last set/adjusted manually by the user
    };

private:
    WiFiConnection& connection; ///< WiFiConnection instance for timeserver sync
    State state {State::UNSET};
    bool syncing {false};

    void setTime(TimeFields tf); ///< Validate tf and set time

public:
    Clock(Stream& s, WiFiConnection& wifi) : Program {s}, connection {wifi} {}

    constexpr const char* getUsage() const override { return "clock [time|state|set|sync]"; }

    constexpr const char* getFullUsage() const override {
        return "clock time                                 | Get time and date \n"
               "clock state                                | Clock status (unset, synced, manually set)\n"
               "clock set <hh> <mm> <ss> <dd> <mm> <yyyy>  | Manually set time and date\n"
               "clock sync                                 | Sync using timeserver";
    }

    void init();
    void handle(size_t argc, const ArgArray& argv) override;
    void update();
    Clock::State getState() const;
    void requestSync();                /// Request WiFi connection to connect to the timeserver and sync time
    void cancelSync();                 /// Drop WiFi connection request and abandon time sync
    void manualSetTime(TimeFields tf); ///< Cancel sync in progress, set state to manual and set time
    bool isSyncing() const;
    TimeFields getTimeFields() const;
};