#pragma once

#include "graphics/handle.hpp"

#include <cstdint>
#include <optional>
#include <vector>

template <typename T>
class ResourcePool {
public:
    template <typename... Args>
    Handle<T> create(Args&... args) {
        uint32_t index;

        if (!free_indices.empty()) {
            index = free_indices.back();
            free_indices.pop_back();
        } else {
            index = static_cast<uint32_t>(slots.size());
            slots.emplace_back();
        }

        Slot& slot = slots[index];
        slot.resource.emplace(std::forward<Args>(args)...);

        return {
            index,
            slot.generation
        };
    }

    bool valid(Handle<T> handle) const {
        return handle.index < slots.size()
            && slots[handle.index].generation == handle.generation
            && slots[handle.index].resource.has_value();
    }

    T* get(Handle<T> handle) {
        if (!valid(handle)) {
            return nullptr;
        }

        return &slots[handle.index].resource.value();
    }

    const T* get(Handle<T> handle) const {
        if (!valid(handle)) {
            return nullptr;
        }

        return &slots[handle.index].resource.value();
    }

    bool destroy(Handle<T> handle) {
        if (!valid(handle)) {
            return false;
        }

        Slot& slot = slots[handle.index];
        slot.resource.reset();
        slot.generation++;

        free_indices.push_back(handle.index);
        return true;
    }

private:
    struct Slot {
        std::optional<T> resource{};
        uint32_t generation{};
    };

    std::vector<Slot> slots{};
    std::vector<uint32_t> free_indices{}; // indices are added here when freed from the pool for reuse
};
