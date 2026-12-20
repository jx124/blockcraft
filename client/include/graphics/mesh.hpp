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
    explicit Mesh(const MeshData& data);
    ~Mesh();

    Mesh(const Mesh& other) = delete;
    Mesh(Mesh&& other) noexcept;
    Mesh& operator=(const Mesh& other) = delete;
    Mesh& operator=(Mesh&& other) noexcept;

    GLuint vertex_array_id() const { return VAO; }
    void draw() const;

    bool is_indexed() const;

private:
    GLuint VAO{};
    GLuint VBO{};
    GLuint EBO{};

    uint32_t vertex_count{};
    uint32_t index_count{};
};
