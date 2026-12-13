#pragma once

#include "glad/gl.h"

#include <cstdint>
#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float2.hpp>
#include <vector>

struct Vertex {
    glm::vec3 position{};
    glm::vec3 normal{};
    glm::vec2 tex_coord{};
};

struct MeshData {
    std::vector<Vertex> vertices{};
    std::vector<GLuint> indices{};
};

class Mesh {
public:
    Mesh(const MeshData& data);
    ~Mesh();

    Mesh(const Mesh& other) = delete;            // copy constructor
    Mesh(Mesh&& other) noexcept;                 // move constructor
    Mesh& operator=(const Mesh& other) = delete; // copy assignment
    Mesh& operator=(Mesh&& other) noexcept;      // move assignment

    void bind() const;
    void draw() const;

    bool is_indexed() const;

private:
    GLuint VAO{};
    GLuint VBO{};
    GLuint EBO{};

    uint32_t vertex_count{};
    uint32_t index_count{};
};
