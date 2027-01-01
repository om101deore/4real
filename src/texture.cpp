#include "texture.hpp"

#include <glad/glad.h>

#include <stdexcept>
#include <utility>

#include "stb_image.h"

Texture::Texture(const char* file_path) {
    int w, h, channels;

    unsigned char* data = stbi_load(file_path, &w, &h, &channels, 0);
    if (!data) {
        throw std::runtime_error("Failed to load texture");
    }
    GLenum format = channels == 4 ? GL_RGBA : channels == 3 ? GL_RGB : GL_RED;

    glGenTextures(1, &_texture);
    glBindTexture(GL_TEXTURE_2D, _texture);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, format, w, h, 0, format, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    stbi_image_free(data);
}

Texture::~Texture() {
    release();
}

Texture::Texture(Texture&& other) : _texture(std::exchange(other._texture, 0)) {}

void Texture::bind(unsigned int unit) const {
    glActiveTexture(GL_TEXTURE0 + unit);
    glBindTexture(GL_TEXTURE_2D, _texture);
}

Texture& Texture::operator=(Texture&& other) {
    if (this != &other) {
        release();
        _texture = std::exchange(other._texture, 0);
    }

    return *this;
}

void Texture::release() noexcept {
    if (_texture) glDeleteTextures(1, &_texture);
    _texture = 0;
}
