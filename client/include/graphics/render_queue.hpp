#pragma once

#include "graphics/handle.hpp"
#include "graphics/material.hpp"
#include "graphics/mesh.hpp"
#include <glm/ext/matrix_float4x4.hpp>

#include <span>
#include <vector>

struct RenderCommand {
    Handle<Mesh> mesh;
    Handle<Material> material;
    glm::mat4 transform;
};

class RenderQueue {
public:
    void submit(const RenderCommand& command);
    void clear();
    std::span<RenderCommand> get_commands();

private:
    std::vector<RenderCommand> commands;
};
