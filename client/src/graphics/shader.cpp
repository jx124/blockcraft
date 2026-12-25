#include "graphics/shader.hpp"

#include "utility/log.hpp"

#include "glm/ext.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

Shader::Shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path) 
        : id(glCreateProgram()) {

    std::optional<std::string> vertex_source = parse_file(vertex_path);
    std::optional<std::string> fragment_source = parse_file(fragment_path);

    if (!vertex_source || !fragment_source) {
        throw std::runtime_error("Could not read shader files");
    }

    std::optional<GLuint> vertex_shader = compile(vertex_source.value(), Type::Vertex);
    std::optional<GLuint> fragment_shader = compile(fragment_source.value(), Type::Fragment);

    if (!vertex_shader || !fragment_shader) {
        throw std::runtime_error("Could not compile shader files");
    }

    bool success = link(vertex_shader.value(), fragment_shader.value());

    if (!success) {
        throw std::runtime_error("Could not link shader files");
    }

    glDetachShader(id, vertex_shader.value());
    glDetachShader(id, fragment_shader.value());
    glDeleteShader(vertex_shader.value());
    glDeleteShader(fragment_shader.value());
}

Shader::~Shader() {
    if (id != 0) {
        LOG_DEBUG("Destroying Shader {}", id);
        glDeleteProgram(id);
    }
}

Shader::Shader(Shader&& other) noexcept
    : id(std::exchange(other.id, 0)),
      uniform_locations(std::move(other.uniform_locations)) {}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        if (id != 0) {
            glDeleteProgram(id);
        }
        id = std::exchange(other.id, 0);
        uniform_locations = std::move(other.uniform_locations);
    }
    return *this;
}

GLuint Shader::program_id() const {
    return id;
}

std::optional<std::string> Shader::parse_file(const std::filesystem::path& file_path) {
    std::ifstream file{ file_path };

    if (!file.is_open()) {
        LOG_ERROR("Error opening shader file '{}'", file_path.c_str());
        return std::nullopt;
    }

    std::stringstream file_stream{};

    file_stream << file.rdbuf();
    file.close();

    if (file_stream.bad()) {
        LOG_ERROR("Error reading shader file '{}'", file_path.c_str());
        return std::nullopt;
    }

    return { file_stream.str() };
}

std::optional<GLuint> Shader::compile(const std::string& source, Shader::Type type) {
    GLuint shader = glCreateShader(type);
    const char* source_c_str = source.c_str();
    glShaderSource(shader, 1, &source_c_str, nullptr);
    glCompileShader(shader);

    int success{};
    char log[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    const char* shader_type_name{};
    switch (type) {
        case Shader::Type::Vertex:
            shader_type_name = "vertex";
            break;
        case Shader::Type::Fragment:
            shader_type_name = "fragment";
            break;
        case Shader::Type::Geometry:
            shader_type_name = "geometry";
            break;
    }

    if (!success) {
        glGetShaderInfoLog(shader, 512, NULL, log);
        LOG_ERROR("Error reading compiling {} shader:\n{}", shader_type_name, log);
        return std::nullopt;
    }

    return { shader };
}

bool Shader::link(GLuint vertex_shader, GLuint fragment_shader) {
    glAttachShader(id, vertex_shader);
    glAttachShader(id, fragment_shader);
    glLinkProgram(id);

    int success{};
    char log[512];
    glGetProgramiv(id, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(id, 512, NULL, log);
        LOG_ERROR("Error linking shader:\n{}", log);
        return false;
    }

    return true;
}

GLint Shader::uniform_location(const std::string& name) const {
    const auto [entry, inserted] = uniform_locations.try_emplace(name, -1);
    if (inserted) {
        entry->second = glGetUniformLocation(id, name.c_str());
    }
    return entry->second;
}

void Shader::set_uniform(const std::string& name, bool value) const {
    glUniform1i(uniform_location(name), (int)value);
};

void Shader::set_uniform(const std::string& name, int value) const {
    glUniform1i(uniform_location(name), value);
};

void Shader::set_uniform(const std::string& name, float value) const {
    glUniform1f(uniform_location(name), value);
};

void Shader::set_uniform(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(uniform_location(name), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(uniform_location(name), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(uniform_location(name), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat2& value) const {
    glUniformMatrix2fv(uniform_location(name), 1, GL_FALSE, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat3& value) const {
    glUniformMatrix3fv(uniform_location(name), 1, GL_FALSE, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(uniform_location(name), 1, GL_FALSE, glm::value_ptr(value));
};

