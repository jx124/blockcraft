#pragma once

#include <algorithm>

class FixedTimestep {
public:
    FixedTimestep(int ticks_per_second, double max_frame_seconds)
        : rate(ticks_per_second), max_frame(max_frame_seconds) {}

    void advance(double elapsed_seconds) {
        // Keep the remainder in ticks so consuming a whole tick is exact.
        pending += std::clamp(elapsed_seconds, 0.0, max_frame) * rate;
    }

    bool consume_tick() {
        // At 30 FPS, three frames of 2/3 tick can end just below the second tick.
        constexpr double tolerance = 1e-12;
        if (pending < 1.0 - tolerance) {
            return false;
        }
        pending = std::max(0.0, pending - 1.0);
        return true;
    }

    double tick_seconds() const { return 1.0 / rate; }
    double seconds_until_tick() const { return std::max(0.0, 1.0 - pending) / rate; }
    float alpha() const { return static_cast<float>(pending); }

private:
    double rate;
    double max_frame;
    double pending = 0.0;
};
