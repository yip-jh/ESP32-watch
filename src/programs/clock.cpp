#include "programs/clock.hpp"
#include "config.hpp"

#include "esp_sntp.h"

#include <string_view>
#include <time.h>

#include "helpers.hpp"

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
        setTime(now);
        return;
    }

    if (flag == "sync") {
        requestSync();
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

void Clock::requestSync() {
    if (syncing == false) {
        connection.request(this);
        syncStartTime = millis();
        syncing       = true;
    }
}

void Clock::cancelSync() {
    if (!syncing)
        return;
    syncing       = false;
    syncStartTime = 0;
    connection.finish(this);
    stream.println("[CLOCK] Sync cancelled");
}

void Clock::setTime(TimeFields tf) {
    cancelSync();

    tm t {tf.toTm()};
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
    return TimeFields::fromTm(getTm());
}
