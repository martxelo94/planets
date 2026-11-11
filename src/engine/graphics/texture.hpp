#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include "graphics/texture_buffer.hpp"
#include "math/types.hpp"
#include <vector>

namespace Engine {
struct Color32;
struct ColorGradient;

struct Texture {
    std::vector<uint8_t> data;
    ivec2 size{};
    uint8_t channels = 0;

    // Texture() = default;
    // Texture(const Texture &) = delete;
    // Texture(const Texture &) = default;
    // Texture(Texture &&rhs);
    // Texture& operator=(Texture&& rhs);

    void Free();

    inline bool IsValid() const { return !data.empty(); }
    static Texture CreateColorPixel(const Color32 &color);
    static Texture CreateCheckerPattern(const ivec2 &size, const ivec2 &gridSize, uint8_t channels);
    static void SetCheckerPattern(uint8_t *dest, const ivec2 &size, const ivec2 &gridSize, uint8_t channels);
    static void UnsignedIntegerToFloat(const uint8_t *source, float *dest, const ivec2 &size, uint8_t channels);
    static void FloatToUnsignedInteger(const float *source, uint8_t *dest, const ivec2 &size, uint8_t channels);
    static void HeightMapToNormalMap(const float *source, u8vec3 *dest, const ivec2 &size, float scale = 1.0f);
    static void HeightToNormalCubemap(const float *source[TEXTURE_CUBEMAP_FACE_COUNT], u8vec3 *dest[TEXTURE_CUBEMAP_FACE_COUNT], int size, float scale = 1.0f);
    static void HeightMapToGradientColors(const float *source, Color32 *dest, const ivec2 &size, const ColorGradient &gradient);
    static void ColorGradientArray(Color32 *dest, const size_t size, const ColorGradient &gradient);
    static Texture CreateFromColorGradient(const size_t size, const ColorGradient& gradient);

    static bool ToFile(const char *path, const Color32 *source, const ivec2 &size);

    bool FromFile(const char *path);

private:
    bool LoadFilePng(const char *path);
    bool LoadFileJpeg(const char *path);
    bool LoadFileTiff(const char *path);
};
} // namespace Engine

#endif