#pragma once

#include "zmq.hpp"
#include "managers/server_chunk_manager.hpp"

#include <chrono>
#include <string>
#include <unordered_map>
#include <vector>

class ServerNetworkManager {
public:
    ServerNetworkManager(std::string address);

    void send_ready(ServerChunkManager& chunks);
    void poll(ServerChunkManager& chunks, std::chrono::milliseconds timeout);

private:
    zmq::context_t context;
    zmq::socket_t socket;
    zmq::pollitem_t pollitem;
    void send_snapshot(const std::string& identity, const std::string& payload);
    std::unordered_map<glm::ivec3, std::vector<std::string>, ChunkPositionHash> waiting;
};
