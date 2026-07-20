#ifndef TEXTURE_BUFFER_HPP
#define TEXTURE_BUFFER_HPP

#include "engine/math/types.hpp"

#include <vector>

namespace Engine {

struct Color32;
struct Texture;

struct TextureBuffer {
private:
    unsigned int _id = 0;

public:
    TextureBuffer() = default;
    TextureBuffer(const TextureBuffer &) = delete;
    TextureBuffer(TextureBuffer &&rhs);
    TextureBuffer &operator=(TextureBuffer &&rhs);
    ~TextureBuffer();

    void Init(const Texture& texture, bool generateMipmaps = true);
    void Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps = true);
    void Load(const char* path);
    void Bind(uint8_t bindLocation) const;
    void Free();

    static TextureBuffer CreateColorTextureBuffer(const Color32 &color);
    static TextureBuffer CreateCheckerPattern(const ivec2 &size, uint8_t channels);
};
} // namespace Engine

#endif