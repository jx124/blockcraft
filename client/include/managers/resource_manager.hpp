#pragma once

#include "graphics/material.hpp"
#include "graphics/mesh.hpp"
#include "graphics/resource_pool.hpp"
#include "graphics/shader.hpp"
#include "graphics/texture.hpp"

class ResourceManager {
public:
    Handle<Mesh> create_mesh(const MeshData& data);
    bool update_mesh(Handle<Mesh> handle, const MeshData& data);
    bool destroy_mesh(Handle<Mesh> handle);

    Handle<Shader> create_shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path);
    Handle<Texture> create_texture(const ImageData& image);
    Handle<Texture> create_texture(std::span<const ImageData> images);
    Handle<Material> create_material(const Material& material);

    const Mesh* get(Handle<Mesh> handle) const;
    const Texture* get(Handle<Texture> handle) const;
    const Shader* get(Handle<Shader> handle) const;
    const Material* get(Handle<Material> handle) const;

private:
    ResourcePool<Mesh> meshes{};
    ResourcePool<Texture> textures{};
    ResourcePool<Shader> shaders{};
    ResourcePool<Material> materials{};
};
