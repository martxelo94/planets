#include "texture_buffer.hpp"
#include "engine/core/debug.hpp"
#include <cstddef>
#include <glad/gl.h>
#include <png.h>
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

    // glPixelStorei(GL_UNPACK_ALIGNMENT, colorChannels);
    glGenTextures(1, &_id);
    // glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D, _id);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_LINEAR_MIPMAP_LINEAR : GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, generateMipmaps ? GL_NEAREST_MIPMAP_NEAREST : GL_NEAREST);
    // glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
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
void TextureBuffer::Load(const char *path) {
    std::filesystem::path fPath = path;
    assert(fPath.has_extension());
    assert(fPath.extension().compare(".png") == 0);
    png_image image;
    memset(&image, 0, sizeof(image));
    image.version = PNG_IMAGE_VERSION;
    if (png_image_begin_read_from_file(&image, fPath.c_str()) == 0) {
        debug.error("[TextureBuffer::Load] image path not found: '%s'", fPath.c_str());
        return;
    }
    png_byte *buffer = NULL;
    image.format = PNG_FORMAT_RGBA;
    buffer = (png_byte *)malloc(PNG_IMAGE_SIZE(image));
    if (buffer == NULL) {
        png_image_free(&image);
        debug.error("[TextureBuffer::Load] Failed to allocate memory");
        return;
    }
    int result = png_image_finish_read(&image, NULL, buffer, 0, NULL);
    if (result != 0) {
        assert(image.opaque == NULL);
    } else {
        png_image_free(&image);
    }

    Init({image.width, image.height}, buffer, 4, true);

    free(buffer);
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
TextureBuffer TextureBuffer::CreateCheckerPattern(const ivec2 &size, uint8_t channels) {
    const uint8_t colorByteSize = channels; /* RGBA -> MUST BE 4-byte aligned */
    assert(colorByteSize > 0);
    assert(colorByteSize <= 4);
    const uint32_t colors[] = {
        0x00000000 /*black*/, 0xffffffff /*white*/
    };
    const uint8_t colorCount = sizeof(colors) / sizeof(uint32_t);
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
            const uint8_t colorIdx = (colorChunk + (y / colorQuadByteHeight)) % colorCount;
            const uint32_t c = colors[colorIdx];
            for (uint32_t currPixIdx = 0; currPixIdx < colorQuadByteWidth; currPixIdx += colorByteSize) {
                // uint32_t colorPixel = c;
                // for (int i = 1; i < widthBytes; ++i)
                //     colorPixel |= c << 8;
                std::memcpy(data.data() + idx + currPixIdx, &c, colorByteSize * sizeof(uint8_t));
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
TextureBuffer TextureBuffer::CreateNormalMapFromHeightMap(const ivec2 &size, const std::vector<uint8_t> &heightMap) {
    std::vector<vec3> normalMap;
    normalMap.resize(heightMap.size());
    const float scale = 1.0f;
    const mat3 sobelX{-1, 0, 1,
                -2, 0, 2,
                -1, 0, 1};
    const mat3 sobelY{-1, -2, -1,
                0, 0, 0,
                1, 2, 1};
    vec3 n;
    // sobel de los pixeles excepto los bordes
    for (int y = 1; y < size.y - 1; ++y) {
        const int yIdx0 = y * (size.x - 1);
        const int yIdx1 = y * size.x;
        const int yIdx2 = y * (size.x + 1);
        for (int x = 1; size.x - 1; ++x) {
            const glm::imat3x3 {
                yIdx0 + x - 1, yIdx0 + x, yIdx0 + x + 1,
                yIdx0 + x - 1, yIdx0 + x, yIdx0 + x + 1,
                yIdx0 + x - 1, yIdx0 + x, yIdx0 + x + 1,
            };
n.x = scale * -()
        }
    }
}
} // namespace Engine