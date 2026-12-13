#pragma once

#include "glad/gl.h"
#include "glm/glm.hpp"

#include <filesystem>
#include <optional>

// Compiles and attaches shaders to a shader program.
// Contains OpenGL calls, only use in the main graphics thread.
class Shader {
public:
    enum Type : GLuint {
        Vertex = GL_VERTEX_SHADER,
        Fragment = GL_FRAGMENT_SHADER,
        Geometry = GL_GEOMETRY_SHADER,
    };

    Shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path);
    ~Shader();

    Shader(const Shader& other) = delete;            // copy constructor
    Shader(Shader&& other) noexcept;                 // move constructor
    Shader& operator=(const Shader& other) = delete; // copy assignment
    Shader& operator=(Shader&& other) noexcept;      // move assignment

    GLuint id() const;
    void bind() const;

    void set_uniform(const std::string& name, bool value) const;
    void set_uniform(const std::string& name, int value) const;
    void set_uniform(const std::string& name, float value) const;
    void set_uniform(const std::string& name, const glm::vec2& value) const;
    void set_uniform(const std::string& name, const glm::vec3& value) const;
    void set_uniform(const std::string& name, const glm::vec4& value) const;
    void set_uniform(const std::string& name, const glm::mat2& value) const;
    void set_uniform(const std::string& name, const glm::mat3& value) const;
    void set_uniform(const std::string& name, const glm::mat4& value) const;

private:
    std::optional<std::string> parse_file(const std::filesystem::path& file_path);
    std::optional<GLuint> compile(const std::string& source, Shader::Type type);
    bool link(GLuint vertex_shader, GLuint fragment_shader);

private:
    GLuint program_id{};
};
