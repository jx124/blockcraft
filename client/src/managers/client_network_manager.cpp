#include "managers/client_network_manager.hpp"
#include "settings.hpp"

#include "utility/log.hpp"

#include "managers/client_chunk_manager.hpp"
#include "world/chunk_protocol.hpp"

ClientNetworkManager::ClientNetworkManager()
        : context(1), socket(context, zmq::socket_type::dealer) {

    socket.set(zmq::sockopt::linger, 0);     // close socket immediately even with queued messages
    socket.set(zmq::sockopt::immediate, 1);  // do not internally queue messages to be sent
}

void ClientNetworkManager::connect(std::string host) {
    LOG_INFO("Connecting to {}", host);
    socket.connect(host);
}

bool ClientNetworkManager::request_chunk(glm::ivec3 position) {
    const std::string request = chunk_protocol::request(position);
    return socket.send(zmq::buffer(request), zmq::send_flags::dontwait).has_value();
}

void ClientNetworkManager::poll(ClientChunkManager& chunks) {
    for (int i = 0; i < runtime_settings().snapshots_per_frame; ++i) {
        zmq::message_t message;
        if (!socket.recv(message, zmq::recv_flags::dontwait)) {
            break;
        }
        glm::ivec3 position{};
        uint64_t revision{};
        ChunkData data;
        if (chunk_protocol::read_snapshot(message.to_string_view(), position, revision, data)) {
            chunks.receive_snapshot(position, std::move(data), revision);
        }
    }
}
