#include "zmq.hpp"

#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "managers/input_manager.hpp"
#include "shader_program.hpp"
#include "window.hpp"

#include <iostream>

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main() {
    struct GLFWLifetime {
        ~GLFWLifetime() {
            std::cout << "Destroying GLFW context" << std::endl;
            glfwTerminate();
        }
    } glfw_lifetime;

    if (!glfwInit()) {
        std::cerr << "Cannot initialize GLFW" << std::endl;;
        return -1;
    }

    InputManager input;

    Window window(SCR_WIDTH, SCR_HEIGHT, "Blockcraft Client", input);

    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Cannot initialize GLAD" << std::endl;;
        return -1;
    }

    ShaderProgram shader_program("data/shaders/vertex.glsl", "data/shaders/fragment.glsl");

    float vertices[] = {
         0.5f,  0.5f, 0.0f,  // top right
         0.5f, -0.5f, 0.0f,  // bottom right
        -0.5f, -0.5f, 0.0f,  // bottom left
        -0.5f,  0.5f, 0.0f   // top left 
    };
    unsigned int indices[] = {  // note that we start from 0!
        0, 1, 3,  // first Triangle
        1, 2, 3   // second Triangle
    };
    unsigned int VBO, VAO, EBO;
    glGenVertexArrays(1, &VAO);
    glGenBuffers(1, &VBO);
    glGenBuffers(1, &EBO);
    glBindVertexArray(VAO);

    glBindBuffer(GL_ARRAY_BUFFER, VBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);

    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices), indices, GL_STATIC_DRAW);

    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(0);

    // note that this is allowed, the call to glVertexAttribPointer registered VBO as the vertex attribute's bound vertex buffer object so afterwards we can safely unbind
    glBindBuffer(GL_ARRAY_BUFFER, 0); 

    // remember: do NOT unbind the EBO while a VAO is active as the bound element buffer object IS stored in the VAO; keep the EBO bound.
    //glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    // You can unbind the VAO afterwards so other VAO calls won't accidentally modify this VAO, but this rarely happens. Modifying other
    // VAOs requires a call to glBindVertexArray anyways so we generally don't unbind VAOs (nor VBOs) when it's not directly necessary.
    glBindVertexArray(0); 

    while (!window.should_close()) {
        input.begin_frame();
        window.poll_events();

        glClearColor(0.2f, 0.3f, 0.3f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(shader_program.id());
        glBindVertexArray(VAO); // seeing as we only have a single VAO there's no need to bind it every time, but we'll do so to keep things a bit more organized
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
 
        window.swap_buffers();
    }

    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);

    return 0;

    //zmq::context_t context(1);
    //zmq::socket_t socket(context, zmq::socket_type::req);

    //std::cout << "Connecting to hello world server..." << std::endl;
    //socket.connect("tcp://localhost:5555");

    //// send 10 requests, waiting each time for a response
    //for (int i = 0; i < 10; i++) {
    //    zmq::message_t request(5);
    //    std::memcpy(request.data(), "hello", 5);
    //    std::cout << "Sending hello " << i << "..." << std::endl;
    //    socket.send(request, zmq::send_flags::none);

    //    // get reply
    //    zmq::message_t reply;
    //    auto result = socket.recv(reply, zmq::recv_flags::none);
    //    if (result.value_or(0) != 0) {
    //        std::cout << "Received world " << i << std::endl;
    //    } else {
    //        std::cout << "Received nothing" << std::endl;
    //    }
    //}
}
