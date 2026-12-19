#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include <glm/ext/matrix_transform.hpp>

#include "graphics/mesh.hpp"
#include "graphics/shader.hpp"
#include "graphics/renderer.hpp"
#include "graphics/window.hpp"
#include "managers/input_manager.hpp"
#include "managers/client_network_manager.hpp"
#include "ui/imgui_layer.hpp"
#include "ui/debug_ui.hpp"
#include "utility/log.hpp"

// settings
const unsigned int SCR_WIDTH = 800;
const unsigned int SCR_HEIGHT = 600;

int main() {
    struct GLFWLifetime {
        ~GLFWLifetime() {
            LOG_DEBUG("Destroying GLFW context");
            glfwTerminate();
        }
    } glfw_lifetime;

    if (!glfwInit()) {
        LOG_ERROR("Cannot initialize GLFW");
        return -1;
    }

    InputManager input;

    Window window(SCR_WIDTH, SCR_HEIGHT, "Blockcraft Client", input);
    ImGuiLayer imgui(window);

    DebugUI debug;
    DebugStats stats;

    if (!gladLoadGL(glfwGetProcAddress)) {
        LOG_ERROR("Cannot initialize GLAD");
        return -1;
    }

    ClientNetworkManager network;
    network.connect("tcp://localhost:5555");

    std::vector<Vertex> vertices({
        {{ 0.5f,  0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 1.0f}}, // top right
        {{ 0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {1.0f, 0.0f}}, // bottom right
        {{-0.5f, -0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 0.0f}}, // bottom left
        {{-0.5f,  0.5f, 0.0f}, {0.0f, 0.0f, 1.0f}, {0.0f, 1.0f}}, // top left 
    });

    std::vector<GLuint> indices({
        0, 1, 3,  // first Triangle
        1, 2, 3   // second Triangle
    });

    MeshData data(vertices, indices);
    Renderer renderer;
    Handle<Mesh> mesh = renderer.create_mesh(data);
    Handle<Shader> shader = renderer.create_shader("data/shaders/vertex.glsl", "data/shaders/fragment.glsl");
    Handle<Texture> texture = renderer.create_texture(ImageData("data/assets/dirt.png"));
    Handle<Material> material = renderer.create_material({
        shader,
        texture
    });
    Camera camera;

    while (!window.should_close()) {
        input.begin_frame();
        window.poll_events();
        if (input.get_key(GLFW_KEY_Q).held) {
            network.enqueue("Q");
        }
        network.poll();

        imgui.begin_frame();

        debug.calculate(stats, glfwGetTime());
        debug.draw(stats);

        renderer.begin_frame(camera);
        renderer.submit({
            mesh,
            material,
            glm::identity<glm::mat4>()
        });
        renderer.end_frame();

        imgui.end_frame();

        window.swap_buffers();
    }
    return 0;
}
