#include "graphics/glfw_context.hpp"

#include "GLFW/glfw3.h"
#include "utility/log.hpp"

#include <stdexcept>

GLFWContext::GLFWContext() {
    if (!glfwInit()) {
        throw std::runtime_error("Cannot initialize GLFW");
    }
}

GLFWContext::~GLFWContext() {
    LOG_DEBUG("Destroying GLFW context");
    glfwTerminate();
}

