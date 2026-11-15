#include "programs/stopwatch.hpp"

// ======== HELPERS ========

size_t toIndex(size_t lapNumber, size_t wrap) {
    return (lapNumber - 1) % wrap;
}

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
void printRunningInfo(
    Stream& s, Stopwatch::State state, size_t lapNumber, Stopwatch::Duration total, Stopwatch::Duration lap) {
    s.printf("State: %s", toString(state));
    s.print(" | ");
    printTotalDuration(s, total);
    s.print(" | ");
    printLapDuration(s, lapNumber, lap);
}

/// Order laps in ascending order
Stopwatch::LapArray orderLaps(Stopwatch::LapArray laps, size_t lastLapNumber) {
    if (lastLapNumber <= laps.size()) return laps;
    Stopwatch::LapArray out;
    size_t wrap = laps.size();
    for (size_t i = 0; i < wrap; ++i) out[i] = laps[toIndex(lastLapNumber + i, wrap)];
    return out;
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
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            start();
            return;
        }

        if (flag == "stop") {
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            stream.println();
            stop();
            return;
        }

        if (flag == "press") {
            stream.printf("State: %s\n", toString(state));
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            press();
            return;
        }

        if (flag == "reset") {
            reset();
            printRunningInfo(stream, state, currentLapNumber, toDuration(elapsedTotalMs), toDuration(elapsedLapMs));
            stream.println();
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
                size_t lastLapNumber = currentLapNumber - 1;
                size_t arraySize     = laps.size();
                auto orderedLaps     = orderLaps(laps, lastLapNumber);
                auto itemCount       = (lastLapNumber <= arraySize) ? lastLapNumber : arraySize;
                for (size_t i = 0; i < itemCount; ++i) {
                    auto lap = orderedLaps[i];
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
    currentLapNumber = 1;
}

void Stopwatch::lap() {
    if (state == State::STARTED) {
        const unsigned long now {millis()};

        // Store the lap and its duration
        elapsedLapMs += now - referenceLapMs;
        laps[toIndex(currentLapNumber, laps.size())] = Lap {currentLapNumber, toDuration(elapsedLapMs)};
        currentLapNumber++;

        // Reset duration and reference ms
        elapsedLapMs   = 0;
        referenceLapMs = now;
    }
}

Stopwatch::LapArray Stopwatch::getLaps() const {
    size_t lastLapNumber = currentLapNumber - 1;
    return orderLaps(laps, lastLapNumber);
}

Stopwatch::Duration Stopwatch::getLapTime() {
    if (state == State::STARTED) updateElapsedLap();
    return toDuration(elapsedLapMs);
}

Stopwatch::Duration Stopwatch::getTime() {
    if (state == State::STARTED) updateElapsedLap();
    return toDuration(elapsedTotalMs);
}

Stopwatch::State Stopwatch::getState() const {
    return state;
}
