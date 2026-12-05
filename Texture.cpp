//
// Created by trric on 2026-11-08.
//

#include "Texture.h"

#include <cstddef>
#include <stdexcept>
#include <string>

#include "stb_image.h"

Texture::Texture(const char *path) {
    int text_width = 0;
    int text_height = 0;
    int channels = 0;
    stbi_set_flip_vertically_on_load(true);
    unsigned char* data = stbi_load(path, &text_width, &text_height, &channels, 4);
    if (!data) {
        throw std::runtime_error("Failed to load texture " + std::string(path));
    }

    const auto pixelCount = static_cast<std::size_t>(text_width)
                          * static_cast<std::size_t>(text_height);
    for (std::size_t pixel = 0; pixel < pixelCount; ++pixel) {
        if (data[pixel * 4 + 3] < 255) {
            _hasTransparency = true;
            break;
        }
    }

    glActiveTexture(GL_TEXTURE0);
    GLuint tex;
    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, text_width, text_height, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    stbi_image_free(data);
    _id = tex;
}

Texture::~Texture() {
    glDeleteTextures(1, &_id);
}

Texture::Texture(Texture &&other) noexcept
    : _id(other._id), _hasTransparency(other._hasTransparency) {
    other._id = 0;
    other._hasTransparency = false;
}

Texture& Texture::operator=(Texture &&other) noexcept {
    if (this == &other) {
        return *this;
    }

    glDeleteTextures(1, &_id);

    _id = other._id;
    _hasTransparency = other._hasTransparency;
    other._id = 0;
    other._hasTransparency = false;
    return *this;
}

void Texture::bind(const GLuint unit) const {
    glBindTextureUnit(unit, _id);
}
