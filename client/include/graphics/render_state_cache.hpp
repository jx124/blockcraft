#pragma once

#include "graphics/material.hpp"

#include <optional>

class RenderStateCache {
public:
    void invalidate();
    void bind_program(GLuint program);
    void bind_vertex_array(GLuint vertex_array);
    void bind_material_texture(GLuint texture);
    void set_depth_write(bool enabled);
    void apply_pipeline(const PipelineState& pipeline);

private:
    static void set_capability(GLenum capability, bool enabled, std::optional<bool>& cached);

    std::optional<GLuint> program;
    std::optional<GLuint> vertex_array;
    std::optional<GLuint> material_texture;
    std::optional<bool> depth_test;
    std::optional<bool> depth_write;
    std::optional<bool> blending;
    std::optional<bool> face_culling;
    bool blend_configured = false;
};
