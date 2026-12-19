#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"
#include "GLFW/glfw3.h"

#include <glm/ext/matrix_transform.hpp>

#include "imgui.h"
#include "imgui_impl_glfw.h"
#include "imgui_impl_opengl3.h"

#include "blockcraft/log.hpp"
#include "graphics/mesh.hpp"
#include "graphics/shader.hpp"
#include "graphics/renderer.hpp"
#include "graphics/window.hpp"
#include "managers/input_manager.hpp"
#include "managers/client_network_manager.hpp"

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

    // Setup Dear ImGui context
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGuiIO& io = ImGui::GetIO();
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;     // Enable Keyboard Controls
    io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;      // Enable Gamepad Controls
    io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;         // IF using Docking Branch

    // Setup Platform/Renderer backends
    ImGui_ImplGlfw_InitForOpenGL(window.get_handle(), true);          // Second param install_callback=true will install GLFW callbacks and chain to existing ones.
    ImGui_ImplOpenGL3_Init();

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

        ImGui_ImplOpenGL3_NewFrame();
        ImGui_ImplGlfw_NewFrame();
        ImGui::NewFrame();
        ImGui::DockSpaceOverViewport(0, nullptr, ImGuiDockNodeFlags_PassthruCentralNode);
        ImGui::ShowDemoWindow(); // Show demo window! :)

        renderer.begin_frame(camera);
        renderer.submit({
            mesh,
            material,
            glm::identity<glm::mat4>()
        });
        renderer.end_frame();

        ImGui::Render();
        ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());

        window.swap_buffers();
    }

    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
    return 0;
}
