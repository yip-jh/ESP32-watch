#include "programs/timer.hpp"

#include <string_view>

#include "other/helpers.hpp"

// ======== HELPERS ========

static void printDuration(Stream& s, const Duration& d) {
    s.printf("%02i:%02i:%02i.%03i", d.h, d.m, d.s, d.ms);
}

static constexpr const char* toString(Timer::State state) {
    switch (state) {
        case Timer::State::RESET:   return "Reset";
        case Timer::State::RUNNING: return "Running";
        case Timer::State::PAUSED:  return "Paused";
        case Timer::State::ENDED:   return "Ended";
    }
    return "Unknown";
}

static void printRunningInfo(Stream& s, Timer* t) {
    s.printf("State: %s | Remaining: ", toString(t->getState()));
    printDuration(s, t->getRemainingTime());
    s.println();
}

// ======== PRIVATE METHODS ========

void Timer::updateRemainingTime() {
    unsigned long now {millis()};
    unsigned long elapsedTime = now - referenceMillis;
    remainingMs               = (elapsedTime >= remainingMs) ? 0 : remainingMs - elapsedTime;
    referenceMillis           = now;
}

// ======== PUBLIC METHODS ========

void Timer::update() {
    if (state == State::RUNNING) {
        updateRemainingTime();
        if (remainingMs == 0) {
            stream.println("[TIMER] Time's up");
            state = State::ENDED;
        }
    }
}

void Timer::handle(size_t argc, const ArgArray& argv) {
    if (argc == 1) {
        stream.printf("State: %s | Remaining: ", toString(state));
        printDuration(stream, getRemainingTime());
        stream.println();
        return;
    }

    std::string_view flag {argv[1]};

    if (flag == "set") {
        if (argc < 5)
            stream.println("Usage: timer set <hh> <mm> <ss>");
        else {
            int hours;
            int minutes;
            int seconds;

            if (!parseInt(argv[2], hours) || hours < 0 || hours >= config::TIMER_MAX_HOURS)
                stream.printf("<hh> is invalid or outside valid range (0-%lu)\n", config::TIMER_MAX_HOURS - 1);
            else if (!parseInt(argv[3], minutes) || minutes < 0 || minutes > 59)
                stream.println("<mm> is invalid or outside valid range (0-59)");
            else if (!parseInt(argv[4], seconds) || seconds < 0 || seconds > 59)
                stream.println("<ss> is invalid or outside valid range (0-59)");
            else {
                set({0, static_cast<uint8_t>(seconds), static_cast<uint8_t>(minutes), static_cast<uint8_t>(hours)});
                printRunningInfo(stream, this);
            }
        }
    }

    if (flag == "reset") {
        reset();
        printRunningInfo(stream, this);
        return;
    }

    if (flag == "start") {
        if (state == State::ENDED)
            stream.println("Timer ended, reset first");
        else if (!start())
            stream.println("Failed to start: Duration is set to 0");
        else
            printRunningInfo(stream, this);
        return;
    }

    if (flag == "pause") {
        pause();
        printRunningInfo(stream, this);
        return;
    }

    if (flag == "press") {
        press();
        printRunningInfo(stream, this);
        return;
    }

    if (flag == "help") {
        stream.println(getFullUsage());
        return;
    }

    stream.printf("unknown flag: %s\n", flag.data());
}

void Timer::set(Duration d) {
    if (d.h >= config::TIMER_MAX_HOURS)
        d.h = static_cast<uint8_t>(config::TIMER_MAX_HOURS - 1);

    startDuration = d;
    reset();
}

void Timer::reset() {
    state       = State::RESET;
    remainingMs = startDuration.toMs();
}

void Timer::press() {
    if (state == State::RUNNING)
        pause();
    else if (state == State::RESET || state == State::PAUSED)
        start();
    else if (state == State::ENDED)
        reset();
}

bool Timer::start() {
    if (state == State::RESET || state == State::PAUSED) {
        referenceMillis = millis();
        state           = State::RUNNING;
    }
    return true;
}

void Timer::pause() {
    if (state == State::RUNNING) {
        updateRemainingTime();
        referenceMillis = millis();
        state           = State::PAUSED;
    }
}

Duration Timer::getStartDuration() const {
    return startDuration;
}

Duration Timer::getRemainingTime() {
    if (state == State::RUNNING)
        updateRemainingTime();

    return Duration::fromMs(remainingMs, config::TIMER_MAX_HOURS);
}

Timer::State Timer::getState() const {
    return state;
}
