#pragma once

#include <cstdint>
#include <limits>

template <typename T>
struct Handle {
    uint32_t index = std::numeric_limits<uint32_t>::max();
    uint32_t generation{};

    bool operator==(const Handle& other) const = default;
};
