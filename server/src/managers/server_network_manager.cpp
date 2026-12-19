#include "managers/server_network_manager.hpp"

#include "blockcraft/log.hpp"

#include "zmq_addon.hpp"

ServerNetworkManager::ServerNetworkManager(std::string address)
        : context(1), socket(context, zmq::socket_type::router) {

    socket.set(zmq::sockopt::router_mandatory, 1);  // force router to throw an error when sending to unavailable peers
    socket.bind(address);

    pollitem = { socket, 0, ZMQ_POLLIN, 0 };
    LOG_INFO("Server started on {}", address);
}

void ServerNetworkManager::poll() {
    zmq::poll(&pollitem, 1, std::chrono::milliseconds(10));

    if (pollitem.revents & ZMQ_POLLIN) {
        std::vector<zmq::message_t> frames;

        while (true) {
            auto received = zmq::recv_multipart(
                socket,
                std::back_inserter(frames),
                zmq::recv_flags::dontwait
            );

            if (!received) {
                break;
            }

            // ROUTER receives [client identity][payload].
            if (frames.size() != 2) {
                continue;
            }

            LOG_TRACE("Received from {}: {}", frames[0].to_string(), frames[1].to_string());

            frames[1] = zmq::message_t("reply " + frames[1].to_string());

            try {
                auto sent = zmq::send_multipart(
                    socket,
                    frames,
                    zmq::send_flags::dontwait
                );

                if (!sent) {
                    LOG_ERROR("Client queue full");
                }
            } catch (const zmq::error_t& e) {
                LOG_ERROR("Send failed: {}", e.what());
            }

            frames.clear();
        }

    }
}

void ServerNetworkManager::enqueue(std::string msg) {
    outgoing_queue.push_back(std::move(msg));
}
