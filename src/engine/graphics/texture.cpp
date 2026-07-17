#include "texture.hpp"
#include "color.hpp"
#include "color_gradient.hpp"
#include "engine/core/debug.hpp"

#include <fstream>

namespace Engine {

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
            n.x = scale * -((px[2] - px[0]) +
                            2 * (px[5] - px[3]) +
                            (px[8] - px[6]));
            n.y = scale * -(px[6] - px[0]) +
                  2 * (px[7] - px[1]) +
                  (px[8] - px[2]);
            n.z = 1.0f;
            n = glm::normalize(n);
            dest[yIdx1 + x] = n * 255.0f;
        }
    }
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
} // namespace Engine