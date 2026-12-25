#include "managers/client_chunk_manager.hpp"
#include "settings.hpp"
#include "managers/client_network_manager.hpp"

#include <glm/ext/matrix_transform.hpp>
#include <glm/geometric.hpp>

#include <array>
#include <algorithm>
#include <glm/common.hpp>
#include <limits>
#include <utility>

namespace {

int distance_squared(glm::ivec3 delta) {
    return delta.x * delta.x + delta.y * delta.y + delta.z * delta.z;
}

std::vector<glm::ivec3> request_offsets(int request_radius) {
    std::vector<glm::ivec3> offsets;
    for (int z = -request_radius; z <= request_radius; ++z) {
        for (int y = -request_radius; y <= request_radius; ++y) {
            for (int x = -request_radius; x <= request_radius; ++x) {
                const glm::ivec3 offset(x, y, z);
                if (distance_squared(offset) <= request_radius * request_radius) {
                    offsets.push_back(offset);
                }
            }
        }
    }
    std::sort(offsets.begin(), offsets.end(), [](auto a, auto b) {
        return distance_squared(a) < distance_squared(b);
    });
    return offsets;
}

constexpr std::array<glm::ivec3, 6> neighbors{{
    {1, 0, 0}, {-1, 0, 0}, {0, 1, 0}, {0, -1, 0}, {0, 0, 1}, {0, 0, -1}
}};

bool is_transparent(BlockID block) {
    return block == BlockID::Water || block == BlockID::Glass;
}

void append_face(MeshData& mesh, glm::ivec3 block, glm::ivec3 normal, int axis) {
    glm::vec3 corner(block);
    corner[axis] += normal[axis] > 0 ? 1.0f : 0.0f;
    glm::vec3 u(0.0f);
    glm::vec3 v(0.0f);
    u[(axis + 1) % 3] = 1.0f;
    v[(axis + 2) % 3] = 1.0f;

    const GLuint first = static_cast<GLuint>(mesh.vertices.size());
    const glm::vec3 face_normal(normal);
    mesh.vertices.push_back({corner, face_normal, {0.0f, 0.0f}});
    mesh.vertices.push_back({corner + u, face_normal, {1.0f, 0.0f}});
    mesh.vertices.push_back({corner + u + v, face_normal, {1.0f, 1.0f}});
    mesh.vertices.push_back({corner + v, face_normal, {0.0f, 1.0f}});
    if (normal[axis] > 0) {
        mesh.indices.insert(mesh.indices.end(), {first, first + 1, first + 2, first, first + 2, first + 3});
    } else {
        mesh.indices.insert(mesh.indices.end(), {first, first + 2, first + 1, first, first + 3, first + 2});
    }
}

} // namespace

ClientChunkManager::ClientChunkManager(Renderer& renderer, Handle<Material> opaque_material,
                                       Handle<Material> transparent_material)
    : renderer(renderer), opaque_material(opaque_material), transparent_material(transparent_material) {}

ClientChunkManager::~ClientChunkManager() {
    for (const auto& entry : chunks) {
        release_meshes(entry.second);
    }
}

void ClientChunkManager::stream(glm::vec3 player_position, ClientNetworkManager& network) {
    const glm::ivec3 current(glm::floor(player_position / float(CHUNK_SIZE)));
    const RuntimeSettings& runtime = runtime_settings();
    const int request_radius = runtime.request_radius;
    const int unload_radius = runtime.unload_radius;
    if (center != current || request_radius != cached_request_radius || unload_radius != cached_unload_radius) {
        if (request_radius != cached_request_radius) {
            offsets = request_offsets(request_radius);
            cached_request_radius = request_radius;
        }
        cached_unload_radius = unload_radius;
        center = current;
        for (auto it = chunks.begin(); it != chunks.end();) {
            const glm::ivec3 position = (it++)->first;
            if (distance_squared(position - current) > unload_radius * unload_radius) {
                unload_chunk(position);
            }
        }
        std::erase_if(pending, [current, request_radius](const auto& entry) {
            return distance_squared(entry.first - current) > request_radius * request_radius;
        });
        requests.clear();
        for (const auto offset : offsets) {
            const glm::ivec3 position = current + offset;
            if (valid_chunk_height(position.y) && !chunks.contains(position) && !pending.contains(position)) {
                requests.push_back(position);
            }
        }
    }

    const Clock::time_point now = Clock::now();
    for (auto it = pending.begin(); it != pending.end();) {
        if (now - it->second >= std::chrono::seconds(runtime.retry_seconds)) {
            requests.push_front(it->first);
            it = pending.erase(it);
        } else {
            ++it;
        }
    }
    while (!requests.empty() && pending.size() < runtime.in_flight_requests) {
        if (!network.request_chunk(requests.front())) {
            break;
        }
        pending.emplace(requests.front(), now);
        requests.pop_front();
    }
}

