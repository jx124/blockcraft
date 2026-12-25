#pragma once

#include "graphics/handle.hpp"
#include "graphics/material.hpp"
#include "graphics/mesh.hpp"
#include "graphics/render_queue.hpp"
#include "graphics/render_state_cache.hpp"
#include "graphics/shader.hpp"
#include "graphics/texture.hpp"
#include "managers/resource_manager.hpp"
#include <glm/ext/matrix_float4x4.hpp>
#include <glm/ext/vector_float3.hpp>

struct Camera {
    glm::mat4 view_projection{1.0f};
    glm::vec3 position{};
};

class Renderer {
public:
    // resource operations, persists over frames. simple forwarding functions for now
    Handle<Mesh> create_mesh(const MeshData& data);
    bool update_mesh(Handle<Mesh> handle, const MeshData& data);
    bool destroy_mesh(Handle<Mesh> handle);

    Handle<Shader> create_shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path);
    Handle<Texture> create_texture(const ImageData& image);
    Handle<Texture> create_texture(std::span<const ImageData> images);
    Handle<Material> create_material(const Material& material);

    // frame operations
    void begin_frame(const Camera& camera);
    void submit(RenderCommand command);
    void end_frame();

private:
    void draw(const RenderCommand& command);

    ResourceManager resources{};
    RenderStateCache state_cache{};
    std::vector<RenderCommand> commands{};
    glm::mat4 view_projection{};
    glm::vec3 camera_position{};
};
