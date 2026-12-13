#include "programs/clock.hpp"
#include "other/config.hpp"

#include "esp_sntp.h"

#include <string_view>
#include <time.h>

#include "other/helpers.hpp"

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

    // Set year to 2000 on startup
    setTime(TimeFields {});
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
        if (syncing)
            stream.print(" (syncing)");
        stream.println();
        return;
    }

    if (flag == "set") {
        if (argc < 8) {
            stream.println("Usage: clock set <hh> <mm> <ss> <dd> <mm> <yyyy>");
            return;
        }

        TimeFields now {getTimeFields()};
        if (!parseInt(argv[2], now.hour24))
            return;
        if (!parseInt(argv[3], now.minutes))
            return;
        if (!parseInt(argv[4], now.seconds))
            return;
        if (!parseInt(argv[5], now.monthDay))
            return;
        if (!parseInt(argv[6], now.month))
            return;
        if (!parseInt(argv[7], now.year))
            return;
        manualSetTime(now);
        return;
    }

    if (flag == "sync") {
        requestSync();
        return;
    }

    stream.printf("unknown flag: %s\n", flag.data());
}

void Clock::update() {
    if (syncing && connection.getState() == WiFiConnection::State::CONNECTED)
        if (sntp_get_sync_status() == SNTP_SYNC_STATUS_COMPLETED) {
            syncing = false;
            state   = State::SYNCED;
            stream.println("[CLOCK] Sync successful");
            connection.finish(this);
        }
}

Clock::State Clock::getState() const {
    return state;
}

void Clock::requestSync() {
    if (syncing == false) {
        connection.request(this);
        syncing = true;
    }
}

void Clock::cancelSync() {
    if (!syncing)
        return;
    syncing = false;
    stream.println("[CLOCK] Sync cancelled");
}

void Clock::setTime(TimeFields tf) {
    // Reject values out of range
    if (tf.year < config::MIN_YEAR || tf.year > config::MAX_YEAR || tf.month < 1 || tf.month > 12 || tf.monthDay < 1
        || tf.monthDay > daysInMonth(tf.month, tf.year) || tf.hour24 < 0 || tf.hour24 > 23 || tf.minutes < 0
        || tf.minutes > 59 || tf.seconds < 0 || tf.seconds > 59) {
        stream.println("[CLOCK] Invalid time");
        return;
    }

    tm t {tf.toTm()};

    // Check failure (mktime returns -1)
    const time_t seconds = mktime(&t);
    if (seconds == static_cast<time_t>(-1)) {
        stream.println("[CLOCK] Failed to convert time");
        return;
    }

    struct timeval tv {};
    tv.tv_sec  = seconds;
    tv.tv_usec = 0;
    if (settimeofday(&tv, nullptr) != 0) {
        stream.println("[CLOCK] Failed to set time");
        return;
    }
}

void Clock::manualSetTime(TimeFields tf) {
    setTime(tf);
    cancelSync();
    state = Clock::State::MANUAL;
}

bool Clock::isSyncing() const {
    return syncing;
}

TimeFields Clock::getTimeFields() const {
    return TimeFields::fromTm(getTm());
}
