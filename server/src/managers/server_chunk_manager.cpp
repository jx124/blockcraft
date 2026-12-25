#include "managers/server_chunk_manager.hpp"
#include "settings.hpp"
#include "world/terrain_generator.hpp"

#include <chrono>
#include <stdexcept>
#include <utility>

ServerChunkManager::ServerChunkManager(std::size_t worker_count) {
    if (worker_count == 0) {
        throw std::invalid_argument("Chunk generation requires at least one worker");
    }
    workers.reserve(worker_count);
    for (std::size_t i = 0; i < worker_count; ++i) {
        workers.emplace_back([this](std::stop_token stop) { run_worker(stop); });
    }
}

ServerChunkManager::~ServerChunkManager() {
    for (auto& worker : workers) {
        worker.request_stop();
    }
}

bool ServerChunkManager::request_chunk(glm::ivec3 position) {
    if (!valid_chunk_height(position.y)) {
        return false;
    }
    if (chunks.contains(position) || pending.contains(position)) {
        return true;
    }
    if (pending.size() >= settings().max_pending_chunks) {
        return false;
    }

    std::packaged_task<ServerChunk()> job([position] { return generate_terrain(position); });
    pending.emplace(position, job.get_future());
    try {
        std::lock_guard lock(mutex);
        jobs.push(std::move(job));
    } catch (...) {
        pending.erase(position);
        throw;
    }
    work_available.notify_one();
    return true;
}

void ServerChunkManager::run_worker(std::stop_token stop) {
    while (!stop.stop_requested()) {
        std::unique_lock lock(mutex);
        work_available.wait(lock, stop, [this] { return !jobs.empty(); });
        if (stop.stop_requested()) {
            return;
        }
        std::packaged_task<ServerChunk()> job = std::move(jobs.front());
        jobs.pop();
        lock.unlock();
        job();
    }
}

void ServerChunkManager::update() {
    using namespace std::chrono_literals;
    for (auto it = pending.begin(); it != pending.end();) {
        if (it->second.wait_for(0s) != std::future_status::ready) {
            ++it;
            continue;
        }
        PendingChunks::node_type result = pending.extract(it++);
        chunks.emplace(result.key(), result.mapped().get());
    }
}

ServerChunk* ServerChunkManager::find_chunk(glm::ivec3 position) {
    const auto it = chunks.find(position);
    return it == chunks.end() ? nullptr : &it->second;
}

bool ServerChunkManager::unload_chunk(glm::ivec3 position) {
    const auto it = chunks.find(position);
    if (it == chunks.end() || it->second.subscribers || it->second.dirty) {
        return false;
    }
    chunks.erase(it);
    return true;
}
