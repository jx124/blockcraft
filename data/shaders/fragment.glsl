#version 460 core

in vec2 texCoord;
in float brightness;
out vec4 FragColor;

layout (binding = 0) uniform sampler2D image;

void main() {
    FragColor = texture(image, texCoord);
    FragColor.rgb *= brightness;
}

