#pragma once
#include "config.hpp"
#include "data/duration.hpp"
#include "programs/program.hpp"

#include <array>

/// 24-hour stopwatch, caps at 23:59:59.999.
/// If maximum laps is exceeded, truncates earlier laps.
class Stopwatch : public Program {
public:
    enum class State {
        RESET,
        STARTED,
        STOPPED,
    };

    struct Lap {
        size_t number {1}; ///< Starts from 1
        Duration duration {};
    };

    using LapArray = std::array<Lap, config::STOPWATCH_MAX_LAPS>;

private:
    unsigned long elapsedTotalMs {};   ///< Total elapsed time, excludes paused time
    unsigned long elapsedLapMs {};     ///< Current lap elapsed time, excludes paused time
    unsigned long referenceTotalMs {}; ///< Millis when started / last stopped
    unsigned long referenceLapMs {};   ///< Millis when started / last stopped

    State state {State::RESET};

    LapArray laps {};    ///< Queue, stores the most recent laps if limit is exceeded
    size_t lapCount {1}; ///< Laps stored. Always at least 1

    size_t currentLapNumber {1}; ///< Total laps (can exceed max storable). Starts from 1

    void updateElapsedTotal(); // Add time passed since last reference time, set every start
    void updateElapsedLap();   // Add time passed since last reference time, set every start

public:
    Stopwatch(Stream& s) : Program {s} {}

    constexpr const char* getUsage() const override {
        return "stopwatch [state|start|stop|reset|lap]";
    }

    constexpr const char* getFullUsage() const override {
        return "stopwatch       | Get current stopwatch and lap time\n"
               "stopwatch state | Get stopwatch state \n"
               "stopwatch start | Start stopwatch \n"
               "stopwatch stop  | Stop stopwatch \n"
               "stopwatch press | Start / stop the stopwatch \n"
               "stopwatch reset | Reset the stopwatch \n"
               "stopwatch lap   | Lap stopwatch if running or get lap info if stopped\n"
               "stopwatch help  | View full usage";
    };

    void handle(size_t argc, const ArgArray& argv) override;

    void update(); ///< Update stopwatch
    void start();  ///< Start the stopwatch
    void stop();   ///< Stop the stopwatch
    void press();  ///< Start or stop the stopwatch
    void reset();  ///< Reset start and lap time, clear stored laps
    void lap();    ///< Store current lap time

    Duration getTime();                    ///< Get current total time
    const LapArray& getLaps();             ///< Get array of formatted lap timings
    const Stopwatch::Lap& getCurrentLap(); ///< Get current lap
    size_t getLapCount() const;            ///< Get number of laps stored
    State getState() const;                ///< Get stopwatch state (started, stopped or reset)
};