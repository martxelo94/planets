#include "texture_buffer.hpp"
#include "core/debug.hpp"
#include "color.hpp"
#include "texture.hpp"

#include <cstddef>
// #include <glad/gl.h>
#include <glm/geometric.hpp>
#include <filesystem>

namespace Engine {

TextureBuffer::TextureBuffer(TextureBuffer &&rhs)
    : _id(std::exchange(rhs._id, 0)) {
}
TextureBuffer &TextureBuffer::operator=(TextureBuffer &&rhs) {
    assert(_id == 0);
    _id = std::exchange(rhs._id, 0);
    return *this;
}
TextureBuffer::~TextureBuffer() {
    Free();
}

void TextureBuffer::Init(const Texture &texture, bool generateMipmaps) {
    Init(texture.size, texture.data.data(), texture.channels, generateMipmaps);
}

void TextureBuffer::Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps) {
    assert(_id == 0);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4   ? GL_RGBA
                          : colorChannels == 3 ? GL_RGB
                          : colorChannels == 2 ? GL_RG
                                               : GL_RED;

    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_2D, _id);
    glTexImage2D(GL_TEXTURE_2D, 0, format, size.x, size.y, 0, format, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    if (generateMipmaps) {
        glGenerateMipmap(GL_TEXTURE_2D);
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void TextureBuffer::InitCubemap(const ivec2 &size, const void *data[TEXTURE_CUBEMAP_FACE_COUNT], uint8_t colorChannels, bool generateMipmaps) {
    assert(_id == 0);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4   ? GL_RGBA
                          : colorChannels == 3 ? GL_RGB
                          : colorChannels == 2 ? GL_RG
                                               : GL_RED;
    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_CUBE_MAP, _id);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0, format, size.x, size.y, 0, format, GL_UNSIGNED_BYTE, data[i]);
    }
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_CUBE_MAP, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    if (generateMipmaps) {
        glGenerateMipmap(GL_TEXTURE_CUBE_MAP);
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void TextureBuffer::Bind(uint8_t bindLocation, GLenum target) const {
    assert(_id != 0);
    assert(bindLocation <= (GL_TEXTURE31 - GL_TEXTURE0));
    glActiveTexture(GL_TEXTURE0 + bindLocation);
    glBindTexture(target, _id);
}

void TextureBuffer::Free() {
    if (_id == 0)
        return;
    glDeleteTextures(1, &_id);
    _id = 0;
}

TextureBuffer TextureBuffer::CreateColorTextureBuffer(const Color32 &color) {
    TextureBuffer tb;
    tb.Init({1, 1}, (void *)&color, 4, false);
    return tb;
}
} // namespace Engine