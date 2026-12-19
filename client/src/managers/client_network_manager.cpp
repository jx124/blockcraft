#include "managers/client_network_manager.hpp"

#include "blockcraft/log.hpp"

#include <chrono>

ClientNetworkManager::ClientNetworkManager()
        : context(1), socket(context, zmq::socket_type::dealer) {

    socket.set(zmq::sockopt::routing_id, "client 1");
    socket.set(zmq::sockopt::linger, 0);     // close socket immediately even with queued messages
    socket.set(zmq::sockopt::immediate, 1);  // do not internally queue messages to be sent
    pollitem = { socket, 0, ZMQ_POLLIN, 0 };
}

void ClientNetworkManager::connect(std::string host) {
    LOG_INFO("Connecting to {}", host);
    socket.connect(host);
}

void ClientNetworkManager::poll() {
    while (!outgoing_queue.empty()) {
        const std::string& msg = outgoing_queue.front();
        LOG_TRACE("Sent: {}", msg);

        auto result = socket.send(zmq::buffer(msg), zmq::send_flags::dontwait);
        if (!result) {
            // TODO: error handling
            LOG_ERROR("Failed to send: {}", msg);
        }
        outgoing_queue.pop_front();
    }

    zmq::poll(&pollitem, 1, std::chrono::milliseconds(0));

    if (pollitem.revents & ZMQ_POLLIN) {
        zmq::message_t reply;

        while(socket.recv(reply, zmq::recv_flags::dontwait)) {
            LOG_TRACE("Received: {}", reply.to_string());
        }
    }
}

void ClientNetworkManager::enqueue(std::string msg) {
    outgoing_queue.push_back(std::move(msg));
}
