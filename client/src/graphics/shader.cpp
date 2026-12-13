#include "graphics/shader.hpp"

#include "glm/ext.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

Shader::Shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path) 
        : program_id(glCreateProgram()) {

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

    GLuint program_id = glCreateProgram();
    bool success = link(vertex_shader.value(), fragment_shader.value());

    if (!success) {
        throw std::runtime_error("Could not link shader files");
    }

    glDetachShader(program_id, vertex_shader.value());
    glDetachShader(program_id, fragment_shader.value());
    glDeleteShader(vertex_shader.value());
    glDeleteShader(fragment_shader.value());
}

Shader::~Shader() {
    if (program_id != 0) {
        std::cout << "Destroying Shader" << std::endl;
        glDeleteProgram(program_id);
    }
}

Shader::Shader(Shader&& other) noexcept {
    *this = std::move(other);
}

Shader& Shader::operator=(Shader&& other) noexcept {
    if (this != &other) {
        program_id = std::exchange(other.program_id, 0);
    }
    return *this;
}

GLuint Shader::id() const {
    return program_id;
}

void Shader::bind() const {
    glUseProgram(program_id);
}

std::optional<std::string> Shader::parse_file(const std::filesystem::path& file_path) {
    std::ifstream file{ file_path };

    if (!file.is_open()) {
        std::cerr << "Error opening shader file '" << file_path << "'" << std::endl;;
        return std::nullopt;
    }

    std::stringstream file_stream{};

    file_stream << file.rdbuf();
    file.close();

    if (file_stream.bad()) {
        std::cerr << "Error reading shader file '" << file_path << "'" << std::endl;;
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
        std::cerr << "Error compiling " << shader_type_name << " shader:\n" << log << std::endl;;
        return std::nullopt;
    }

    return { shader };
}

bool Shader::link(GLuint vertex_shader, GLuint fragment_shader) {
    glAttachShader(program_id, vertex_shader);
    glAttachShader(program_id, fragment_shader);
    glLinkProgram(program_id);

    int success{};
    char log[512];
    glGetProgramiv(program_id, GL_LINK_STATUS, &success);

    if (!success) {
        glGetProgramInfoLog(program_id, 512, NULL, log);
        std::cerr << "Error linking shader:\n" << log << std::endl;
        return false;
    }

    return true;
}

void Shader::set_uniform(const std::string& name, bool value) const {
    glUniform1i(glGetUniformLocation(program_id, name.c_str()), (int)value);
};

void Shader::set_uniform(const std::string& name, int value) const {
    glUniform1i(glGetUniformLocation(program_id, name.c_str()), value);
};

void Shader::set_uniform(const std::string& name, float value) const {
    glUniform1f(glGetUniformLocation(program_id, name.c_str()), value);
};

void Shader::set_uniform(const std::string& name, const glm::vec2& value) const {
    glUniform2fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::vec3& value) const {
    glUniform3fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::vec4& value) const {
    glUniform4fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat2& value) const {
    glUniformMatrix2fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat3& value) const {
    glUniformMatrix3fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

void Shader::set_uniform(const std::string& name, const glm::mat4& value) const {
    glUniformMatrix4fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

