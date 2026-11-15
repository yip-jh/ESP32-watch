#include "programs/stopwatch.hpp"
#include "data/duration.hpp"

// ======== HELPERS ========

const char* toString(const Stopwatch::State state) {
    switch (state) {
        case Stopwatch::State::STARTED: return "Started";
        case Stopwatch::State::STOPPED: return "Stopped";
        case Stopwatch::State::RESET:   return "Reset";
    }
    return "Unknown";
}

void printTotalDuration(Stream& s, const Duration& d) {
    s.printf("Time: %02i:%02i:%02i.%03i", d.h, d.m, d.s, d.ms);
}

void printLapDuration(Stream& s, const Stopwatch::Lap& l) {
    Duration d = l.duration;
    s.printf("Lap %i: %02i:%02i:%02i.%03i", l.number, d.h, d.m, d.s, d.ms);
}

/// Print state, total duration, current lap duration, previous lap duration with line break
void printRunningInfo(Stream& s, Stopwatch* sw) {
    Stopwatch::State state = sw->getState();
    Duration totalDuration = sw->getTime();
    Stopwatch::Lap lap     = sw->getCurrentLap();

    s.printf("State: %s", toString(state));
    s.print(" | ");
    printTotalDuration(s, totalDuration);
    s.print(" | ");
    printLapDuration(s, lap);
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
        if (state == State::STARTED) {
            updateElapsedTotal();
            updateElapsedLap();
        }
        printRunningInfo(stream, this);
        return;
    } else {
        std::string_view flag = argv[1];
        if (flag == "state") {
            stream.printf("State: %s\n", toString(state));
            return;
        }

        if (flag == "start") {
            start();
            printRunningInfo(stream, this);
            return;
        }

        if (flag == "stop") {
            stop();
            printRunningInfo(stream, this);
            return;
        }

        if (flag == "press") {
            press();
            printRunningInfo(stream, this);
            return;
        }

        if (flag == "reset") {
            reset();
            printRunningInfo(stream, this);
            return;
        }

        if (flag == "lap") {
            if (state == State::STARTED) {
                // End current lap and print time
                updateElapsedLap();
                printLapDuration(stream, getCurrentLap());
                stream.println();
                lap();
            } else {
                // Print time for all laps
                for (size_t i = 0; i < lapCount; ++i) {
                    auto lap = laps[i];
                    printLapDuration(stream, lap);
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

const Stopwatch::Lap& Stopwatch::getCurrentLap() {
    return getLaps()[lapCount - 1];
}

size_t Stopwatch::getLapCount() const {
    return lapCount;
}

Stopwatch::State Stopwatch::getState() const {
    return state;
}
