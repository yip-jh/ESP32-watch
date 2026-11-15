#pragma once
#include "programs/connection.hpp"
#include "programs/program.hpp"

#include <array>
#include <ctime>
#include <string_view>
#include <time.h>

class Clock;

#include "data/time_fields.hpp"

/// Access time, manages sync state, executes timeserver synchronization and provides
/// helpful static functions. Usage:
/// 1. Call `init()` to set the timeserver from config.
/// 2. Call `sync()` to trigger time sync. The Clock program will request a WiFi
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
    unsigned long syncStartTime {0};

public:
    Clock(Stream& s, WiFiConnection& wifi) : Program {s}, connection {wifi} {}

    constexpr const char* getUsage() const override {
        return "clock [time|state|set|sync]";
    }

    constexpr const char* getFullUsage() const override {
        return "clock time                                 | get time and date \n"
               "clock state                                | clock status (unset, "
               "synced, manually set)\n"
               "clock set <hh> <mm> <ss> <dd> <mm> <yyyy>  | manually set time and date. "
               "x to skip.\n"
               "clock sync                                 | sync using timeserver";
    }

    void init();
    void handle(size_t argc, const ArgArray& argv) override;
    void update();
    Clock::State getState() const;
    void sync();
    void setTime(TimeFields ti); ///< Only the first 6 fields will be used
    bool isSyncing() const;
    TimeFields getTimeFields() const;

    // ======== PUBLIC STATIC FUNCTIONS ========
};