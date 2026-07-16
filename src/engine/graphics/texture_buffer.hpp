#ifndef TEXTURE_BUFFER_HPP
#define TEXTURE_BUFFER_HPP

#include "engine/math/types.hpp"

#include <vector>

namespace Engine {

struct Color32;

struct TextureBuffer {
private:
    unsigned int _id = 0;

public:
    TextureBuffer() = default;
    TextureBuffer(const TextureBuffer &) = delete;
    TextureBuffer(TextureBuffer &&rhs);
    TextureBuffer &operator=(TextureBuffer &&rhs);
    ~TextureBuffer();

    void Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps = true);
    void Load(const char* path);
    void Bind(uint8_t bindLocation) const;
    void Free();

    static TextureBuffer CreateColorTextureBuffer(const Color32 &color);
    static TextureBuffer CreateCheckerPattern(const ivec2 &size, uint8_t channels);
    static TextureBuffer CreateNormalMapFromHeightMap(const ivec2 &size, const std::vector<uint8_t> &heightMap);
};
} // namespace Engine

#endif