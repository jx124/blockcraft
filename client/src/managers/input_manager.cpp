#include "managers/input_manager.hpp"
#include "settings.hpp"

#include <glm/geometric.hpp>
#include <algorithm>
#include <cmath>

void InputManager::reset_cursor() {
    cursor_initialized = false;
    cursor_delta = {};
}

void InputManager::update_camera(Player& player) const {
    if (cursor_delta == glm::dvec2(0.0)) {
        return;
    }
    const float sensitivity = runtime_settings().mouse_sensitivity;
    const float limit = runtime_settings().pitch_limit_radians;
    const glm::vec3& direction = player.direction;
    const float yaw = std::atan2(direction.x, -direction.z) + float(cursor_delta.x) * sensitivity;
    const float pitch = std::clamp(std::asin(direction.y) - float(cursor_delta.y) * sensitivity, -limit, limit);
    player.set_direction(yaw, pitch);
}

void InputManager::clear_movement() {
    pending_movement.fill(false);
}

void InputManager::update_movement(Player& player, float seconds) {
    const auto active = [this](int key) { return keys[key].held || pending_movement[key]; };
    const glm::vec3 forward = glm::normalize(glm::vec3(player.direction.x, 0, player.direction.z));
    const glm::vec3 right(-forward.z, 0.0f, forward.x);
    const glm::vec3 movement = forward * float(active(GLFW_KEY_W) - active(GLFW_KEY_S))
                        + right * float(active(GLFW_KEY_D) - active(GLFW_KEY_A));
    clear_movement();
    if (glm::dot(movement, movement) > 0.0f) {
        player.position += glm::normalize(movement) * runtime_settings().move_speed * seconds;
    }
}

void InputManager::on_key(int key, int action) {
    if (key < 0 || key > GLFW_KEY_LAST) {
        return;
    }
    keys[key].update(action);
    if (action == GLFW_PRESS) {
        pending_movement[key] = true;
    }
}

void InputManager::on_button(int button, int action) {
    if (button < 0 || button > GLFW_MOUSE_BUTTON_LAST) {
        return;
    }
    buttons[button].update(action);
}

void InputManager::on_cursor(double xpos, double ypos) {
    glm::dvec2 pos{xpos, ypos};

    if (cursor_initialized) {
        cursor_delta += pos - cursor_pos;
    }

    cursor_pos = pos;
    cursor_initialized = true;
}

void InputManager::on_scroll(double xoffset, double yoffset) {
    scroll_delta += glm::dvec2{xoffset, yoffset};
}

const ButtonState& InputManager::get_key(int key) {
    return keys.at(key);
}
const ButtonState& InputManager::get_mouse(int key) {
    return buttons.at(key);
}

const glm::dvec2& InputManager::get_cursor_pos() {
    return cursor_pos;
}

const glm::dvec2& InputManager::get_cursor_delta() {
    return cursor_delta;
}

const glm::dvec2& InputManager::get_scroll_delta() {
    return scroll_delta;
}

void InputManager::begin_frame() {
    for (auto& key : keys) {
        key.pressed = false;
        key.released = false;
    }
    for (auto& button : buttons) {
        button.pressed = false;
        button.released = false;
    }
    cursor_delta = {0.0, 0.0};
    scroll_delta = {0.0, 0.0};
}
