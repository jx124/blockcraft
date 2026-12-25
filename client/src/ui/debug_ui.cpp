#include "ui/debug_ui.hpp"

#include "imgui.h"
#include "settings.hpp"
#include <cmath>

#include "utility/log.hpp"

DebugUI::~DebugUI() {
    LOG_DEBUG("Destroying DebugUI");
}

void DebugUI::calculate(DebugStats& stats, float curr_time) {
    stats.frame_time_s = curr_time - stats.prev_frame_timestamp;
    const float weight = runtime_settings().debug_smoothing_weight;
    stats.smoothed_frame_time_s = std::lerp(stats.smoothed_frame_time_s, stats.frame_time_s, weight);
    stats.fps = std::lerp(stats.fps, 1.0f / stats.frame_time_s, weight);
    stats.prev_frame_timestamp = curr_time;
}

void DebugUI::draw(const DebugStats& stats) {
    if (!visible)
        return;

    if (ImGui::Begin("Debug", &visible)) {
        ImGui::Text("FPS: %.1f", stats.fps);
        ImGui::Text("Frame time: %.2f ms", stats.smoothed_frame_time_s * 1000);

        history[offset] = stats.frame_time_s * 1000.0f;
        offset = (offset + 1) % HISTORY_SIZE;

        if (count < HISTORY_SIZE) {
            ++count;
        }

        ImGui::PlotLines(
            "##frame_times",
            history.data(),
            count,
            count == HISTORY_SIZE ? offset : 0,
            nullptr,
            0.0f,
            runtime_settings().debug_plot_max_ms,
            ImVec2(-1.0f, 100.0f)
        );

        ImGui::Separator();

        ImGui::Text("Loaded chunks: %zu", stats.loaded_chunks);
        ImGui::Text("Visible chunks: %zu", stats.visible_chunks);

        ImGui::Separator();

        ImGui::Text(
            "Position: %.2f, %.2f, %.2f",
            stats.player_position.x,
            stats.player_position.y,
            stats.player_position.z
        );
    }

    ImGui::End();
}
