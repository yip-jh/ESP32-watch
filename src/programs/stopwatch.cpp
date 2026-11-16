#include "programs/stopwatch.hpp"
#include "data/duration.hpp"

// ======== HELPERS ========

const char* toString(const Stopwatch::State state) {
    switch (state) {
        case Stopwatch::State::RESET:   return "Reset";
        case Stopwatch::State::RUNNING: return "Running";
        case Stopwatch::State::PAUSED:  return "Stopped";
        case Stopwatch::State::CAPPED:  return "Capped";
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

// ======== PUBLIC METHODS ========

void Stopwatch::handle(size_t argc, const ArgArray& argv) {
    if (argc == 1) {
        printRunningInfo(stream, this);
        return;
    } else {
        std::string_view flag {argv[1]};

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
            if (state == State::RUNNING) {
                // End current lap and print time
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

void Stopwatch::update() {
    if (state == State::RUNNING) {
        const unsigned long now {millis()};
        const unsigned long dt {now - referenceMs};

        // Update elapsed total
        elapsedTotalMs += dt;
        unsigned long msExceeded {};
        if (elapsedTotalMs > maxMs) {
            msExceeded     = elapsedTotalMs - maxMs;
            state          = State::CAPPED;
            elapsedTotalMs = maxMs;
        }

        // Update lap total
        elapsedLapMs += dt - msExceeded;
        referenceMs = now;

        // Update entry in laps array
        laps[lapCount - 1] = Lap {currentLapNumber, Duration::fromMs(elapsedLapMs)};
    }
}

void Stopwatch::start() {
    if (state == State::RESET || state == State::PAUSED) {
        referenceMs = millis();
        state       = State::RUNNING;
    } else {
        stream.printf("Stopwatch is already %s", (state == State::RUNNING) ? "running" : "capped");
    }
}

void Stopwatch::stop() {
    if (state == State::RUNNING) state = State::PAUSED;
    else stream.println("Stopwatch is not running");
}

void Stopwatch::press() {
    if (state == State::RUNNING) stop();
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
    if (state == State::RUNNING) {
        // Add current elapsedLapMs to current lap
        laps[lapCount - 1] = Lap {currentLapNumber, Duration::fromMs(elapsedLapMs)};
        elapsedLapMs       = 0;
        lapCount++;
        currentLapNumber++;

        // If at max, shift laps left by 1 before adding new lap

        if (lapCount > config::STOPWATCH_MAX_LAPS) {
            for (size_t i = 1; i < config::STOPWATCH_MAX_LAPS; ++i) laps[i - 1] = laps[i];
            lapCount = config::STOPWATCH_MAX_LAPS;
        }

        // Add new lap
        laps[lapCount - 1] = Lap {currentLapNumber, 0};
    } else stream.println("Stopwatch is not running");
}

Duration Stopwatch::getTime() const {
    return Duration::fromMs(elapsedTotalMs);
}

const Stopwatch::LapArray& Stopwatch::getLaps() const {
    return laps;
}

const Stopwatch::Lap& Stopwatch::getCurrentLap() const {
    return getLaps()[lapCount - 1];
}

size_t Stopwatch::getLapCount() const {
    return lapCount;
}

Stopwatch::State Stopwatch::getState() const {
    return state;
}
