#include "fixed_timestep.hpp"
#include "managers/server_chunk_manager.hpp"
#include "managers/server_network_manager.hpp"
#include "settings.hpp"

#include <chrono>
#include <iostream>

int main() try {
    const Settings& config = settings();
    ServerNetworkManager network(config.server_endpoint);
    ServerChunkManager chunks(config.worker_count);
    FixedTimestep simulation(config.ticks_per_second, config.max_frame_seconds);

    using Clock = std::chrono::steady_clock;
    Clock::time_point previous = Clock::now();
    while (true) {
        const Clock::time_point now = Clock::now();
        simulation.advance(std::chrono::duration<double>(now - previous).count());
        previous = now;
        while (simulation.consume_tick()) {
            chunks.update();
            network.send_ready(chunks);
        }

        // Wake for incoming requests or the next simulation tick, whichever comes first.
        const std::chrono::duration<double> remaining(simulation.seconds_until_tick());
        network.poll(chunks, std::chrono::ceil<std::chrono::milliseconds>(remaining));
    }
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
