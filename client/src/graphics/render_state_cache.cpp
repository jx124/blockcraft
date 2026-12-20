#include "graphics/render_state_cache.hpp"

void RenderStateCache::invalidate() {
    *this = {};
}

void RenderStateCache::bind_program(GLuint id) {
    if (program != id) {
        glUseProgram(id);
        program = id;
    }
}

void RenderStateCache::bind_vertex_array(GLuint id) {
    if (vertex_array != id) {
        glBindVertexArray(id);
        vertex_array = id;
    }
}

void RenderStateCache::bind_material_texture(GLuint id) {
    if (material_texture != id) {
        glBindTextureUnit(0, id);
        material_texture = id;
    }
}

void RenderStateCache::set_depth_write(bool enabled) {
    if (depth_write != enabled) {
        glDepthMask(enabled ? GL_TRUE : GL_FALSE);
        depth_write = enabled;
    }
}

void RenderStateCache::apply_pipeline(const PipelineState& pipeline) {
    set_capability(GL_DEPTH_TEST, pipeline.depth_test, depth_test);
    set_depth_write(pipeline.depth_write);
    set_capability(GL_BLEND, pipeline.blending, blending);
    if (pipeline.blending && !blend_configured) {
        glBlendEquation(GL_FUNC_ADD);
        glBlendFuncSeparate(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA, GL_ONE, GL_ONE_MINUS_SRC_ALPHA);
        blend_configured = true;
    }
    set_capability(GL_CULL_FACE, pipeline.face_culling, face_culling);
}

void RenderStateCache::set_capability(GLenum capability, bool enabled, std::optional<bool>& cached) {
    if (cached == enabled) {
        return;
    }
    if (enabled) {
        glEnable(capability);
    } else {
        glDisable(capability);
    }
    cached = enabled;
}
