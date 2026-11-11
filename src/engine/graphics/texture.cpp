#include "texture.hpp"
#include "color.hpp"
#include "color_gradient.hpp"
#include "core/debug.hpp"
#include "graphics/texture_buffer.hpp"

#include <cstring>
#include <limits>
#include <png.h>
#include <jpeglib.h>
#include <tiffio.h>

#include <ios>
#include <fstream>
#include <filesystem>
#include <vector>

namespace Engine {

#pragma region CONSTRUCTION

// Texture::Texture(Texture &&rhs)
//     : data(std::move(rhs.data))
//     , size(std::exchange(rhs.size, {}))
//     , channels(std::exchange(rhs.channels, 0)) {}
// Texture& Texture::operator=(Texture&& rhs){
//     data = std::move(rhs.data);
//     size = std::exchange(rhs.size, 0);
//     channels = std::exchange(rhs.channels, 0);
//     return *this;
// }

void Texture::Free() {
    data.clear();
}

#pragma endregion

#pragma region PATTERN

Texture Texture::CreateColorPixel(const Color32 &color) {
    Texture texture;
    texture.channels = 4;
    texture.size = {1, 1};
    texture.data.resize(4);
    std::memcpy(texture.data.data(), &color, 4);
    return texture;
}
Texture Texture::CreateCheckerPattern(const ivec2 &size, const ivec2 &gridSize, uint8_t channels) {
    const uint16_t widthBytes = size.x * channels;
    Texture texture;
    texture.channels = channels;
    texture.size = size;
    texture.data.resize(size.y * widthBytes, 0);
    SetCheckerPattern(texture.data.data(), size, gridSize, channels);
    return texture;
}
void Texture::SetCheckerPattern(uint8_t *dest, const ivec2 &size, const ivec2 &gridSize, uint8_t channels) {
    assert(channels > 0);
    assert(channels <= 4);

    const uint32_t colors[] = {
        0x00000000 /*black*/, 0xffffffff /*white*/
    };
    const uint8_t colorCount = sizeof(colors) / sizeof(uint32_t);
    const uint16_t widthBytes = size.x * channels;

    const ivec2 chunkSize = {size.x / gridSize.x, size.y / gridSize.y};

    for (uint16_t y = 0; y < size.y; ++y) {
        const uint16_t yChunk = (float(y) / size.y) * gridSize.y;

        for (uint16_t x = 0; x < size.x; x += chunkSize.x) {
            const uint16_t xChunk = (float(x) / size.x) * gridSize.x;
            const uint16_t colorIdx = (xChunk + yChunk) % colorCount;
            const uint32_t idx = y * widthBytes + x * channels;
            std::memset(dest + idx, colors[colorIdx], chunkSize.x * channels);
        }
    }
}
#pragma endregion

#pragma region FORMAT CONVERSION

void Texture::UnsignedIntegerToFloat(const uint8_t *source, float *dest, const ivec2 &size, uint8_t channels) {
    const uint32_t widthBytes = size.x * channels;
    const float invDiv = 1.0f / std::numeric_limits<uint8_t>::max();
    for (int y = 0; y < size.y; ++y) {
        const uint32_t rowIdx = y * widthBytes;
        for (int x = 0; x < widthBytes; ++x) {
            const uint32_t idx = rowIdx + x;
            dest[idx] = float(source[idx]) * invDiv;
        }
    }
}
void Texture::FloatToUnsignedInteger(const float *source, uint8_t *dest, const ivec2 &size, uint8_t channels) {
    const uint32_t widthBytes = size.x * channels;
    const float mul = std::numeric_limits<uint8_t>::max();
    for (int y = 0; y < size.y; ++y) {
        const uint32_t rowIdx = y * widthBytes;
        for (int x = 0; x < widthBytes; ++x) {
            const uint32_t idx = rowIdx + x;
            dest[idx] = (uint8_t)std::clamp(source[idx] * mul, (float)std::numeric_limits<uint8_t>::min(), (float)std::numeric_limits<uint8_t>::max());
        }
    }
}
#pragma endregion

#pragma region HEIGHT MAP
namespace {
static vec3 HeightNormalKernel(const float kernel[9], float scale) {
    return {
        scale * -((kernel[2] - kernel[0]) +
                  2 * (kernel[5] - kernel[3]) +
                  (kernel[8] - kernel[6])),
        scale * -(kernel[6] - kernel[0]) +
            2 * (kernel[7] - kernel[1]) +
            (kernel[8] - kernel[2]),
        1.0f};
}
} // namespace
void Texture::HeightMapToNormalMap(const float *source, u8vec3 *dest, const ivec2 &size, float scale) {
    vec3 n{};
    for (int y = 0; y < size.y; ++y) {
        const int yPrev = glm::max(y - 1, 0);
        const int yNext = glm::min(y + 1, size.y - 1);
        const int yIdx0 = yPrev * size.x;
        const int yIdx1 = y * size.x;
        const int yIdx2 = yNext * size.x;
        for (int x = 0; x < size.x; ++x) {
            const int xPrev = glm::max(x - 1, 0);
            const int xNext = glm::min(x + 1, size.x - 1);
            const float px[9] = {
                source[yIdx0 + xPrev], source[yIdx0 + x], source[yIdx0 + xNext],
                source[yIdx1 + xPrev], source[yIdx1 + x], source[yIdx1 + xNext],
                source[yIdx2 + xPrev], source[yIdx2 + x], source[yIdx2 + xNext]};
            n = HeightNormalKernel(px, scale);
            n = glm::normalize(n);
            dest[yIdx1 + x] = n * 255.0f;
        }
    }
}
void Texture::HeightToNormalCubemap(const float *source[TEXTURE_CUBEMAP_FACE_COUNT], u8vec3 *dest[TEXTURE_CUBEMAP_FACE_COUNT], int size, float scale) {
    for (int i = 0; i < TEXTURE_CUBEMAP_FACE_COUNT; ++i)
        HeightMapToNormalMap(source[i], dest[i], {size, size}, scale);
    // TODO: corregir las aristas
}
void Texture::HeightMapToGradientColors(const float *source, Color32 *dest, const ivec2 &size, const ColorGradient &gradient) {
    for (int y = 0; y < size.y; ++y) {
        const int yIdx = y * size.x;
        for (int x = 0; x < size.x; ++x) {
            const int idx = yIdx + x;
            dest[idx] = gradient.Get(source[idx]);
        }
    }
}
#pragma endregion

#pragma region GRADIENT
void Texture::ColorGradientArray(Color32 *dest, const size_t size, const ColorGradient &gradient) {
    const float offset = 0.5f / size;
    for (int i = 0; i < size; ++i) {
        const float t = float(i) / size + offset;
        dest[i] = gradient.Get(t);
    }
}
Texture Texture::CreateFromColorGradient(const size_t size, const ColorGradient &gradient) {
    Texture texture;
    texture.channels = ColorGradient::ColorType::vec::length();
    texture.size = {size, 1};
    texture.data.resize(size * texture.channels);
    ColorGradientArray(reinterpret_cast<Color32 *>(texture.data.data()), size, gradient);
    return texture;
}
#pragma endregion

#pragma region FILE

bool Texture::ToFile(const char *path, const Color32 *source, const ivec2 &size) {
    std::ofstream outputFile(path, std::ios::trunc | std::ios::out);
    if (!outputFile.is_open()) {
        debug.error("[%s] path: '%s' - FAIL", __FUNCTION__, path);
        return false;
    }
    const size_t byteSize = size.x * size.y * 4;
    std::string buffer(byteSize, 0);
    std::memcpy(buffer.data(), source, byteSize);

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
    return true;
}

bool Texture::FromFile(const char *path) {
    std::filesystem::path fPath = path;
    assert(fPath.has_extension());
    const std::string extension(fPath.extension().u8string());
    if (extension.compare(".png") == 0) {
        return LoadFilePng(path);
    } else if (extension.compare(".jpg") == 0) {
        return LoadFileJpeg(path);
    } else if (extension.compare(".tiff") == 0) {
        return LoadFileTiff(path);
    }
    debug.error("[Texture::FromFile] Unkown file extension '%s'", extension.c_str());
    return false;
}

bool Texture::LoadFilePng(const char *path) {
    png_image image;
    memset(&image, 0, sizeof(image));
    image.version = PNG_IMAGE_VERSION;
    if (png_image_begin_read_from_file(&image, path) == 0) {
        debug.error("[Texture::LoadFilePng] image path not found: '%s'", path);
        return false;
    }
    size = {image.width, image.height};
    channels = 4;
    data.resize(size.x * size.y * channels, 0);

    image.format = PNG_FORMAT_RGBA;
    int result = png_image_finish_read(&image, NULL, data.data(), 0, NULL);
    if (result != 0) {
        assert(image.opaque == NULL);
    } else {
        png_image_free(&image);
    }
    return true;
}

bool Texture::LoadFileJpeg(const char *path) {
    // https://www.tspi.at/2020/03/20/libjpegexample.html#gsc.tab=0

    FILE *fHandle;
    fHandle = fopen(path, "rb");
    if (fHandle == NULL) {
        debug.error("[Texture::LoadFileJpeg] Couldn't open file '%s'", path);
        return false;
    }
    struct jpeg_decompress_struct info;
    struct jpeg_error_mgr err;
    info.err = jpeg_std_error(&err);
    jpeg_create_decompress(&info);

    jpeg_stdio_src(&info, fHandle);
    jpeg_read_header(&info, TRUE);

    jpeg_start_decompress(&info);

    size = {info.output_width, info.output_height};
    channels = 3;
    data.resize(size.x * size.y * channels, 0);

    uint8_t *lpRowBuffer[1];
    while (info.output_scanline < info.output_height) {
        lpRowBuffer[0] = data.data() + channels * size.x * info.output_scanline;
        jpeg_read_scanlines(&info, lpRowBuffer, 1);
    }
    jpeg_finish_decompress(&info);
    jpeg_destroy_decompress(&info);
    fclose(fHandle);

    return true;
}
bool Texture::LoadFileTiff(const char *path) {
    TIFF *tif = TIFFOpen(path, "r");
    if (tif) {
        TIFFGetField(tif, TIFFTAG_IMAGEWIDTH, &size.x);
        TIFFGetField(tif, TIFFTAG_IMAGELENGTH, &size.y);
        TIFFGetField(tif, TIFFTAG_SAMPLESPERPIXEL, &channels);

        data.resize(size.x * size.y * channels);
        uint32_t row;
        for (row = 0; row < size.y; row++)
            TIFFReadScanline(tif, data.data(), row);

        TIFFClose(tif);
        return true;
    }
    debug.error("[Texture::LoadFileTiff] Couldn't open file '%s'", path);
    return false;
}
#pragma endregion
} // namespace Engine