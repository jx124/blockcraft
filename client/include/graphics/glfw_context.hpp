#pragma once

class GLFWContext {
public:
    GLFWContext();
    ~GLFWContext();

    GLFWContext(const GLFWContext& other) = delete;
    GLFWContext(GLFWContext&& other) = delete;
    GLFWContext& operator=(const GLFWContext& other) = delete;
    GLFWContext& operator=(GLFWContext&& other) = delete;
};
