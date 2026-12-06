#pragma once

#include "zmq.hpp"

#include <deque>
#include <string>

class ClientNetworkManager {
public:
    ClientNetworkManager();

    void connect(std::string host);
    void poll();
    void enqueue(std::string msg);

private:
    zmq::context_t context;
    zmq::socket_t socket;
    zmq::pollitem_t pollitem;
    std::deque<std::string> incoming_queue{};
    std::deque<std::string> outgoing_queue{};
};
