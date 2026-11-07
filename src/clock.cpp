#include "clock.hpp"
#include "config.hpp"
#include <string_view>
#include "esp_sntp.h"
#include <charconv>
#include <time.h>

// ======== CONSTRUCTORS ========

TimeFields::TimeFields(const tm& t) :
    seconds {t.tm_sec},
    minutes {t.tm_min},
    hour24 {t.tm_hour},
    monthDay {t.tm_mday},
    month {t.tm_mon + 1},
    year {t.tm_year + 1900},
    weekday {t.tm_wday},
    weekdayString {Clock::toWeekdayString(t.tm_wday)},
    monthString {Clock::toMonthString(t.tm_mon + 1)},
    hour12 {t.tm_hour == 0 ? 12 : (t.tm_hour >= 13 ? t.tm_hour - 12 : t.tm_hour)},
    isAm {t.tm_hour < 13} {}

// ======== HELPERS ========

static constexpr const char* stateToString(Clock::State state) {
    switch (state) {
        case Clock::State::UNSET:  return "Unset";
        case Clock::State::SYNCED: return "Synced";
        case Clock::State::MANUAL: return "Manually set";
    }
    return "Unknown";
}

static void printTimeFields(Stream& stream, const TimeFields& tf) {
    const char* formatString = "%s, %i:%02i:%02i %s, %02i %s %04i\n";
    // e.g. Monday, 24 Jan 1990, 10:25:37 am
    stream.printf(formatString,
        tf.weekdayString,
        tf.hour12,
        tf.minutes,
        tf.seconds,
        tf.isAm ? "am" : "pm",
        tf.monthDay,
        tf.monthString,
        tf.year);
}

static tm getTm() {
    struct tm out {};
    time_t now {time(nullptr)};
    localtime_r(&now, &out);
    return out;
}

static TimeFields getTimeFields() {
    return TimeFields {getTm()};
}

/// Parses a string representation of an integer and assigns it to `out`.
/// "x"/"X" leaves `out` unchanged.
/// @return `true` if parse is successful, else `false`
static bool parseField(const char* str, int& out) {
    if (str == nullptr) return false;
    std::string_view v(str);
    if (v == "x" || v == "X") return true;

    int value {};
    auto [ptr, errorCode] = std::from_chars(v.data(), v.data() + v.size(), value);
    if (errorCode == std::errc {} && ptr == v.data() + v.size()) {
        out = value;
        return true;
    }
    return false;
}

// ======== PUBLIC METHODS ========

void Clock::init() {
    configTzTime(config::TZ, config::NTP_SERVER);
}

void Clock::handle(size_t argc, const char* const* argv) {
    if (argc == 1) {
        stream.println(getFullUsage());
        return;
    }

    std::string_view flag {argv[1]};

    if (flag == "time") {
        printTimeFields(stream, getTimeFields());
        return;
    }

    if (flag == "state") {
        stream.printf("[CLOCK] %s", stateToString(state));
        if (syncing) stream.print(" (syncing)");
        stream.println();
        return;
    }

    if (flag == "set") {
        if (argc == 2) {
            stream.println("Usage: clock set <hh> <mm> <ss> <dd> <mm> <yyyy>");
            stream.println("Use x to leave a field unchanged.");
            return;
        }

        TimeFields now {getTimeFields()};
        int temp {now.hour24};
        if (argc >= 3) {
            if (parseField(argv[2], temp)) now.hour24 = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[2]);
                return;
            }
        }

        temp = now.minutes;
        if (argc >= 4) {
            if (parseField(argv[3], temp)) now.minutes = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[3]);
                return;
            }
        }

        temp = now.seconds;
        if (argc >= 5) {
            if (parseField(argv[4], temp)) now.seconds = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[4]);
                return;
            }
        }

        temp = now.monthDay;
        if (argc >= 6) {
            if (parseField(argv[5], temp)) now.monthDay = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[5]);
                return;
            }
        }

        temp = now.month;
        if (argc >= 7) {
            if (parseField(argv[6], temp)) now.month = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[6]);
                return;
            }
        }

        temp = now.year;
        if (argc >= 8) {
            if (parseField(argv[7], temp)) now.year = temp;
            else {
                stream.printf("Invalid field: %s\n", argv[7]);
                return;
            }
        }

        setTime(now);
        return;
    }

    if (flag == "sync") {
        sync();
        return;
    }

    stream.printf("unknown flag: %s\n", flag.data());
}

void Clock::update() {
    if (syncing) {
        // Sync successful
        if (connection.getState() == WiFiConnection::State::CONNECTED) {
            if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) {
                syncing = false;
                state   = State::SYNCED;
                stream.println("[CLOCK] Sync successful");
                connection.finish(this);
                return;
            }
        }

        // Sync timed out
        unsigned long now {millis()};
        if (now - syncStartTime >= config::CLOCK_SYNC_TIMEOUT_MS) {
            syncing = false;
            // state remains unchanged
            stream.println("[CLOCK] Sync timeout");
            connection.finish(this);
        }
    }
}

Clock::State Clock::getState() {
    return state;
}

void Clock::sync() {
    if (syncing == false) {
        connection.request(this);
        syncStartTime = millis();
        syncing       = true;
    }
}

void Clock::setTime(TimeFields tf) {
    tm t {toTm(tf)};
    struct timeval tv {};
    tv.tv_sec  = mktime(&t);
    tv.tv_usec = 0;
    settimeofday(&tv, nullptr);
    state = Clock::State::MANUAL;
}