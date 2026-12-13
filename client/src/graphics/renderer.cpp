#include "graphics/renderer.hpp"

Handle<Mesh> Renderer::create_mesh(const MeshData& data){
    return resources.create_mesh(data);
}

bool Renderer::update_mesh(Handle<Mesh> handle, const MeshData& data){
    return resources.update_mesh(handle, data);
}

bool Renderer::destroy_mesh(Handle<Mesh> handle){
    return resources.destroy_mesh(handle);
}

Handle<Shader> Renderer::create_shader(const std::filesystem::path& vertex_path, const std::filesystem::path& fragment_path){
    return resources.create_shader(vertex_path, fragment_path);
}

Handle<Texture> Renderer::create_texture(const ImageData& image) {
    return resources.create_texture(image);
}

Handle<Texture> Renderer::create_texture(std::span<const ImageData> images) {
    return resources.create_texture(images);
}

Handle<Material> Renderer::create_material(const Material& material){
    return resources.create_material(material);
}

void Renderer::begin_frame(const Camera& /*camera*/){
    // TODO: set view projection matrix and camera position

    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Renderer::submit(RenderCommand command){
    commands.push_back(std::move(command));
}

void Renderer::end_frame(){
    for (const auto& command : commands) {
        draw(command);
    }

    commands.clear();
}

void Renderer::draw(const RenderCommand& command){
    const Mesh* mesh = resources.get(command.mesh);
    const Material* material = resources.get(command.material);

    if (!mesh || !material) {
        return;
    }

    const Shader* shader = resources.get(material->shader);
    const Texture* texture = resources.get(material->texture);

    if (!shader) {
        return;
    }

    // TODO: cache GL state
    shader->bind();
    mesh->bind();
    // TODO: apply pipeline settings

    if (texture) {
        texture->bind(0);
    }

    shader->set_uniform("view_projection", view_projection);
    shader->set_uniform("camera_position", camera_position);
    mesh->draw();
}

