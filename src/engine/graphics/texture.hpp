#ifndef TEXTURE_HPP
#define TEXTURE_HPP

#include "engine/math/types.hpp"

namespace Engine {
struct Color32;
struct ColorGradient;

struct Texture {

    static void HeightMapToNormalMap(const float *source, u8vec3 *dest, const ivec2 &size, float scale = 1.0f);
    static void HeightMapToGradientColors(const float *source, Color32* dest, const ivec2& size, const ColorGradient& gradient);
    static bool ToFile(const char* path, const Color32* source, const ivec2& size);
};
} // namespace Engine

#endif