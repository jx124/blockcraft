#include "managers/server_network_manager.hpp"
#include "settings.hpp"

#include "utility/log.hpp"

#include "zmq_addon.hpp"
#include "world/chunk_protocol.hpp"
#include <algorithm>
#include <array>

ServerNetworkManager::ServerNetworkManager(std::string address)
        : context(1), socket(context, zmq::socket_type::router) {

    socket.set(zmq::sockopt::router_mandatory, 1);  // force router to throw an error when sending to unavailable peers
    socket.bind(address);

    pollitem = { socket, 0, ZMQ_POLLIN, 0 };
    LOG_INFO("Server started on {}", address);
}

void ServerNetworkManager::send_snapshot(const std::string& identity, const std::string& payload) {
    const std::array<zmq::const_buffer, 2> frames{zmq::buffer(identity), zmq::buffer(payload)};
    try {
        if (!zmq::send_multipart(socket, frames, zmq::send_flags::dontwait)) {
            LOG_ERROR("Client queue full");
        }
    } catch (const zmq::error_t& e) {
        LOG_ERROR("Send failed: {}", e.what());
    }
}

void ServerNetworkManager::send_ready(ServerChunkManager& chunks) {
    for (auto it = waiting.begin(); it != waiting.end();) {
        const ServerChunk* chunk = chunks.find_chunk(it->first);
        if (!chunk) {
            ++it;
            continue;
        }
        const std::string payload = chunk_protocol::snapshot(it->first, chunk->revision, chunk->data);
        for (const auto& identity : it->second) {
            send_snapshot(identity, payload);
        }
        chunks.unload_chunk(it->first);
        it = waiting.erase(it);
    }
}

void ServerNetworkManager::poll(ServerChunkManager& chunks, std::chrono::milliseconds timeout) {
    zmq::poll(&pollitem, 1, timeout);
    for (int i = 0; i < settings().requests_per_poll && (pollitem.revents & ZMQ_POLLIN); ++i) {
        std::vector<zmq::message_t> frames;
        if (!zmq::recv_multipart(socket, std::back_inserter(frames), zmq::recv_flags::dontwait)) {
            break;
        }
        if (frames.size() != 2) {
            continue;
        }
        const std::string identity = frames[0].to_string();
        glm::ivec3 position{};
        if (!chunk_protocol::read_request(frames[1].to_string_view(), position)) {
            continue;
        }
        if (chunks.request_chunk(position)) {
            std::vector<std::string>& clients = waiting[position];
            if (std::find(clients.begin(), clients.end(), identity) == clients.end()) {
                clients.push_back(identity);
            }
        }
    }
}
