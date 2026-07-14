#include "texture_buffer.hpp"
#include "engine/core/debug.hpp"
#include <glad/gl.h>

namespace Engine {

TextureBuffer::~TextureBuffer() {
    Free();
}

void TextureBuffer::Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps) {
    assert(_id == 0);
    assert(colorChannels > 0 && colorChannels <= 4);
    const GLuint format = colorChannels == 4   ? GL_RGBA
                          : colorChannels == 3 ? GL_RGB
                          : colorChannels == 2 ? GL_RG
                                               : GL_R;
    const GLuint internalFormat = colorChannels == 4   ? GL_RGBA8
                                  : colorChannels == 3 ? GL_RGB8
                                  : colorChannels == 2 ? GL_RG8
                                                       : GL_R8;

    glPixelStorei(GL_UNPACK_ALIGNMENT, colorChannels);
    glGenTextures(1, &_id);
    // glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, size.x, size.y, 0, format, GL_UNSIGNED_BYTE, data);

    if (generateMipmaps) {
        // const int mipmapLevels = log2(glm::max(size.x, size.y));
        // glTexStorage2D(GL_TEXTURE_2D, mipmapLevels, internalFormat, size.x, size.y);
        // glTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, size.x, size.y, format, GL_UNSIGNED_BYTE, data);
        // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAX_LEVEL, mipmapLevels);
        glGenerateMipmap(GL_TEXTURE_2D);
    }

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
    tb.Init({1, 1}, (void *)&color, 4, false);
    return tb;
}
TextureBuffer TextureBuffer::CreateCheckerPattern(const ivec2 &size) {
    using TYPE = uint8_t;
    const uint8_t colorByteSize = sizeof(TYPE); /* RGBA -> MUST BE 4-byte aligned */
    assert(colorByteSize > 0);
    assert(colorByteSize <= 4);
    const uint8_t colors[] = {
        0x00 /*black*/, 0xff /*white*/
    };
    const uint8_t colorCount = sizeof(colors) / sizeof(uint8_t);
    assert(size.x >= colorCount);
    assert(size.y >= colorCount);
    const uint16_t widthBytes = size.x * colorByteSize;
    const uint8_t colorQuadByteWidth = widthBytes / colorCount;
    const uint8_t colorQuadByteHeight = size.y / colorCount;
    // allocate mem
    std::vector<uint8_t> data(size.y * widthBytes, 0);

    for (uint16_t y = 0; y < size.y; ++y) {
        for (uint16_t colorChunk = 0; colorChunk < colorCount; ++colorChunk) {
            const uint32_t idx = (size.x - y - 1) * widthBytes + colorChunk * colorQuadByteWidth;
            const uint8_t color_idx = (colorChunk + (y / colorQuadByteHeight)) % colorCount;
            const uint8_t &c = colors[color_idx];
            for (uint32_t currPixIdx = 0; currPixIdx < colorQuadByteWidth; currPixIdx += colorByteSize) {
                TYPE color_int = c;
                for (int i = 1; i < widthBytes; ++i)
                    color_int |= c << 8;
                std::memcpy(data.data() + idx + currPixIdx, &color_int, colorByteSize * sizeof(uint8_t));
            }
        }
    }
#if 0
    const char * path = "checkers.png";
std::ofstream outputFile(path, std::ios::trunc | std::ios::out);
    if (!outputFile.is_open()) {
        debug.error("[%s] path: '%s' - FAIL", __FUNCTION__, path);
    }
    std::string buffer(size.x * size.y * 4, 0);

    uint8_t tga_header[18] = {0};
    // Data code type -- 2 - uncompressed RGB image.
    tga_header[2] = 2;
    // Image width - low byte
    tga_header[12] = size.x & 0xFF;
    // Image width - high byte
    tga_header[13] = (size.x >> 8) & 0xFF;
    // Image height - low byte
    tga_header[14] = size.y & 0xFF;
    // Image height - high byte
    tga_header[15] = (size.y >> 8) & 0xFF;
    // Color bit depth
    tga_header[16] = 24;

    outputFile << tga_header;
    outputFile << buffer;

    outputFile.close();
#endif
    TextureBuffer tb;
    tb.Init(size, data.data(), colorByteSize);
    return tb;
}
} // namespace Engine