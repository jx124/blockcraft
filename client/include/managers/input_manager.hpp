#pragma once

#include "GLFW/glfw3.h"
#include "world/player.hpp"

#include <array>
#include <glm/ext/vector_double2.hpp>

struct ButtonState {
    bool pressed = false;  // true on the frame in which the key is pressed
    bool held = false;     // true on the frames in which the key is held, excluding the key release frame 
    bool released = false; // true on the frame in which the key is released

    void update(int action) {
        if (action == GLFW_PRESS) {
            pressed = true;
            held = true;
        } else if (action == GLFW_RELEASE) {
            held = false;
            released = true;
        }
    }
};

class InputManager {
public:
    void on_key(int key, int action);
    void on_button(int button, int action);
    void on_cursor(double xpos, double ypos);
    void on_scroll(double xoffset, double yoffset);

    const ButtonState& get_key(int key);
    const ButtonState& get_mouse(int key);
    const glm::dvec2& get_cursor_pos();
    const glm::dvec2& get_cursor_delta();
    const glm::dvec2& get_scroll_delta();

    void begin_frame();
    void reset_cursor();
    void update_camera(Player& player) const;
    void update_movement(Player& player, float seconds);
    void clear_movement();

private:
    std::array<ButtonState, GLFW_KEY_LAST + 1> keys{};
    std::array<ButtonState, GLFW_MOUSE_BUTTON_LAST + 1> buttons{};
    // Preserve short taps until the next simulation tick.
    std::array<bool, GLFW_KEY_LAST + 1> pending_movement{};
    glm::dvec2 cursor_pos{};
    glm::dvec2 cursor_delta{};
    glm::dvec2 scroll_delta{};
    bool cursor_initialized = false; // prevent jump
};
