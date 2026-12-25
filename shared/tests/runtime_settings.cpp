#include "settings.hpp"

#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

int main(int argc, char** argv) {
    if (argc != 3) {
        return 1;
    }
    // Only edit a test copy in the build tree.
    std::ifstream source(argv[1]);
    std::filesystem::create_directories(argv[2]);
    std::filesystem::current_path(argv[2]);
    std::string contents;
    std::string line;
    while (std::getline(source, line)) {
        if (!line.starts_with("vertical_fov")) {
            contents += line + "\n";
        }
    }
    std::ofstream("runtime.cfg") << contents << "vertical_fov = 60\n";
    const RuntimeSettings& active = runtime_settings();
    if (active.vertical_fov != 60) {
        return 1;
    }
    std::ofstream("runtime.cfg") << contents << "vertical_fov = 90\nticks_per_second = 5\n";
    try {
        reload_runtime_settings();
        std::cerr << "Accepted a startup key during reload\n";
        return 1;
    } catch (const std::runtime_error&) {
        if (active.vertical_fov != 60) {
            std::cerr << "Partially applied invalid settings\n";
            return 1;
        }
    }
    std::ofstream("runtime.cfg") << contents << "vertical_fov = 90\n";
    reload_runtime_settings();
    return active.vertical_fov == 90 ? 0 : 1;
}
