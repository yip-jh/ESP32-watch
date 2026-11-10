#include "programs/stopwatch.hpp"

// ======== HELPERS ========

constexpr Stopwatch::Duration toDuration(unsigned long ms) {
    Stopwatch::Duration out;
    // Cap at 23:59:59.999
    unsigned long msInOneDay = 24UL * 60 * 60 * 1000;
    if (ms >= msInOneDay) ms = msInOneDay - 1;

    // Fill fields
    out.h  = ms / (60UL * 60 * 1000);
    ms     = ms % (60UL * 60 * 1000);
    out.m  = ms / (60UL * 1000);
    ms     = ms % (60UL * 1000);
    out.s  = ms / 1000UL;
    out.ms = ms % 1000UL;
    return out;
}

const char* toString(Stopwatch::State state) {
    switch (state) {
        case Stopwatch::State::STARTED: return "Started";
        case Stopwatch::State::STOPPED: return "Stopped";
        case Stopwatch::State::RESET:   return "Reset";
    }
    return "Unknown";
}

void printTotalDuration(Stream& s, Stopwatch::Duration d) {
    s.printf("Time: %02i:%02i:%02i.%03i", d.h, d.m, d.s, d.ms);
}

void printLapDuration(Stream& s, size_t lapNumber, Stopwatch::Duration d) {
    s.printf("Lap %i: %02i:%02i:%02i.%03i", lapNumber, d.h, d.m, d.s, d.ms);
}

/// Print state, total duration, current lap duration, previous lap duration with line break
void printRunningInfo(Stream& s,
                      Stopwatch::State state,
                      size_t lapNumber,
                      Stopwatch::Duration totalDuration,
                      Stopwatch::Duration lapDuration) {
    s.printf("State: %s", toString(state));
    s.print(" | ");
    printTotalDuration(s, totalDuration);
    s.print(" | ");
    printLapDuration(s, lapNumber, lapDuration);
    s.println();
}

// ======== PRIVATE METHODS ========

void Stopwatch::updateElapsedTotal() {
    const unsigned long now = millis();
    elapsedTotalMs += now - referenceTotalMs;
    referenceTotalMs = now;
}

void Stopwatch::updateElapsedLap() {
    const unsigned long now = millis();

    elapsedLapMs += now - referenceLapMs;
    referenceLapMs = now;
}

// ======== PUBLIC METHODS ========

void Stopwatch::handle(size_t argc, const ArgArray& argv) {
    if (argc == 1) {
        printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
        return;
    } else {
        std::string_view flag = argv[1];
        if (flag == "state") {
            stream.printf("State: %s\n", toString(state));
            return;
        }

        if (flag == "start") {
            start();
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            return;
        }

        if (flag == "stop") {
            stop();
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            return;
        }

        if (flag == "press") {
            press();
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            return;
        }

        if (flag == "reset") {
            reset();
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            return;
        }

        if (flag == "lap") {
            if (state == State::STARTED) {
                // End current lap and print time
                printLapDuration(stream, currentLapNumber, toDuration(elapsedLapMs));
                stream.println();
                lap();
            } else {
                if (currentLapNumber == 1) {
                    stream.println("No laps recorded");
                    return;
                }

                // Print time for all laps
                for (size_t i = 0; i < lapCount; ++i) {
                    auto lap = laps[i];
                    printLapDuration(stream, lap.number, lap.duration);
                    stream.println();
                }
            }
            return;
        }

        if (flag == "help") {
            stream.println(getFullUsage());
            return;
        }

        stream.printf("unknown flag: %s\n", flag.data());
    }
}

void Stopwatch::update() {
    if (state == State::STARTED) {
        updateElapsedTotal();
        updateElapsedLap();
    }
}

void Stopwatch::start() {
    if (state == State::STARTED) {
        stream.println("Already started");
        return;
    }

    const unsigned long now {millis()};
    referenceTotalMs = now;
    referenceLapMs   = now;
    state            = State::STARTED;
}

void Stopwatch::stop() {
    if (state != State::STARTED) {
        stream.println("Already stopped/reset");
        return;
    }
    updateElapsedTotal();
    updateElapsedLap();
    state = State::STOPPED;
}

void Stopwatch::press() {
    if (state == State::STARTED) stop();
    else start();
}

void Stopwatch::reset() {
    elapsedTotalMs = 0;
    elapsedLapMs   = 0;
    state          = State::RESET;
    laps.fill({});
    lapCount         = 0;
    currentLapNumber = 1;
}

void Stopwatch::lap() {
    if (state == State::STARTED) {
        const unsigned long now {millis()};

        // Store the lap and its duration
        elapsedLapMs += now - referenceLapMs;

        const size_t totalLaps     = currentLapNumber - 1;
        const bool maxLapsExceeded = totalLaps > config::STOPWATCH_MAX_LAPS;

        if (maxLapsExceeded) {
            // shift left by 1
            for (size_t i = 1; i < lapCount; ++i) laps[i - 1] = laps[i];
        }

        laps[lapCount++] = Lap {currentLapNumber++, toDuration(elapsedLapMs)};

        // Reset duration and reference ms
        elapsedLapMs   = 0;
        referenceLapMs = now;
    }
}

Stopwatch::Duration Stopwatch::getTime() {
    if (state == State::STARTED) updateElapsedTotal();
    return toDuration(elapsedTotalMs);
}

const Stopwatch::LapArray& Stopwatch::getLaps() {
    if (state == State::STARTED) updateElapsedLap();
    return laps;
}

Stopwatch::State Stopwatch::getState() const {
    return state;
}
