#include "application.hpp"

#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"

#include "glm/ext/matrix_transform.hpp"

Application::Application(int width, int height)
    : glfw(),
      input(),
      window(width, height, "Blockcraft Client", input),
      renderer(),
      camera(),
      imgui(window),
      debug(),
      stats(),
      network()
{}

void Application::run() {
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
    Handle<Mesh> mesh = renderer.create_mesh(data);
    Handle<Shader> shader = renderer.create_shader("data/shaders/vertex.glsl", "data/shaders/fragment.glsl");
    Handle<Texture> texture = renderer.create_texture(ImageData("data/assets/dirt.png"));
    Handle<Material> material = renderer.create_material({
        shader,
        texture
    });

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
}
