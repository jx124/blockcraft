#include "application.hpp"
#include "settings.hpp"

#include <iostream>

int main() try {
    const Settings& config = settings();
    runtime_settings();
    Application app(config.window_width, config.window_height);
    app.run();
} catch (const std::exception& error) {
    std::cerr << error.what() << '\n';
    return 1;
}
