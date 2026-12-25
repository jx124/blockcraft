#pragma once

#include <cstddef>
#include <string>

struct Settings {
    int ticks_per_second;
    double max_frame_seconds;
    std::string client_endpoint;
    std::string server_endpoint;
    int requests_per_poll;

    int window_width;
    int window_height;
    float spawn_x;
    float spawn_y;
    float spawn_z;
    float spawn_yaw_radians;
    float spawn_pitch_radians;

    std::size_t worker_count;
    std::size_t max_pending_chunks;
    double terrain_wavelength;
    double terrain_base_height;
    double terrain_amplitude;
    int dirt_depth;
};

const Settings& settings();

struct RuntimeSettings {
    float vertical_fov;
    float near_plane;
    float far_plane;
    float sky_red;
    float sky_green;
    float sky_blue;
    float debug_smoothing_weight;
    float debug_plot_max_ms;

    float move_speed;
    float mouse_sensitivity;
    float pitch_limit_radians;

    int render_radius;
    int request_radius;
    int unload_radius;
    std::size_t in_flight_requests;
    int retry_seconds;
    int meshes_per_frame;
    int snapshots_per_frame;
};

// Client main thread only. References remain valid across successful reloads.
const RuntimeSettings& runtime_settings();
void reload_runtime_settings();
