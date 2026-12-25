#include "application.hpp"

#define GLAD_GL_IMPLEMENTATION
#include "glad/gl.h"

#include "fixed_timestep.hpp"
#include "settings.hpp"
#include "utility/log.hpp"

#include <exception>

#include <glm/ext/matrix_clip_space.hpp>
#include <glm/ext/matrix_transform.hpp>
#include <glm/matrix.hpp>
#include <glm/common.hpp>

Application::Application(int width, int height)
    : glfw(),
      input(),
      window(width, height, "Blockcraft Client", input),
      renderer(),
      camera(),
      imgui(window),
      debug(),
      stats(),
      network(),
      chunks(renderer)
{
    initialize();
}

void Application::initialize() {
    const Settings& config = settings();
    const RuntimeSettings& runtime = runtime_settings();
    network.connect(config.client_endpoint);
    player.position = {config.spawn_x, config.spawn_y, config.spawn_z};
    player.set_direction(config.spawn_yaw_radians, config.spawn_pitch_radians);
    player.clamp_pitch(runtime.pitch_limit_radians);

    const Handle<Shader> shader = renderer.create_shader("data/shaders/vertex.glsl", "data/shaders/fragment.glsl");
    const Handle<Texture> grass = renderer.create_texture(ImageData("data/assets/grass.png"));
    const Handle<Texture> water = renderer.create_texture(ImageData("data/assets/water.png"));
    const Handle<Material> opaque = renderer.create_material({shader, grass});
    const Handle<Material> transparent = renderer.create_material({
        shader, water, {.depth_write = false, .blending = true}, RenderPass::Transparent
    });
    chunks.set_materials(opaque, transparent);
}

void Application::run() {
    const Settings& config = settings();
    const RuntimeSettings& runtime = runtime_settings();
    glm::vec3 previous_position = player.position;
    FixedTimestep simulation(config.ticks_per_second, config.max_frame_seconds);

    GLFWwindow* handle = window.get_handle();
    bool captured = true;
    glfwSetInputMode(handle, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
    double previous = glfwGetTime();
    while (!window.should_close()) {
        input.begin_frame();
        window.poll_events();
        const double now = glfwGetTime();
        simulation.advance(now - previous);
        previous = now;
        if (input.get_key(GLFW_KEY_F3).pressed) {
            debug.toggle();
        }
        if (input.get_key(GLFW_KEY_F5).pressed) {
            try {
                reload_runtime_settings();
                player.clamp_pitch(runtime.pitch_limit_radians);
                LOG_INFO("Reloaded runtime.cfg");
            } catch (const std::exception& error) {
                LOG_ERROR("Keeping previous settings. {}", error.what());
            }
        }
        if (input.get_key(GLFW_KEY_ESCAPE).pressed) {
            captured = !captured;
            glfwSetInputMode(handle, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
            input.reset_cursor();
            input.clear_movement();
        }
        if (captured) {
            input.update_camera(player);
        }
        while (simulation.consume_tick()) {
            previous_position = player.position;
            if (captured) {
                input.update_movement(player, float(simulation.tick_seconds()));
            }
        }
        chunks.stream(player.position, network);
        network.poll(chunks);
        chunks.update(player.position);

        int width, height;
        glfwGetFramebufferSize(handle, &width, &height);
        if (width == 0 || height == 0) {
            glfwWaitEventsTimeout(simulation.seconds_until_tick());
            continue;
        }
        camera.position = glm::mix(previous_position, player.position, simulation.alpha());
        const glm::mat4 projection = glm::perspective(glm::radians(runtime.vertical_fov), float(width) / height,
                                                      runtime.near_plane, runtime.far_plane);
        const glm::mat4 view = glm::lookAt(camera.position, camera.position + player.direction, glm::vec3(0, 1, 0));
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
