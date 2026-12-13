#version 460 core

in vec2 texCoord;
out vec4 FragColor;

layout (binding = 0) uniform sampler2D image;

void main() {
    FragColor = texture(image, texCoord);
}

