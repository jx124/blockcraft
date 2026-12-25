#pragma once

#include "world/chunk_data.hpp"

#include <algorithm>
#include <bit>
#include <cstring>
#include <string>
#include <string_view>

namespace chunk_protocol {

// Single ZeroMQ frames. Coordinates and revisions are little-endian.
constexpr std::size_t request_size = 4 + 3 * sizeof(int32_t);
constexpr std::size_t header_size = request_size + sizeof(uint64_t);

inline std::string request(glm::ivec3 position) {
    std::string bytes = "CHK1";
    for (int axis = 0; axis < 3; ++axis) {
        const uint32_t value = static_cast<uint32_t>(position[axis]);
        for (int shift = 0; shift < 32; shift += 8) {
            bytes.push_back(static_cast<char>(value >> shift));
        }
    }
    return bytes;
}

inline bool read_request(std::string_view bytes, glm::ivec3& position) {
    if (bytes.size() != request_size || !bytes.starts_with("CHK1")) {
        return false;
    }
    bytes.remove_prefix(4);
    for (int axis = 0; axis < 3; ++axis) {
        uint32_t value = 0;
        for (int shift = 0; shift < 32; shift += 8) {
            value |= uint32_t(static_cast<unsigned char>(bytes.front())) << shift;
            bytes.remove_prefix(1);
        }
        position[axis] = std::bit_cast<int32_t>(value);
    }
    return true;
}

inline std::string snapshot(glm::ivec3 position, uint64_t revision, const ChunkData& data) {
    std::string bytes = request(position);
    for (int shift = 0; shift < 64; shift += 8) {
        bytes.push_back(static_cast<char>(revision >> shift));
    }
    const ChunkData::Blocks& blocks = data.get_blocks();
    // Air and underground chunks can usually be represented by one block ID.
    const bool uniform = std::all_of(blocks.begin(), blocks.end(),
                                     [&](BlockID block) { return block == blocks.front(); });
    bytes.append(reinterpret_cast<const char*>(blocks.data()), uniform ? 1 : blocks.size());
    return bytes;
}

inline bool read_snapshot(std::string_view bytes, glm::ivec3& position,
                          uint64_t& revision, ChunkData& data) {
    if ((bytes.size() != header_size + 1 && bytes.size() != header_size + CHUNK_VOLUME) ||
        !read_request(bytes.substr(0, request_size), position)) {
        return false;
    }
    bytes.remove_prefix(request_size);
    revision = 0;
    for (int shift = 0; shift < 64; shift += 8) {
        revision |= uint64_t(static_cast<unsigned char>(bytes.front())) << shift;
        bytes.remove_prefix(1);
    }
    if (std::any_of(bytes.begin(), bytes.end(), [](unsigned char id) {
        return id > static_cast<unsigned char>(BlockID::Glass);
    })) {
        return false;
    }
    if (bytes.size() == 1) {
        data.get_blocks().fill(static_cast<BlockID>(bytes.front()));
    } else {
        std::memcpy(data.get_blocks().data(), bytes.data(), bytes.size());
    }
    return true;
}

} // namespace chunk_protocol
