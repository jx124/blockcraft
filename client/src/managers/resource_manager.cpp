#include "managers/resource_manager.hpp"

Handle<Mesh> ResourceManager::create_mesh(const MeshData& data) {
    return meshes.create(data);
}

bool ResourceManager::update_mesh(Handle<Mesh> /*handle*/, const MeshData& /*data*/) {
    // TODO: implement
    return false;
}

bool ResourceManager::destroy_mesh(Handle<Mesh> handle) {
    return meshes.destroy(handle);
}

Handle<Shader> ResourceManager::create_shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path) {
    return shaders.create(vertex_path, fragment_path);
}

Handle<Texture> ResourceManager::create_texture(const ImageData& image) {
    return textures.create(image);
}

Handle<Texture> ResourceManager::create_texture(std::span<const ImageData> images) {
    return textures.create(images);
}

Handle<Material> ResourceManager::create_material(const Material& material) {
    return materials.create(material);
}

const Mesh* ResourceManager::get(Handle<Mesh> handle) const {
    return meshes.get(handle);
}

const Texture* ResourceManager::get(Handle<Texture> handle) const {
    return textures.get(handle);
}

const Shader* ResourceManager::get(Handle<Shader> handle) const {
    return shaders.get(handle);
}

const Material* ResourceManager::get(Handle<Material> handle) const {
    return materials.get(handle);
}

