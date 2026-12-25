#include "world/terrain_generator.hpp"
#include "settings.hpp"

#include <glm/gtc/noise.hpp>

#include <cmath>
#include <stdexcept>

ServerChunk generate_terrain(glm::ivec3 chunk_position) {
    if (!valid_chunk_height(chunk_position.y)) {
        throw std::out_of_range("Chunk outside world height");
    }
    const Settings& config = settings();
    const glm::dvec3 origin = glm::dvec3(chunk_position) * double(CHUNK_SIZE);
    ServerChunk chunk{};
    // Skip layers outside the possible range of the height field.
    if (origin.y > config.terrain_base_height + config.terrain_amplitude) {
        return chunk;
    }
    if (origin.y + CHUNK_SIZE + config.dirt_depth <= config.terrain_base_height - config.terrain_amplitude) {
        chunk.data.get_blocks().fill(BlockID::Stone);
        return chunk;
    }

    for (int z = 0; z < CHUNK_SIZE; ++z) {
        for (int x = 0; x < CHUNK_SIZE; ++x) {
            // Sample once per world column so neighboring chunks share the same terrain.
            const glm::dvec2 column(origin.x + x, origin.z + z);
            const double noise = glm::simplex(column / config.terrain_wavelength);
            const double height = std::floor(config.terrain_base_height + config.terrain_amplitude * noise);
            for (int y = 0; y < CHUNK_SIZE; ++y) {
                const double depth = height - (origin.y + y);
                if (depth < 0) {
                    break;
                }
                BlockID block = BlockID::Stone;
                if (depth == 0) {
                    block = BlockID::Grass;
                } else if (depth <= config.dirt_depth) {
                    block = BlockID::Dirt;
                }
                chunk.data.set(x, y, z, block);
            }
        }
    }
    return chunk;
}
