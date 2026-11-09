#include "programs/clock.hpp"
#include "config.hpp"

#include "esp_sntp.h"

#include <charconv>
#include <string_view>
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

// ======== PUBLIC METHODS ========

void Clock::init() {
    configTzTime(config::TZ, config::NTP_SERVER);
}

void Clock::handle(size_t argc, const ArgArray& argv) {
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

        auto parse = [&](int argcRequired, int& field) {
            int index {argcRequired - 1};
            if (argc < argcRequired) return true; // Skip

            std::string_view v = argv[index];
            if (v == "x" || v == "X") return true; // Skip

            int value {};
            auto [ptr, errorCode] = std::from_chars(v.data(), v.data() + v.size(), value);

            if (errorCode == std::errc {} && ptr == v.data() + v.size()) {
                field = value;
                return true; // Success
            } else {
                stream.printf("Invalid field: %s\n", argv[index].data());
                return false; // Error
            }
        };

        TimeFields now {getTimeFields()};
        if (!parse(3, now.hour24)) return;
        if (!parse(4, now.minutes)) return;
        if (!parse(5, now.seconds)) return;
        if (!parse(6, now.monthDay)) return;
        if (!parse(7, now.month)) return;
        if (!parse(8, now.year)) return;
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
        const unsigned long now {millis()};
        if (now - syncStartTime >= config::CLOCK_SYNC_TIMEOUT_MS) {
            syncing = false;
            // state remains unchanged
            stream.println("[CLOCK] Sync timeout");
            connection.finish(this);
        }
    }
}

Clock::State Clock::getState() const {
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

bool Clock::isSyncing() const {
    return syncing;
}

TimeFields Clock::getTimeFields() const {
    return TimeFields {getTm()};
}
