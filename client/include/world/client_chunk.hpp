#pragma once

#include "graphics/handle.hpp"
#include "graphics/mesh.hpp"
#include "world/chunk_data.hpp"

#include <cstdint>

struct ClientChunk {
    ChunkData data{};

    Handle<Mesh> opaque_mesh{};
    Handle<Mesh> transparent_mesh{};

    uint64_t server_revision{};
    uint64_t mesh_revision{};

    bool mesh_dirty = true;
    bool empty = true;
    bool fully_opaque = false;
};
