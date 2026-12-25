#include "graphics/window.hpp"

#include "utility/log.hpp"

#include <stdexcept>
#include <utility>

Window::Window(int width, int height, std::string title, InputManager& input)
        : width(width), height(height), title(std::move(title)), input(input) {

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
    glfwSetWindowUserPointer(window_ptr, this);

    glfwSetKeyCallback(window_ptr, key_callback);
    glfwSetMouseButtonCallback(window_ptr, mouse_button_callback);
    glfwSetCursorPosCallback(window_ptr, cursor_position_callback);
    glfwSetScrollCallback(window_ptr, scroll_callback);

    if (!gladLoadGL(glfwGetProcAddress)) {
        throw std::runtime_error("Failed to initialize GLAD");
    }

    glfwSetFramebufferSizeCallback(window_ptr, framebuffer_size_callback);
    int framebuffer_width, framebuffer_height;
    glfwGetFramebufferSize(window_ptr, &framebuffer_width, &framebuffer_height);
    glViewport(0, 0, framebuffer_width, framebuffer_height);
}

Window::~Window() {
    if (window_ptr != nullptr) {
        LOG_DEBUG("Destroying Window");
        glfwDestroyWindow(window_ptr);
    }
}

bool Window::should_close() {
    return glfwWindowShouldClose(window_ptr);
}

void Window::poll_events() {
    glfwPollEvents();
}

void Window::swap_buffers() {
    glfwSwapBuffers(window_ptr);
}

GLFWwindow* Window::get_handle() const noexcept {
    return window_ptr;
}

void Window::framebuffer_size_callback(GLFWwindow* /*window*/, int width, int height) {
    glViewport(0, 0, width, height);
}

void Window::key_callback(GLFWwindow* window, int key, int /*scancode*/, int action, int /*mods*/) {
    Window* window_ptr = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (window_ptr != nullptr) {
        window_ptr->input.on_key(key, action);
    }
}

void Window::mouse_button_callback(GLFWwindow* window, int button, int action, int /*mods*/) {
    Window* window_ptr = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (window_ptr != nullptr) {
        window_ptr->input.on_button(button, action);
    }
}

void Window::cursor_position_callback(GLFWwindow* window, double xpos, double ypos) {
    Window* window_ptr = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (window_ptr != nullptr) {
        window_ptr->input.on_cursor(xpos, ypos);
    }
}

void Window::scroll_callback(GLFWwindow* window, double xoffset, double yoffset) {
    Window* window_ptr = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (window_ptr != nullptr) {
        window_ptr->input.on_scroll(xoffset, yoffset);
    }
}
