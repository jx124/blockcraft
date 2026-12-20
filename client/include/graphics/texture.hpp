#pragma once

#include "glad/gl.h"

#include <cstdint>
#include <filesystem>
#include <span>
#include <vector>

struct ImageData {
    std::vector<uint8_t> pixels{};
    int width{};
    int height{};

    ImageData(const std::filesystem::path& path);
    ImageData() = default;
};

class Texture {
public:
    explicit Texture(const ImageData& image);
    explicit Texture(std::span<const ImageData> images);
    ~Texture();

    Texture(const Texture& other) = delete;
    Texture(Texture&& other) noexcept;
    Texture& operator=(const Texture& other) = delete;
    Texture& operator=(Texture&& other) noexcept;

    GLuint texture_id() const { return id; }
    void bind(GLuint unit) const;

private:
    GLuint id{};
    GLenum target{};
    int levels{};
};
