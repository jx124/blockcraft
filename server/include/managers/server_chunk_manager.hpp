#pragma once

#include "world/server_chunk.hpp"

#include <condition_variable>
#include <cstddef>
#include <future>
#include <mutex>
#include <queue>
#include <thread>
#include <unordered_map>
#include <vector>

// Only the server thread accesses the chunk maps. Workers own their generation jobs.
class ServerChunkManager {
public:
    explicit ServerChunkManager(std::size_t worker_count = 2);
    ~ServerChunkManager();

    // Reject out-of-world positions and retry valid requests later if the queue is full.
    bool request_chunk(glm::ivec3 position);
    void update();
    ServerChunk* find_chunk(glm::ivec3 position);
    bool unload_chunk(glm::ivec3 position);

private:
    void run_worker(std::stop_token stop);

    static constexpr std::size_t max_pending = 128;
    std::unordered_map<glm::ivec3, ServerChunk, ChunkPositionHash> chunks;
    using PendingChunks = std::unordered_map<glm::ivec3, std::future<ServerChunk>, ChunkPositionHash>;
    PendingChunks pending;

    std::mutex mutex;
    std::condition_variable_any work_available;
    std::queue<std::packaged_task<ServerChunk()>> jobs;
    // Destroy and join threads before destroying the queue and synchronization objects.
    std::vector<std::jthread> workers;
};
