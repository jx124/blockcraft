#include "graphics/mesh.hpp"

#include <iostream>
#include <utility>

Mesh::Mesh(const MeshData& data)
    : vertex_count(static_cast<uint32_t>(data.vertices.size())),
        index_count(static_cast<uint32_t>(data.indices.size()))
{
    // create GPU objects
    glCreateVertexArrays(1, &VAO);
    glCreateBuffers(1, &VBO);

    // upload vertex data
    glNamedBufferData(
        VBO,
        data.vertices.size() * sizeof(Vertex),
        data.vertices.data(),
        GL_STATIC_DRAW
    );

    // associate the VBO with binding point 0 of the VAO
    glVertexArrayVertexBuffer(VAO, 0, VBO, 0, sizeof(Vertex));

    // position attribute
    glEnableVertexArrayAttrib(VAO, 0);
    glVertexArrayAttribFormat(VAO, 0, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, position));
    glVertexArrayAttribBinding(VAO, 0, 0);

    // normal attribute
    glEnableVertexArrayAttrib(VAO, 1);
    glVertexArrayAttribFormat(VAO, 1, 3, GL_FLOAT, GL_FALSE, offsetof(Vertex, normal));
    glVertexArrayAttribBinding(VAO, 1, 0);

    // texture coordinate attribute
    glEnableVertexArrayAttrib(VAO, 2);
    glVertexArrayAttribFormat(VAO, 2, 2, GL_FLOAT, GL_FALSE, offsetof(Vertex, tex_coord));
    glVertexArrayAttribBinding(VAO, 2, 0);

    // optionally create an index buffer
    if (!data.indices.empty()) {
        glCreateBuffers(1, &EBO);

        glNamedBufferData(
            EBO,
            data.indices.size() * sizeof(uint32_t),
            data.indices.data(),
            GL_STATIC_DRAW
        );

        glVertexArrayElementBuffer(VAO, EBO);
    }
}

Mesh::~Mesh() {
    std::cout << "Destroying Mesh VAO: " << VAO << ", VBO: " << VBO << ", EBO: " << EBO << std::endl;
    glDeleteVertexArrays(1, &VAO);
    glDeleteBuffers(1, &VBO);
    glDeleteBuffers(1, &EBO);
}

Mesh::Mesh(Mesh&& other) noexcept
    : VAO(std::exchange(other.VAO, 0)),
      VBO(std::exchange(other.VBO, 0)),
      EBO(std::exchange(other.EBO, 0)),
      vertex_count(std::exchange(other.vertex_count, 0)),
      index_count(std::exchange(other.index_count, 0)) {}

Mesh& Mesh::operator=(Mesh&& other) noexcept {
    if (this != &other) {
        glDeleteVertexArrays(1, &VAO);
        glDeleteBuffers(1, &VBO);
        glDeleteBuffers(1, &EBO);

        VAO = std::exchange(other.VAO, 0);
        VBO = std::exchange(other.VBO, 0);
        EBO = std::exchange(other.EBO, 0);

        vertex_count = std::exchange(other.vertex_count, 0);
        index_count = std::exchange(other.index_count, 0);
    }

    return *this;
}

bool Mesh::is_indexed() const {
    return EBO != 0;
}

void Mesh::bind() const {
    glBindVertexArray(VAO);
}

void Mesh::draw() const {
    if (is_indexed()) {
        glDrawElements(GL_TRIANGLES, index_count, GL_UNSIGNED_INT, nullptr);
    } else {
        glDrawArrays(GL_TRIANGLES, 0, vertex_count);
    }
}
