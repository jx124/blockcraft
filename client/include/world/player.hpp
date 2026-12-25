#pragma once

#include <glm/vec3.hpp>

struct Player {
    glm::vec3 position{0.0f, 31.0f, 0.0f};
    glm::vec3 direction{0.0f, -0.6f, -0.8f};
};
