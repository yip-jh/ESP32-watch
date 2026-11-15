#include "programs/stopwatch.hpp"
#include "data/duration.hpp"

// ======== HELPERS ========

const char* toString(Stopwatch::State state) {
    switch (state) {
        case Stopwatch::State::STARTED: return "Started";
        case Stopwatch::State::STOPPED: return "Stopped";
        case Stopwatch::State::RESET:   return "Reset";
    }
    return "Unknown";
}

void printTotalDuration(Stream& s, Duration d) {
    s.printf("Time: %02i:%02i:%02i.%03i", d.h, d.m, d.s, d.ms);
}

void printLapDuration(Stream& s, size_t lapNumber, Duration d) {
    s.printf("Lap %i: %02i:%02i:%02i.%03i", lapNumber, d.h, d.m, d.s, d.ms);
}

/// Print state, total duration, current lap duration, previous lap duration with line break
void printRunningInfo(
    Stream& s, Stopwatch::State state, size_t lapNumber, Duration totalDuration, Duration lapDuration) {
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

    // Update entry in laps array
    laps[lapCount - 1] = Lap {currentLapNumber, Duration::fromMillis(elapsedLapMs)};
}

// ======== PUBLIC METHODS ========

void Stopwatch::handle(size_t argc, const ArgArray& argv) {
    if (argc == 1) {
        printRunningInfo(
            stream, state, currentLapNumber, Duration::fromMillis(elapsedTotalMs), Duration::fromMillis(elapsedLapMs));
        return;
    } else {
        std::string_view flag = argv[1];
        if (flag == "state") {
            stream.printf("State: %s\n", toString(state));
            return;
        }

        if (flag == "start") {
            start();
            printRunningInfo(stream,
                             state,
                             currentLapNumber,
                             Duration::fromMillis(elapsedTotalMs),
                             Duration::fromMillis(elapsedLapMs));
            return;
        }

        if (flag == "stop") {
            stop();
            printRunningInfo(stream,
                             state,
                             currentLapNumber,
                             Duration::fromMillis(elapsedTotalMs),
                             Duration::fromMillis(elapsedLapMs));
            return;
        }

        if (flag == "press") {
            press();
            printRunningInfo(stream,
                             state,
                             currentLapNumber,
                             Duration::fromMillis(elapsedTotalMs),
                             Duration::fromMillis(elapsedLapMs));
            return;
        }

        if (flag == "reset") {
            reset();
            printRunningInfo(stream,
                             state,
                             currentLapNumber,
                             Duration::fromMillis(elapsedTotalMs),
                             Duration::fromMillis(elapsedLapMs));
            return;
        }

        if (flag == "lap") {
            if (state == State::STARTED) {
                // End current lap and print time
                printLapDuration(stream, currentLapNumber, Duration::fromMillis(elapsedLapMs));
                stream.println();
                lap();
            } else {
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
    lapCount         = 1;
    currentLapNumber = 1;
}

void Stopwatch::lap() {
    if (state == State::STARTED) {
        const unsigned long now {millis()};

        // Settle the current lap
        elapsedLapMs += now - referenceLapMs;
        laps[lapCount - 1] = Lap {currentLapNumber, Duration::fromMillis(elapsedLapMs)};
        lapCount++;
        currentLapNumber++;

        // If at max, shift laps left by 1 before adding new lap
        if (lapCount >= config::STOPWATCH_MAX_LAPS) {
            for (size_t i = 1; i < lapCount; ++i) laps[i - 1] = laps[i];
        }
        laps[lapCount - 1] = Lap {currentLapNumber, 0};

        // Reset duration and reference ms
        elapsedLapMs   = 0;
        referenceLapMs = now;
    }
}

Duration Stopwatch::getTime() {
    if (state == State::STARTED) updateElapsedTotal();
    return Duration::fromMillis(elapsedTotalMs);
}

const Stopwatch::LapArray& Stopwatch::getLaps() {
    if (state == State::STARTED) updateElapsedLap();
    return laps;
}

Stopwatch::State Stopwatch::getState() const {
    return state;
}
