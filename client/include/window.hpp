#pragma once

#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include <string>

class Window {
public:
    Window(int width, int height, std::string title);
    Window() = default;
    ~Window();

    Window(const Window& other) = delete;            // copy constructor
    Window(Window&& other) noexcept;                 // move constructor
    Window& operator=(const Window& other) = delete; // copy assignment
    Window& operator=(Window&& other) noexcept;      // move assignment

    bool should_close();
    void process_input();
    void swap_buffers();

private:
    static void framebuffer_size_callback(GLFWwindow* window, int width, int height);
    static void process_input(GLFWwindow *window);

private:
    int width = 0;
    int height = 0;
    std::string title;
    GLFWwindow* window_ptr = nullptr;
};
