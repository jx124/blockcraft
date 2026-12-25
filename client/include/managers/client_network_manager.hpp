#pragma once

#include "zmq.hpp"

#include "world/chunk_data.hpp"

#include <string>

class ClientChunkManager;

class ClientNetworkManager {
public:
    ClientNetworkManager();

    void connect(std::string host);
    void poll(ClientChunkManager& chunks);
    bool request_chunk(glm::ivec3 position);

private:
    zmq::context_t context;
    zmq::socket_t socket;
};
