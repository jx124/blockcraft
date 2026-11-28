#include "zmq.hpp"

#include <cstring>
#include <iostream>
#include <string_view>
#include <thread>

int main() {
    using namespace std::chrono_literals;

    constexpr int num_threads = 2;
    zmq::context_t context(num_threads);
    zmq::socket_t socket(context, zmq::socket_type::rep);
    socket.bind("tcp://*:5555");

    while (true) {
        zmq::message_t request;

        // wait for the next request from client
        auto result = socket.recv(request, zmq::recv_flags::none);
        if (result.value_or(0) == 0) {
            // ensure that bytes received is non-zero
            continue;
        }
        std::cout << "Received hello" << std::endl;

        // do some work
        std::this_thread::sleep_for(500ms);

        // send reply back to client
        constexpr std::string_view reply_str = "World";
        zmq::message_t reply(reply_str.length());
        std::memcpy(reply.data(), reply_str.data(), reply_str.length());
        socket.send(reply, zmq::send_flags::none);
    }

    return 0;
}