void ClientChunkManager::receive_snapshot(glm::ivec3 position, ChunkData data, uint64_t revision) {
    if (pending.erase(position)) {
        receive_chunk(position, std::move(data), revision);
    }
}

void ClientChunkManager::receive_chunk(glm::ivec3 position, ChunkData data, uint64_t revision) {
    if (!valid_chunk_height(position.y)) {
        return;
    }
    const auto [entry, inserted] = chunks.try_emplace(position);
    ClientChunk& chunk = entry->second;
    if (!inserted && revision <= chunk.server_revision) {
        return;
    }

    chunk.data = std::move(data);
    chunk.server_revision = revision;
    const ChunkData::Blocks& blocks = chunk.data.get_blocks();
    chunk.empty = std::all_of(blocks.begin(), blocks.end(), [](BlockID id) {
        return id == BlockID::Air;
    });
    chunk.fully_opaque = std::all_of(blocks.begin(), blocks.end(), [](BlockID id) {
        return id != BlockID::Air && !is_transparent(id);
    });
    chunk.mesh_dirty = !chunk.empty;
    if (chunk.empty) {
        replace_mesh(chunk.opaque_mesh, {});
        replace_mesh(chunk.transparent_mesh, {});
        chunk.mesh_revision = revision;
    }
    mark_neighbors_dirty(position);
}

void ClientChunkManager::unload_chunk(glm::ivec3 position) {
    const auto entry = chunks.find(position);
    if (entry == chunks.end()) {
        return;
    }
    release_meshes(entry->second);
    chunks.erase(entry);
    mark_neighbors_dirty(position);
}

ClientChunk* ClientChunkManager::find_chunk(glm::ivec3 position) {
    const auto entry = chunks.find(position);
    return entry == chunks.end() ? nullptr : &entry->second;
}

std::optional<BlockID> ClientChunkManager::get_block(glm::ivec3 world_position) {
    const ClientChunk* chunk = find_chunk(world_to_chunk(world_position));
    if (!chunk) {
        return std::nullopt;
    }
    const glm::ivec3 local = world_to_local(world_position);
    return chunk->data.get(local.x, local.y, local.z);
}

void ClientChunkManager::mark_neighbors_dirty(glm::ivec3 position) {
    for (const auto& offset : neighbors) {
        if (ClientChunk* neighbor = find_chunk(position + offset)) {
            neighbor->mesh_dirty = !neighbor->empty;
        }
    }
}

void ClientChunkManager::update(glm::vec3 player_position) {
    for (int i = 0; i < runtime_settings().meshes_per_frame; ++i) {
        if (!rebuild_nearest(player_position)) {
            break;
        }
    }
}

bool ClientChunkManager::rebuild_nearest(glm::vec3 player_position) {
    const int render_radius = runtime_settings().render_radius;
    auto nearest = chunks.end();
    float best_distance = std::numeric_limits<float>::infinity();
    for (auto entry = chunks.begin(); entry != chunks.end(); ++entry) {
        if (!entry->second.mesh_dirty ||
            (center && distance_squared(entry->first - *center) > render_radius * render_radius)) {
            continue;
        }
        ClientChunk& chunk = entry->second;
        if (chunk.fully_opaque && std::all_of(neighbors.begin(), neighbors.end(), [&](auto offset) {
            const ClientChunk* neighbor = find_chunk(entry->first + offset);
            return neighbor && neighbor->fully_opaque;
        })) {
            replace_mesh(chunk.opaque_mesh, {});
            replace_mesh(chunk.transparent_mesh, {});
            chunk.mesh_revision = chunk.server_revision;
            chunk.mesh_dirty = false;
            continue;
        }
        const glm::vec3 center = glm::vec3(entry->first) * float(CHUNK_SIZE) + glm::vec3(CHUNK_SIZE * 0.5f);
        const glm::vec3 offset = center - player_position;
        const float distance = glm::dot(offset, offset);
        if (nearest == chunks.end() || distance < best_distance) {
            nearest = entry;
            best_distance = distance;
        }
    }
    if (nearest == chunks.end()) {
        return false;
    }
    rebuild_mesh(nearest->first, nearest->second);
    return true;
}

