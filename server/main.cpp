#include "managers/server_chunk_manager.hpp"
#include "managers/server_network_manager.hpp"

int main() {
    ServerNetworkManager network("tcp://*:5555");
    ServerChunkManager chunks;

    while (true) {
        chunks.update();
        network.poll(chunks);
    }
}
