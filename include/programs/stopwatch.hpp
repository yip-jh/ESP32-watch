#pragma once
#include "other/config.hpp"
#include "data/duration.hpp"
#include "programs/program.hpp"

#include <array>

/// 24-hour stopwatch with lap function (capped at 23:59:59.999)
/// Can store up to config::STOPWATCH_MAX_LAPS laps, truncates earliest laps past maximum.
/// Usage:
/// 1. Call update() regularly to update elapsed time.
/// 2. Use the stopwatch (`start()`, `stop()`, `press()`, `reset()`, `lap()`)
/// 3. Always check if `getState()` returns `CAPPED` and handle accordingly.
class Stopwatch : public Program {
public:
    enum class State {
        RESET,
        RUNNING,
        PAUSED,
        CAPPED,
    };

    struct Lap {
        size_t number {1}; ///< Starts from 1
        Duration duration {};
    };

    using LapArray = std::array<Lap, config::STOPWATCH_MAX_LAPS>;

private:
    const unsigned long maxMs {24UL * 60 * 60 * 1000 - 1}; ///< Maximum storable ms

    unsigned long elapsedTotalMs {}; ///< Total elapsed time, excludes paused time
    unsigned long elapsedLapMs {};   ///< Current lap elapsed time, excludes paused time
    unsigned long referenceMs {};    ///< Millis when last updated

    State state {State::RESET};

    LapArray laps {};    ///< Queue, stores the most recent laps if limit is exceeded
    size_t lapCount {1}; ///< Laps stored. Always at least 1

    size_t currentLapNumber {1}; ///< Total laps (can exceed max storable). Starts from 1

public:
    Stopwatch(Stream& s) : Program {s} {}

    constexpr const char* getUsage() const override {
        return "stopwatch [state|start|stop|reset|lap]";
    }

    constexpr const char* getFullUsage() const override {
        return "stopwatch       | Get current stopwatch state, total and lap time\n"
               "stopwatch start | Start stopwatch \n"
               "stopwatch stop  | Stop stopwatch \n"
               "stopwatch press | Start / stop the stopwatch \n"
               "stopwatch reset | Reset the stopwatch \n"
               "stopwatch lap   | Lap stopwatch if running or get lap info if stopped\n"
               "stopwatch help  | View full usage";
    }

    void handle(size_t argc, const ArgArray& argv) override;

    /// Update elapsed times (total and lap).
    /// If total elapsed time exceedes `maxMs`, caps it at `maxMs`, freezes lap time
    /// and changes `state` to `CAPPED`.
    void update();

    void start(); ///< Start the stopwatch if state is currently `RESET`/`PAUSED`
    void stop();  ///< Stop the stopwatch if state is currently `RUNNING`
    void press(); ///< Start or stop the stopwatch
    void reset(); ///< Reset start and lap time, clear stored laps, set state to `RESET`
    void lap();   ///< Store current lap time if state is currently `RUNNING`

    Duration getTime() const;                    ///< Get current total time
    const LapArray& getLaps() const;             ///< Get array of formatted lap timings
    const Stopwatch::Lap& getCurrentLap() const; ///< Get current lap
    size_t getLapCount() const;                  ///< Get number of laps stored
    State getState() const;                      ///< Get stopwatch state
};