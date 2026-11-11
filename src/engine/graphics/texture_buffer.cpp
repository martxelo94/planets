#include "texture_buffer.hpp"
#include "core/debug.hpp"
#include "color.hpp"
#include "texture.hpp"

#include <glm/geometric.hpp>
#include <imgui.h>

namespace Engine {

// TextureBuffer::TextureBuffer(TextureBuffer &&rhs)
//     : _id(std::exchange(rhs._id, 0)) {
// }
// TextureBuffer &TextureBuffer::operator=(TextureBuffer &&rhs) {
//     assert(_id == 0);
//     _id = std::exchange(rhs._id, 0);
//     return *this;
// }
// TextureBuffer::~TextureBuffer() {
//     assert(_id == 0);
// }

void TextureBuffer::Init(const Texture &texture, bool generateMipmaps) {
    Init(texture.size, texture.data.data(), texture.channels, generateMipmaps);
}

void TextureBuffer::Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps) {
    assert(0 == _id);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4   ? GL_RGBA
                          : colorChannels == 3 ? GL_RGB
                          : colorChannels == 2 ? GL_RG
                                               : GL_RED;
    _target = GL_TEXTURE_2D;
    glGenTextures(1, &_id);
    glBindTexture(_target, _id);
    glTexImage2D(_target, 0, format, size.x, size.y, 0, format, GL_UNSIGNED_BYTE, data);

    glTexParameteri(_target, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(_target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(_target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(_target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

    if (generateMipmaps) {
        glGenerateMipmap(_target);
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void TextureBuffer::InitCubemap(const ivec2 &size, const void *data[TEXTURE_CUBEMAP_FACE_COUNT], uint8_t colorChannels, bool generateMipmaps) {
    assert(0 == _id);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4   ? GL_RGBA
                          : colorChannels == 3 ? GL_RGB
                          : colorChannels == 2 ? GL_RG
                                               : GL_RED;
    _target = GL_TEXTURE_CUBE_MAP;
    glGenTextures(1, &_id);
    glBindTexture(_target, _id);
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i) {
        glTexImage2D(GL_TEXTURE_CUBE_MAP_POSITIVE_X + i, 0,
                     format, size.x, size.y, 0,
                     format, GL_UNSIGNED_BYTE, data[i]);
    }
    glTexParameteri(_target, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(_target, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(_target, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(_target, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glTexParameteri(_target, GL_TEXTURE_WRAP_R, GL_CLAMP_TO_EDGE);

    if (generateMipmaps) {
        glGenerateMipmap(_target);
    }
    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}
void TextureBuffer::InitCubemap(const std::array<Texture, TEXTURE_CUBEMAP_FACE_COUNT> &textures, bool generateMipmaps) {
    const void *skyboxTextureRawData[TEXTURE_CUBEMAP_FACE_COUNT];
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        skyboxTextureRawData[i] = textures[i].data.data();
    const ivec2 faceSize = textures[0].size;
    assert(faceSize.x >= 0 && faceSize.x <= GL_MAX_TEXTURE_SIZE);
    assert(faceSize.y >= 0 && faceSize.y <= GL_MAX_TEXTURE_SIZE);
    const uint8_t channels = textures[0].channels;
#if DEBUG_MODE
    for (int i = 1; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i) {
        assert(faceSize == textures[i].size);
        assert(channels == textures[i].channels);
    }
#endif
    InitCubemap(faceSize, skyboxTextureRawData, channels);
}
void TextureBuffer::Bind(uint8_t bindLocation) const {
    assert(0 != _id);
    assert(bindLocation <= (GL_TEXTURE31 - GL_TEXTURE0));
    glActiveTexture(GL_TEXTURE0 + bindLocation);
    glBindTexture(_target, _id);
}

void TextureBuffer::Free() {
    assert(0 != _id);

    glDeleteTextures(1, &_id);
    _id = 0;
}

TextureBuffer TextureBuffer::CreateColorTextureBuffer(const Color32 &color) {
    TextureBuffer tb;
    tb.Init({1, 1}, (void *)&color, 4, false);
    return tb;
}

#pragma region EDITOR

#if DEBUG_MODE
void TextureBuffer::EditorView(const ivec2 &size) const {
    ImGui::Image((ImTextureID)(intptr_t)_id, ImVec2(size.x, size.y));
}
#endif
#pragma endregion
} // namespace Engine