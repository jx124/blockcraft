#pragma once

#include <algorithm>
#include <cmath>
#include <glm/vec3.hpp>

struct Player {
    glm::vec3 position{};
    glm::vec3 direction{0, 0, -1};

    void clamp_pitch(float limit) {
        const float pitch = std::asin(direction.y);
        if (std::abs(pitch) > limit) {
            set_direction(std::atan2(direction.x, -direction.z), std::clamp(pitch, -limit, limit));
        }
    }

    void set_direction(float yaw, float pitch) {
        direction = {std::sin(yaw) * std::cos(pitch), std::sin(pitch), -std::cos(yaw) * std::cos(pitch)};
    }
};
