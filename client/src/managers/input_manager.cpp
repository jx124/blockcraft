#include "managers/input_manager.hpp"

#include <glm/geometric.hpp>
#include <algorithm>
#include <cmath>

void InputManager::reset_cursor() {
    cursor_initialized = false;
    cursor_delta = {};
}

void InputManager::update_player(Player& player, float seconds) const {
    constexpr float sensitivity = 0.0025f;
    constexpr float speed = 12.0f;
    const glm::vec3& direction = player.direction;
    const float yaw = std::atan2(direction.x, -direction.z) + float(cursor_delta.x) * sensitivity;
    const float pitch = std::clamp(std::asin(direction.y) - float(cursor_delta.y) * sensitivity,
                                   -1.55f, 1.55f);
    const glm::vec3 forward(std::sin(yaw), 0.0f, -std::cos(yaw));
    const glm::vec3 right(-forward.z, 0.0f, forward.x);
    player.direction = forward * std::cos(pitch) + glm::vec3(0, std::sin(pitch), 0);

    const glm::vec3 movement = forward * float(keys[GLFW_KEY_W].held - keys[GLFW_KEY_S].held)
                        + right * float(keys[GLFW_KEY_D].held - keys[GLFW_KEY_A].held);
    if (glm::dot(movement, movement) > 0.0f) {
        player.position += glm::normalize(movement) * speed * seconds;
    }
}

void InputManager::on_key(int key, int action) {
    if (key < 0 || key > GLFW_KEY_LAST) {
        return;
    }
    keys[key].update(action);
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
