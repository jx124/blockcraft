#pragma once

#include <glm/ext/vector_float3.hpp>
#include <glm/ext/vector_float4.hpp>
#include <glm/geometric.hpp>

#include <array>

struct Frustum {
    // World-space planes face inward. Zero planes leave the volume unbounded.
    std::array<glm::vec4, 6> planes{
        glm::vec4(0.0f), glm::vec4(0.0f), glm::vec4(0.0f),
        glm::vec4(0.0f), glm::vec4(0.0f), glm::vec4(0.0f)
    };

    bool intersects(glm::vec3 minimum, glm::vec3 maximum) const {
        for (const auto& plane : planes) {
            const glm::vec3 nearest_inside{
                plane.x >= 0.0f ? maximum.x : minimum.x,
                plane.y >= 0.0f ? maximum.y : minimum.y,
                plane.z >= 0.0f ? maximum.z : minimum.z
            };
            if (glm::dot(glm::vec3(plane), nearest_inside) + plane.w < 0.0f) {
                return false;
            }
        }
        return true;
    }
};
