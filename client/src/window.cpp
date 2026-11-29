#include "window.hpp"

#include <iostream>
#include <stdexcept>
#include <utility>

Window::Window(int width, int height, std::string title)
        : width(width), height(height), title(std::move(title)) {

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    window_ptr = glfwCreateWindow(width, height, this->title.c_str(), NULL, NULL);
    if (window_ptr == nullptr) {
        throw std::runtime_error("Failed to create GLFW window");
    }
    glfwMakeContextCurrent(window_ptr);
    glfwSetFramebufferSizeCallback(window_ptr, framebuffer_size_callback);
}

Window::~Window() {
    if (window_ptr != nullptr) {
        std::cout << "Destroying Window" << std::endl;
        glfwDestroyWindow(window_ptr);
    }
}

Window::Window(Window&& other) noexcept {
    *this = std::move(other);
}

Window& Window::operator=(Window&& other) noexcept {
    if (this == &other) {
        return *this;
    }

    if (window_ptr != nullptr) {
        glfwDestroyWindow(window_ptr);
    }

    window_ptr = std::exchange(other.window_ptr, nullptr);
    width = other.width;
    height = other.height;
    title = std::move(other.title);
    return *this;
}

bool Window::should_close() {
    return glfwWindowShouldClose(window_ptr);
}

void Window::process_input() {
    Window::process_input(window_ptr);
}

void Window::swap_buffers() {
    glfwSwapBuffers(window_ptr);
}


void Window::framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

void Window::process_input(GLFWwindow *window) {
    if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
        glfwSetWindowShouldClose(window, true);
}

