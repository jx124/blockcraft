#pragma once

#include "graphics/glfw_context.hpp"
#include "graphics/window.hpp"
#include "graphics/renderer.hpp"
#include "ui/debug_ui.hpp"
#include "ui/imgui_layer.hpp"
#include "managers/client_chunk_manager.hpp"
#include "managers/client_network_manager.hpp"
#include "world/player.hpp"

class Application {
public:
    Application(int width, int height);
    void run();

private:
    void initialize();

    GLFWContext glfw;
    InputManager input;
    Window window;
    Renderer renderer;
    Camera camera;
    ImGuiLayer imgui;
    DebugUI debug;
    DebugStats stats;
    ClientNetworkManager network;
    ClientChunkManager chunks;
    Player player;
};
