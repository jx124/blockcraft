#include "graphics/texture.hpp"

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#include <algorithm>
#include <bit>
#include <cstddef>
#include <iostream>
#include <memory>
#include <stdexcept>
#include <utility>

ImageData::ImageData(const std::filesystem::path& path) {
    int channels;

    auto* raw = stbi_load(
        path.string().c_str(),
        &width,
        &height,
        &channels,
        STBI_rgb_alpha
    );

    if (!raw) {
        throw std::runtime_error("Failed to load image: " + path.string());
    }

    // call deleter at the end of the scope
    std::unique_ptr<stbi_uc, decltype(&stbi_image_free)> data(raw, stbi_image_free);

    size_t size = width * height * 4;
    pixels = std::vector<uint8_t>(data.get(), data.get() + size);
}

Texture::Texture(const ImageData& image) {
    if (image.width <= 0 || image.height <= 0 || image.pixels.size() != static_cast<size_t>(image.width * image.height * 4)) {
        throw std::invalid_argument("Invalid image data");
    }

    target = GL_TEXTURE_2D;
    levels = std::bit_width(static_cast<unsigned int>(std::max(image.width, image.height)));

    glCreateTextures(target, 1, &id);

    // allocate storage
    glTextureStorage2D(id, levels, GL_RGBA8, image.width, image.height);

    // upload the base mipmap
    glTextureSubImage2D(
        id,
        0,
        0,
        0,
        image.width,
        image.height,
        GL_RGBA,
        GL_UNSIGNED_BYTE,
        image.pixels.data()
    );

    glGenerateTextureMipmap(id);

    // configure texture settings
    glTextureParameteri(id, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(id, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(id, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(id, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

Texture::Texture(std::span<const ImageData> images) {
    if (images.empty()) {
        throw std::invalid_argument("Empty image data array");
    }

    int width = images.front().width;
    int height = images.front().height;
    int layers = images.size();

    if (width <= 0 || height <= 0) {
        throw std::invalid_argument("Invalid image array data");
    }

    for (const auto& image : images) {
        if (image.width != width
                || image.height != height
                || image.pixels.size() != static_cast<size_t>(image.width * image.height * 4)) {
            throw std::invalid_argument("Invalid image array dimensions");
        }
    }

    target = GL_TEXTURE_2D_ARRAY;
    levels = std::bit_width(static_cast<unsigned int>(std::max(width, height)));

    glCreateTextures(target, 1, &id);

    // allocate storage
    glTextureStorage3D(id, levels, GL_RGBA8, width, height, layers);

    for (int layer = 0; layer < layers; layer++) {
        // upload the base mipmap
        glTextureSubImage3D(
            id,
            0,
            0,
            0,
            layer,
            width,
            height,
            1,
            GL_RGBA,
            GL_UNSIGNED_BYTE,
            images[layer].pixels.data()
        );
    }

    glGenerateTextureMipmap(id);

    // configure texture settings
    glTextureParameteri(id, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTextureParameteri(id, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTextureParameteri(id, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTextureParameteri(id, GL_TEXTURE_WRAP_T, GL_REPEAT);
}

Texture::~Texture() {
    std::cout << "Destroying Texture " << id << std::endl;
    glDeleteTextures(1, &id);
}

Texture::Texture(Texture&& other) noexcept
    : id(std::exchange(other.id, 0)),
      target(other.target),
      levels(other.levels) {}

Texture& Texture::operator=(Texture&& other) noexcept {
    if (this != &other) {
        glDeleteTextures(1, &id);

        id = std::exchange(other.id, 0);
        target = other.target;
        levels = other.levels;
    }

    return *this;
}

void Texture::bind(GLuint unit) const {
    glBindTextureUnit(unit, id);
}
