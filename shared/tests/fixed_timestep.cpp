#include "fixed_timestep.hpp"

#include <iostream>

int main() {
    for (int fps : {10, 20, 30, 60, 144, 240}) {
        FixedTimestep simulation(20, 0.25);
        int ticks = 0;
        for (int frame = 0; frame < fps; ++frame) {
            simulation.advance(1.0 / fps);
            while (simulation.consume_tick()) {
                ++ticks;
            }
        }
        if (ticks != 20 || simulation.alpha() > 1e-6f) {
            std::cerr << "Expected 20 ticks in one second at " << fps << " FPS\n";
            return 1;
        }
    }

    FixedTimestep simulation(20, 0.25);
    simulation.advance(0.025);
    if (simulation.consume_tick() || simulation.alpha() != 0.5f) {
        std::cerr << "Expected half a tick of interpolation\n";
        return 1;
    }
    simulation.advance(1.0);
    int ticks = 0;
    while (simulation.consume_tick()) {
        ++ticks;
    }
    if (ticks != 5 || simulation.alpha() != 0.5f) {
        std::cerr << "A stall should add at most five ticks and preserve the remainder\n";
        return 1;
    }
}
