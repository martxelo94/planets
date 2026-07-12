#include "texture_buffer.hpp"
#include "engine/core/debug.hpp"
#include <glad/gl.h>

namespace Engine {

TextureBuffer::~TextureBuffer(){
    Free();
}

void TextureBuffer::Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps) {
    assert(_id == 0);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4 ? GL_RGBA : colorChannels == 3 ? GL_RGB
                                                     : colorChannels == 2   ? GL_RG
                                                                            : GL_R;
    const GLuint internalFormat = colorChannels == 4 ? GL_RGBA8 : colorChannels == 3 ? GL_RGB8
                                                              : colorChannels == 2   ? GL_RG8
                                                                                     : GL_R8;
    glGenTextures(1, &_id);
    glBindTexture(GL_TEXTURE_2D, _id);

    if (generateMipmaps) {
        const int mipmapLevels = log2(glm::max(size.x, size.y));
        glTexStorage2D(GL_TEXTURE_2D, mipmapLevels, internalFormat, size.x, size.y);
        glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.x, size.y, format, GL_UNSIGNED_BYTE, data);
        glGenerateMipmap(GL_TEXTURE_2D);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, mipmapLevels);
    } else
        glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, size.x, size.y, 0, format, GL_UNSIGNED_BYTE, data);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void TextureBuffer::Bind(uint8_t bindLocation) const {
    assert(_id != 0);
    assert(bindLocation <= (GL_TEXTURE31 - GL_TEXTURE0));
    glActiveTexture(GL_TEXTURE0 + bindLocation);
    glBindTexture(GL_TEXTURE_2D, _id);
}

void TextureBuffer::Free() {
    if (_id == 0)
        return;
    glDeleteTextures(1, &_id);
    _id = 0;
}

TextureBuffer TextureBuffer::CreateColorTextureBuffer(const Color32 &color) {
    TextureBuffer tb;
    tb.Init({1, 1}, (void *)&color, 3, false);
    return tb;
}
} // namespace Engine