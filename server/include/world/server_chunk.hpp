#pragma once

#include "world/chunk_data.hpp"
#include <cstdint>

struct ServerChunk {
    ChunkData data{};
    uint64_t revision{};
    uint32_t subscribers{};
    bool dirty = false;
};
