#include "graphics/render_queue.hpp"

void RenderQueue::submit(const RenderCommand& command) {
    commands.push_back(command);
}

void RenderQueue::clear() {
    commands.clear();
}

std::span<RenderCommand> RenderQueue::get_commands() {
    return commands;
}
