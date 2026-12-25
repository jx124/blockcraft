#include "settings.hpp"
#include "world/chunk_data.hpp"

#include <charconv>
#include <cmath>
#include <fstream>
#include <stdexcept>
#include <unordered_map>

namespace {
std::string trim(const std::string& value) {
    const std::size_t start = value.find_first_not_of(" \t\r");
    if (start == std::string::npos) {
        return {};
    }
    return value.substr(start, value.find_last_not_of(" \t\r") - start + 1);
}

class Config {
public:
    explicit Config(const std::string& path) : filename(path) {
        std::ifstream file(filename);
        if (!file) {
            throw std::runtime_error("Cannot open " + filename + " in the working directory");
        }
        std::string line;
        for (int number = 1; std::getline(file, line); ++number) {
            line = trim(line.substr(0, line.find('#')));
            if (line.empty()) {
                continue;
            }
            const std::size_t separator = line.find('=');
            if (separator == std::string::npos || separator == 0 ||
                !values.emplace(trim(line.substr(0, separator)), trim(line.substr(separator + 1))).second) {
                throw std::runtime_error(filename + " invalid or duplicate entry on line " + std::to_string(number));
            }
        }
    }

    std::string take(const std::string& key) {
        auto entry = values.find(key);
        if (entry == values.end() || entry->second.empty()) {
            throw std::runtime_error(filename + " missing " + key);
        }
        std::string value = entry->second;
        values.erase(entry);
        return value;
    }

    template<typename T>
    void read(const std::string& key, T& target, double min, double max) {
        const std::string value = take(key);
        const char* end = value.data() + value.size();
        const auto [ptr, error] = std::from_chars(value.data(), end, target);
        if (error != std::errc{} || ptr != end || !std::isfinite(target) || target < min || target > max) {
            throw std::runtime_error(filename + " invalid " + key + " = " + value);
        }
    }

    void check_unused() const {
        if (!values.empty()) {
            throw std::runtime_error(filename + " unknown key " + values.begin()->first);
        }
    }

private:
    std::string filename;
    std::unordered_map<std::string, std::string> values;
};

Settings load_settings() {
    Config config("settings.cfg");
    Settings s{};
    config.read("ticks_per_second", s.ticks_per_second, 1, 1000);
    config.read("max_frame_seconds", s.max_frame_seconds, 1.0 / s.ticks_per_second, 10);
    s.client_endpoint = config.take("client_endpoint");
    s.server_endpoint = config.take("server_endpoint");
    config.read("requests_per_poll", s.requests_per_poll, 1, 65536);

    config.read("window_width", s.window_width, 1, 32768);
    config.read("window_height", s.window_height, 1, 32768);
    config.read("spawn_x", s.spawn_x, -10000000, 10000000);
    config.read("spawn_y", s.spawn_y, -10000000, 10000000);
    config.read("spawn_z", s.spawn_z, -10000000, 10000000);
    config.read("spawn_yaw_radians", s.spawn_yaw_radians, -1000, 1000);
    config.read("spawn_pitch_radians", s.spawn_pitch_radians, -1.5705f, 1.5705f);

    config.read("worker_count", s.worker_count, 1, 256);
    config.read("max_pending_chunks", s.max_pending_chunks, 1, 65536);
    config.read("terrain_wavelength", s.terrain_wavelength, 0.001, 1000000);
    config.read("terrain_base_height", s.terrain_base_height, -100000, 100000);
    config.read("terrain_amplitude", s.terrain_amplitude, 0, 100000);
    config.read("dirt_depth", s.dirt_depth, 0, WORLD_HEIGHT);
    config.check_unused();
    return s;
}

RuntimeSettings load_runtime_settings() {
    Config config("runtime.cfg");
    RuntimeSettings s{};
    config.read("vertical_fov", s.vertical_fov, 1, 179);
    config.read("near_plane", s.near_plane, 0.0001f, 100000);
    config.read("far_plane", s.far_plane, 0.0001f, 1000000);
    if (s.near_plane >= s.far_plane) {
        throw std::runtime_error("runtime.cfg near_plane must be smaller than far_plane");
    }
    config.read("sky_red", s.sky_red, 0, 1);
    config.read("sky_green", s.sky_green, 0, 1);
    config.read("sky_blue", s.sky_blue, 0, 1);
    config.read("debug_smoothing_weight", s.debug_smoothing_weight, 0.000001, 1);
    config.read("debug_plot_max_ms", s.debug_plot_max_ms, 0.001, 100000);

    config.read("move_speed", s.move_speed, 0, 10000);
    config.read("mouse_sensitivity", s.mouse_sensitivity, 0, 1);
    config.read("pitch_limit_radians", s.pitch_limit_radians, 0, 1.5705f);
    config.read("render_radius", s.render_radius, 0, 64);
    config.read("request_radius", s.request_radius, s.render_radius, 64);
    config.read("unload_radius", s.unload_radius, s.request_radius, 128);
    config.read("in_flight_requests", s.in_flight_requests, 1, 65536);
    config.read("retry_seconds", s.retry_seconds, 1, 3600);
    config.read("meshes_per_frame", s.meshes_per_frame, 1, 1024);

    config.read("snapshots_per_frame", s.snapshots_per_frame, 1, 65536);
    config.check_unused();
    return s;
}

RuntimeSettings& active_runtime_settings() {
    static RuntimeSettings active = load_runtime_settings();
    return active;
}
} // namespace

const Settings& settings() {
    static const Settings config = load_settings();
    return config;
}

const RuntimeSettings& runtime_settings() {
    return active_runtime_settings();
}

void reload_runtime_settings() {
    RuntimeSettings& active = active_runtime_settings();
    active = load_runtime_settings();
}
