#pragma once

#include <array>
#include <cassert>
#include <cstdint>
#include <cstddef>
#include <functional>

#include <glm/ext/vector_int3.hpp>

constexpr int CHUNK_SIZE = 32;
constexpr int CHUNK_VOLUME = CHUNK_SIZE * CHUNK_SIZE * CHUNK_SIZE;
constexpr int WORLD_MIN_Y = -64;
constexpr int WORLD_HEIGHT = 384;
constexpr int WORLD_MIN_CHUNK_Y = WORLD_MIN_Y / CHUNK_SIZE;
constexpr int WORLD_MAX_CHUNK_Y = (WORLD_MIN_Y + WORLD_HEIGHT) / CHUNK_SIZE - 1;
static_assert(WORLD_MIN_Y % CHUNK_SIZE == 0 && WORLD_HEIGHT % CHUNK_SIZE == 0);

constexpr bool valid_chunk_height(int y) {
    return y >= WORLD_MIN_CHUNK_Y && y <= WORLD_MAX_CHUNK_Y;
}

struct ChunkPositionHash {
    std::size_t operator()(glm::ivec3 position) const noexcept {
        std::size_t hash = 0;
        for (int axis = 0; axis < 3; ++axis) {
            hash ^= std::hash<int>{}(position[axis]) + 0x9e3779b9u + (hash << 6) + (hash >> 2);
        }
        return hash;
    }
};

enum class BlockID : uint8_t {
    Air = 0,
    Grass,
    Dirt,
    Stone,
    Water,
    Glass
};

class ChunkData {
public:
    using Blocks = std::array<BlockID, CHUNK_VOLUME>;

    BlockID get(int x, int y, int z) const noexcept {
        assert(in_bounds(x, y, z));
        return blocks[index(x, y, z)];
    }

    void set(int x, int y, int z, BlockID block) noexcept {
        assert(in_bounds(x, y, z));
        blocks[index(x, y, z)] = block;
    }

    const Blocks& get_blocks() const noexcept {
        return blocks;
    }

    Blocks& get_blocks() noexcept {
        return blocks;
    }

    static constexpr bool in_bounds(int x, int y, int z) noexcept {
        return x >= 0 && x < CHUNK_SIZE
            && y >= 0 && y < CHUNK_SIZE
            && z >= 0 && z < CHUNK_SIZE;
    }

private:
    static constexpr size_t index(int x, int y, int z) noexcept {
        return x
             + y * CHUNK_SIZE
             + z * CHUNK_SIZE * CHUNK_SIZE;
    }

    Blocks blocks{};
};

constexpr int floor_div(int x, int divisor) noexcept {
    const int q = x / divisor;
    const int r = x % divisor;

    return q - (r < 0);
}

constexpr int floor_mod(int x, int divisor) noexcept {
    const int r = x % divisor;

    return r < 0 ? r + divisor : r;
}

inline glm::ivec3 world_to_chunk(glm::ivec3 pos) {
    return {
        floor_div(pos.x, CHUNK_SIZE),
        floor_div(pos.y, CHUNK_SIZE),
        floor_div(pos.z, CHUNK_SIZE)
    };
}

inline glm::ivec3 world_to_local(glm::ivec3 pos) {
    return {
        floor_mod(pos.x, CHUNK_SIZE),
        floor_mod(pos.y, CHUNK_SIZE),
        floor_mod(pos.z, CHUNK_SIZE)
    };
}

