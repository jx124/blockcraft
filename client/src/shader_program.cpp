#include "shader_program.hpp"

#include "glm/ext.hpp"

#include <fstream>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <utility>

ShaderProgram::ShaderProgram(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path) 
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

ShaderProgram::~ShaderProgram() {
    if (program_id != 0) {
        std::cout << "Destroying ShaderProgram" << std::endl;
        glDeleteProgram(program_id);
    }
}

ShaderProgram::ShaderProgram(ShaderProgram&& other) noexcept {
    *this = std::move(other);
}

ShaderProgram& ShaderProgram::operator=(ShaderProgram&& other) noexcept {
    if (this != &other) {
        program_id = std::exchange(other.program_id, 0);
    }
    return *this;
}

GLuint ShaderProgram::id() {
    return program_id;
}

std::optional<std::string> ShaderProgram::parse_file(const std::filesystem::path& file_path) {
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

std::optional<GLuint> ShaderProgram::compile(const std::string& source, ShaderProgram::Type type) {
    GLuint shader = glCreateShader(type);
    const char* source_c_str = source.c_str();
    glShaderSource(shader, 1, &source_c_str, nullptr);
    glCompileShader(shader);

    int success{};
    char log[512];
    glGetShaderiv(shader, GL_COMPILE_STATUS, &success);

    const char* shader_type_name{};
    switch (type) {
        case ShaderProgram::Type::Vertex:
            shader_type_name = "vertex";
            break;
        case ShaderProgram::Type::Fragment:
            shader_type_name = "fragment";
            break;
        case ShaderProgram::Type::Geometry:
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

bool ShaderProgram::link(GLuint vertex_shader, GLuint fragment_shader) {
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

void ShaderProgram::set_uniform(const std::string& name, bool value) {
    glUniform1i(glGetUniformLocation(program_id, name.c_str()), (int)value);
};

void ShaderProgram::set_uniform(const std::string& name, int value) {
    glUniform1i(glGetUniformLocation(program_id, name.c_str()), value);
};

void ShaderProgram::set_uniform(const std::string& name, float value) {
    glUniform1f(glGetUniformLocation(program_id, name.c_str()), value);
};

void ShaderProgram::set_uniform(const std::string& name, const glm::vec2& value) {
    glUniform2fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void ShaderProgram::set_uniform(const std::string& name, const glm::vec3& value) {
    glUniform3fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void ShaderProgram::set_uniform(const std::string& name, const glm::vec4& value) {
    glUniform4fv(glGetUniformLocation(program_id, name.c_str()), 1, glm::value_ptr(value));
};

void ShaderProgram::set_uniform(const std::string& name, const glm::mat2& value) {
    glUniformMatrix2fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

void ShaderProgram::set_uniform(const std::string& name, const glm::mat3& value) {
    glUniformMatrix3fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

void ShaderProgram::set_uniform(const std::string& name, const glm::mat4& value) {
    glUniformMatrix4fv(glGetUniformLocation(program_id, name.c_str()), 1, GL_FALSE, glm::value_ptr(value));
};

