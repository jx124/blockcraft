#pragma once

#include <glm/ext/vector_float3.hpp>

#include <array>
#include <cstddef>

struct DebugStats {
    float frame_time_s{};
    float smoothed_frame_time_s{};
    float fps{};
    float prev_frame_timestamp{};

    size_t loaded_chunks{};
    size_t visible_chunks{};
    size_t draw_calls{};
    size_t triangle_count{};

    glm::vec3 player_position{};
};

class DebugUI {
public:
    DebugUI() = default;
    ~DebugUI();

    DebugUI(const DebugUI&) = delete;
    DebugUI& operator=(const DebugUI&) = delete;
    DebugUI(DebugUI&&) = delete;
    DebugUI& operator=(DebugUI&&) = delete;

    void calculate(DebugStats& stats, float curr_time);
    void draw(const DebugStats& stats);

private:
    bool visible = true;

    // frame time plot
    constexpr static int HISTORY_SIZE = 240;
    std::array<float, HISTORY_SIZE> history{}; // frame time in ms
    int offset = 0;
    int count = 0;

};
