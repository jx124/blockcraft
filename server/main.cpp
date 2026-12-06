#include "managers/server_network_manager.hpp"

int main() {
    using namespace std::chrono_literals;

    ServerNetworkManager network("tcp://*:5555");

    while (true) {
        network.poll();
    }
}
