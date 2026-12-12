#pragma once

/// Tracks a value across updates and reports changes from the previous value.
template <typename T>
class StateValue {
private:
    T current {};
    T prev {};
    bool change {true};
    bool justReset {true}; ///< If true, next changed() after update() is always true

public:
    StateValue() = default;

    /// Update the newest value
    void update(const T& value) {
        change    = justReset || (current != value);
        justReset = false;
        prev      = current;
        current   = value;
    }

    /// Get whether the stored value changed after the most recent `update()`
    bool changed() const { return change; }

    /// Force the next `update()` to report a change
    void reset() {
        change    = true;
        justReset = true;
    }
};
