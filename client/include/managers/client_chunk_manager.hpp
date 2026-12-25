#pragma once

#include "graphics/frustum.hpp"
#include "graphics/renderer.hpp"
#include "world/chunk_data.hpp"
#include "world/client_chunk.hpp"

#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_int3.hpp>

#include <cstddef>
#include <cstdint>
#include <optional>
#include <unordered_map>
#include <chrono>
#include <deque>
#include <vector>

class ClientNetworkManager;

class ClientChunkManager {
public:
    // The renderer and materials must outlive the chunk manager.
    ClientChunkManager(Renderer& renderer, Handle<Material> opaque_material,
                       Handle<Material> transparent_material);
    ~ClientChunkManager();

    ClientChunkManager(const ClientChunkManager&) = delete;
    ClientChunkManager& operator=(const ClientChunkManager&) = delete;

    void update(glm::vec3 player_position);
    void stream(glm::vec3 player_position, ClientNetworkManager& network);
    void receive_snapshot(glm::ivec3 position, ChunkData data, uint64_t revision);
    std::size_t loaded_count() const { return chunks.size(); }
    void receive_chunk(glm::ivec3 position, ChunkData data, uint64_t revision);
    void unload_chunk(glm::ivec3 position);
    ClientChunk* find_chunk(glm::ivec3 position);
    std::optional<BlockID> get_block(glm::ivec3 world_position);
    std::size_t submit_render_commands(const Frustum& frustum) const;

private:
    using Clock = std::chrono::steady_clock;
    std::optional<glm::ivec3> center;
    int cached_request_radius = -1;
    int cached_unload_radius = -1;
    std::vector<glm::ivec3> offsets;
    std::deque<glm::ivec3> requests;
    std::unordered_map<glm::ivec3, Clock::time_point, ChunkPositionHash> pending;
    void mark_neighbors_dirty(glm::ivec3 position);
    bool rebuild_nearest(glm::vec3 player_position);
    void rebuild_mesh(glm::ivec3 position, ClientChunk& chunk);
    void replace_mesh(Handle<Mesh>& handle, const MeshData& data);
    void release_meshes(const ClientChunk& chunk);

    Renderer& renderer;
    Handle<Material> opaque_material;
    Handle<Material> transparent_material;
    std::unordered_map<glm::ivec3, ClientChunk, ChunkPositionHash> chunks;
};
