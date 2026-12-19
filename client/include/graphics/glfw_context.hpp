#pragma once

class GLFWContext {
public:
    GLFWContext();
    ~GLFWContext();

    GLFWContext(const GLFWContext& other) = delete;            // copy constructor
    GLFWContext(GLFWContext&& other) = delete;                 // move constructor
    GLFWContext& operator=(const GLFWContext& other) = delete; // copy assignment
    GLFWContext& operator=(GLFWContext&& other) = delete;      // move assignment
};
