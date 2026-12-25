#version 460 core

layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoord;

out vec2 texCoord;
out float brightness;

uniform mat4 view_projection;
uniform mat4 model;

void main() {
    gl_Position = view_projection * model * vec4(aPos, 1.0);
    texCoord = aTexCoord;
    brightness = 0.65 + 0.35 * aNormal.y + 0.12 * aNormal.x;
}

