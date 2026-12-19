#pragma once

#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include "managers/input_manager.hpp"

#include <string>

class Window {
public:
    Window(int width, int height, std::string title, InputManager& input);
    ~Window();

    Window(const Window& other) = delete;            // copy constructor
    Window(Window&& other) = delete;                 // move constructor
    Window& operator=(const Window& other) = delete; // copy assignment
    Window& operator=(Window&& other) = delete;      // move assignment

    bool should_close();
    void poll_events();
    void swap_buffers();
    GLFWwindow* get_handle() const noexcept;

private:
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    static void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
    static void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);
    static void scroll_callback(GLFWwindow* window, double xoffset, double yoffset);

private:
    int width = 0;
    int height = 0;
    std::string title;
    InputManager& input;
    GLFWwindow* window_ptr = nullptr;
};
