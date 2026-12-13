#pragma once

#include "graphics/handle.hpp"
#include "graphics/shader.hpp"
#include "graphics/texture.hpp"

#include <cstdint>

struct PipelineState {
    bool depth_test = true;
    bool depth_write = true;
    bool blending = false;
    bool face_culling = true;
};

enum class RenderPass : uint8_t {
    Opaque,
    Cutout,
    Transparent,
};

struct Material {
    Handle<Shader> shader{};
    Handle<Texture> texture{};
    PipelineState pipeline{};
    RenderPass pass = RenderPass::Opaque;
};
