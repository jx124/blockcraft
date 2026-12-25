#include "world/terrain_generator.hpp"

#include <glm/gtc/noise.hpp>

#include <cmath>
#include <stdexcept>

ServerChunk generate_terrain(glm::ivec3 chunk_position) {
    if (!valid_chunk_height(chunk_position.y)) {
        throw std::out_of_range("Chunk outside world height");
    }
    constexpr double wavelength = 96.0;
    constexpr double base_height = 16.0;
    constexpr double amplitude = 12.0;
    const glm::dvec3 origin = glm::dvec3(chunk_position) * double(CHUNK_SIZE);
    ServerChunk chunk{};
    // The placeholder height field lies entirely in the surface layer.
    if (chunk_position.y > 0) {
        return chunk;
    }
    if (chunk_position.y < 0) {
        chunk.data.get_blocks().fill(BlockID::Stone);
        return chunk;
    }

    for (int z = 0; z < CHUNK_SIZE; ++z) {
        for (int x = 0; x < CHUNK_SIZE; ++x) {
            // Sample once per world column so neighboring chunks share the same terrain.
            const glm::dvec2 column(origin.x + x, origin.z + z);
            const double height = std::floor(base_height + amplitude * glm::simplex(column / wavelength));
            for (int y = 0; y < CHUNK_SIZE; ++y) {
                const double depth = height - (origin.y + y);
                if (depth < 0) {
                    break;
                }
                BlockID block = BlockID::Stone;
                if (depth == 0) {
                    block = BlockID::Grass;
                } else if (depth <= 3) {
                    block = BlockID::Dirt;
                }
                chunk.data.set(x, y, z, block);
            }
        }
    }
    return chunk;
}
