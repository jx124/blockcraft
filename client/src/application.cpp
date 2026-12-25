#include "application.hpp"

#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"

#include "managers/client_chunk_manager.hpp"
#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/matrix.hpp>
#include <algorithm>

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

    const Handle<Shader> shader = renderer.create_shader("data/shaders/vertex.glsl", "data/shaders/fragment.glsl");
    const Handle<Texture> grass = renderer.create_texture(ImageData("data/assets/grass.png"));
    const Handle<Texture> water = renderer.create_texture(ImageData("data/assets/water.png"));
    const Handle<Material> opaque = renderer.create_material({shader, grass});
    const Handle<Material> transparent = renderer.create_material({
        shader, water, {.depth_write = false, .blending = true}, RenderPass::Transparent
    });
    ClientChunkManager chunks(renderer, opaque, transparent);

    GLFWwindow* handle = window.get_handle();
    bool captured = true;
    glfwSetInputMode(handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    double previous = glfwGetTime();
    while (!window.should_close()) {
        input.begin_frame();
        window.poll_events();
        const double now = glfwGetTime();
        const float seconds = std::min(float(now - previous), 0.1f);
        previous = now;
        if (input.get_key(GLFW_KEY_ESCAPE).pressed) {
            captured = !captured;
            glfwSetInputMode(handle, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            input.reset_cursor();
        }
        if (captured) {
            input.update_player(player, seconds);
        }
        chunks.stream(player.position, network);
        network.poll(chunks);
        chunks.update(player.position);

        int width, height;
        glfwGetFramebufferSize(handle, &width, &height);
        if (width == 0 || height == 0) {
            glfwWaitEventsTimeout(0.05);
            continue;
        }
        camera.position = player.position;
        const glm::mat4 projection = glm::perspective(glm::radians(70.0f), float(width) / height, 0.1f, 400.0f);
        const glm::mat4 view = glm::lookAt(player.position, player.position + player.direction, glm::vec3(0, 1, 0));
        camera.view_projection = projection * view;
        const glm::mat4 rows = glm::transpose(camera.view_projection);
        const Frustum frustum{{
            rows[3] + rows[0], rows[3] - rows[0],
            rows[3] + rows[1], rows[3] - rows[1],
            rows[3] + rows[2], rows[3] - rows[2]
        }};

        renderer.begin_frame(camera);
        stats.visible_chunks = chunks.submit_render_commands(frustum);
        stats.loaded_chunks = chunks.loaded_count();
        stats.player_position = player.position;
        renderer.end_frame();

        imgui.begin_frame();
        debug.calculate(stats, glfwGetTime());
        debug.draw(stats);
        imgui.end_frame();

        window.swap_buffers();
    }
}
