#pragma once
#include "other/config.hpp"
#include "programs/program.hpp"
#include "data/duration.hpp"

/// Single 24-hour timer, maximum 23:59:59
/// Usage:
/// 1. Set a non-zero duration using `set(duration)`.
/// 2. Use the timer (`start()`, `pause()`, `press()`, `reset()`).
/// 3. Call `update()` regularly to update remaining time.
/// 4. If `getState()` returns `State::ENDED`, timer is finished.
class Timer : public Program {
public:
    enum class State {
        RESET,
        RUNNING,
        PAUSED,
        ENDED, // Timer finished
    };

private:
    Duration startDuration {};        ///< Duration to reset to
    unsigned long remainingMs {};     ///< Remaining milliseconds
    unsigned long referenceMillis {}; ///< millis() value at last start/stop

    State state {State::RESET};

    void updateRemainingTime();

public:
    Timer(Stream& s) : Program {s} {}

    constexpr const char* getUsage() const override {
        return "timer [state|set|reset|start|pause|dismiss]";
    }

    constexpr const char* getFullUsage() const override {
        return "timer                    | Get state and current remaining time\n"
               "timer set <hh> <mm> <ss> | Set the timer duration (only in reset state) \n"
               "timer reset              | Reset/dismiss timer \n"
               "timer start              | Start timer \n"
               "timer pause              | Pause timer \n"
               "timer press              | Start/stop/reset timer \n"
               "timer help               | View full usage";
    };

    void handle(size_t argc, const ArgArray& argv) override;

    void update();        ///< Update timer. Check if state is ENDED after this
    void set(Duration d); ///< Set timer (forces reset)
    void reset();         ///< Reset timer
    void press();         ///< Start or pause the timer
    bool start();         ///< Start timer if reset or paused. Return false if start duration is 0
    void pause();         ///< Pause timer if running

    Duration getStartDuration() const; ///< Get start duration
    Duration getRemainingTime();       ///< Get remaining timer duration
    State getState() const;            ///< Get stopwatch state (started, stopped or reset)
};