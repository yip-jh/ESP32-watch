#pragma once
#include "programs/connection.hpp"
#include "programs/program.hpp"

#include <array>
#include <ctime>
#include <string_view>
#include <time.h>

class Clock;

/// Contains converted values (correcting tm quirks) and other info for direct usage.
/// Constructed from a `tm` struct.
struct TimeFields {
    int seconds {0};
    int minutes {0};
    int hour24 {0};
    int monthDay {1};
    int month {1};
    int year {1970};
    int weekday {0};
    const char* weekdayString {""};
    const char* monthString {""};
    int hour12 {12};
    bool isAm {true};

    TimeFields() = default;
    explicit TimeFields(const tm& t);
};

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

    static constexpr const char* toWeekdayString(int tm_wday) {
        switch (tm_wday) {
            case 0:  return "Sunday";
            case 1:  return "Monday";
            case 2:  return "Tuesday";
            case 3:  return "Wednesday";
            case 4:  return "Thursday";
            case 5:  return "Friday";
            case 6:  return "Saturday";
            default: return "Unknown";
        }
    }

    static constexpr const char* toMonthString(int tm_mon) {
        switch (tm_mon) {
            case 1:  return "January";
            case 2:  return "February";
            case 3:  return "March";
            case 4:  return "April";
            case 5:  return "May";
            case 6:  return "June";
            case 7:  return "July";
            case 8:  return "August";
            case 9:  return "September";
            case 10: return "October";
            case 11: return "November";
            case 12: return "December";
            default: return "Unknown";
        }
    }

    static constexpr tm toTm(const TimeFields& ti) {
        tm t {};
        t.tm_sec   = ti.seconds;
        t.tm_min   = ti.minutes;
        t.tm_hour  = ti.hour24;
        t.tm_mday  = ti.monthDay;
        t.tm_mon   = ti.month - 1;
        t.tm_year  = ti.year - 1900;
        t.tm_isdst = -1;
        return t;
    }
};