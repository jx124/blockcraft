#pragma once

#include "glad/gl.h"
#include "glm/glm.hpp"

#include <filesystem>
#include <optional>

// Compiles and attaches shaders to a shader program.
// Contains OpenGL calls, only use in the main graphics thread.
class ShaderProgram {
public:
    enum Type : GLuint {
        Vertex = GL_VERTEX_SHADER,
        Fragment = GL_FRAGMENT_SHADER,
        Geometry = GL_GEOMETRY_SHADER,
    };

    ShaderProgram(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path);
    ~ShaderProgram();

    ShaderProgram(const ShaderProgram& other) = delete;            // copy constructor
    ShaderProgram(ShaderProgram&& other) noexcept;                 // move constructor
    ShaderProgram& operator=(const ShaderProgram& other) = delete; // copy assignment
    ShaderProgram& operator=(ShaderProgram&& other) noexcept;      // move assignment

    GLuint id();

    void set_uniform(const std::string& name, bool value);
    void set_uniform(const std::string& name, int value);
    void set_uniform(const std::string& name, float value);
    void set_uniform(const std::string& name, const glm::vec2& value);
    void set_uniform(const std::string& name, const glm::vec3& value);
    void set_uniform(const std::string& name, const glm::vec4& value);
    void set_uniform(const std::string& name, const glm::mat2& value);
    void set_uniform(const std::string& name, const glm::mat3& value);
    void set_uniform(const std::string& name, const glm::mat4& value);

private:
    std::optional<std::string> parse_file(const std::filesystem::path& file_path);
    std::optional<GLuint> compile(const std::string& source, ShaderProgram::Type type);
    bool link(GLuint vertex_shader, GLuint fragment_shader);

private:
    GLuint program_id{};
};
