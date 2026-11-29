#include "zmq.hpp"

#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include <cstring>
#include <iostream>

int main() {
    if (!glfwInit()) {
        throw std::runtime_error("Cannot initialize GLFW");
    }

    zmq::context_t context(1);
    zmq::socket_t socket(context, zmq::socket_type::req);

    std::cout << "Connecting to hello world server..." << std::endl;
    socket.connect("tcp://localhost:5555");

    // send 10 requests, waiting each time for a response
    for (int i = 0; i < 10; i++) {
        zmq::message_t request(5);
        std::memcpy(request.data(), "hello", 5);
        std::cout << "Sending hello " << i << "..." << std::endl;
        socket.send(request, zmq::send_flags::none);

        // get reply
        zmq::message_t reply;
        auto result = socket.recv(reply, zmq::recv_flags::none);
        if (result.value_or(0) != 0) {
            std::cout << "Received world " << i << std::endl;
        } else {
            std::cout << "Received nothing" << std::endl;
        }
    }
}