void ClientChunkManager::rebuild_mesh(glm::ivec3 position, ClientChunk& chunk) {
    MeshData opaque;
    MeshData transparent;
    std::array<const ClientChunk*, neighbors.size()> adjacent{};
    for (std::size_t face = 0; face < neighbors.size(); ++face) {
        adjacent[face] = find_chunk(position + neighbors[face]);
    }

    for (int z = 0; z < CHUNK_SIZE; ++z) {
        for (int y = 0; y < CHUNK_SIZE; ++y) {
            for (int x = 0; x < CHUNK_SIZE; ++x) {
                const BlockID block = chunk.data.get(x, y, z);
                if (block == BlockID::Air) {
                    continue;
                }
                const glm::ivec3 local(x, y, z);
                const bool translucent = is_transparent(block);
                for (std::size_t face = 0; face < neighbors.size(); ++face) {
                    const glm::ivec3 next = local + neighbors[face];
                    BlockID neighbor = BlockID::Air;
                    if (ChunkData::in_bounds(next.x, next.y, next.z)) {
                        neighbor = chunk.data.get(next.x, next.y, next.z);
                    } else if (adjacent[face]) {
                        const glm::ivec3 wrapped = world_to_local(next);
                        neighbor = adjacent[face]->data.get(wrapped.x, wrapped.y, wrapped.z);
                    }

                    if (neighbor == BlockID::Air || (is_transparent(neighbor) && neighbor != block)) {
                        append_face(translucent ? transparent : opaque,
                                    local,
                                    neighbors[face],
                                    static_cast<int>(face / 2));
                    }
                }
            }
        }
    }

    replace_mesh(chunk.opaque_mesh, opaque);
    replace_mesh(chunk.transparent_mesh, transparent);
    chunk.mesh_revision = chunk.server_revision;
    chunk.mesh_dirty = false;
}

void ClientChunkManager::replace_mesh(Handle<Mesh>& handle, const MeshData& data) {
    const Handle<Mesh> replacement = data.indices.empty() ? Handle<Mesh>{} : renderer.create_mesh(data);
    if (handle != Handle<Mesh>{}) {
        renderer.destroy_mesh(handle);
    }
    handle = replacement;
}

void ClientChunkManager::release_meshes(const ClientChunk& chunk) {
    if (chunk.opaque_mesh != Handle<Mesh>{}) {
        renderer.destroy_mesh(chunk.opaque_mesh);
    }
    if (chunk.transparent_mesh != Handle<Mesh>{}) {
        renderer.destroy_mesh(chunk.transparent_mesh);
    }
}

std::size_t ClientChunkManager::submit_render_commands(const Frustum& frustum) const {
    const int render_radius = runtime_settings().render_radius;
    std::size_t visible = 0;
    for (const bool transparent : {false, true}) {
        const Handle<Material> material = transparent ? transparent_material : opaque_material;
        for (const auto& [position, chunk] : chunks) {
            const Handle<Mesh> mesh = transparent ? chunk.transparent_mesh : chunk.opaque_mesh;
            if (mesh == Handle<Mesh>{} ||
                (center && distance_squared(position - *center) > render_radius * render_radius)) {
                continue;
            }
            const glm::vec3 origin = glm::vec3(position) * float(CHUNK_SIZE);
            if (frustum.intersects(origin, origin + glm::vec3(CHUNK_SIZE))) {
                renderer.submit({mesh, material, glm::translate(glm::mat4(1.0f), origin)});
                if (!transparent || chunk.opaque_mesh == Handle<Mesh>{}) {
                    ++visible;
                }
            }
        }
    }
    return visible;
}
