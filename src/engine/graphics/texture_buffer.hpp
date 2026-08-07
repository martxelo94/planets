#ifndef TEXTURE_BUFFER_HPP
#define TEXTURE_BUFFER_HPP

#include "math/types.hpp"

#include <vector>

#define TEXTURE_CUBEMAP_FACE_COUNT 6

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

    void Init(const Texture &texture, bool generateMipmaps = true);
    void Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps = true);
    void InitCubemap(const ivec2 &size, const void *data[TEXTURE_CUBEMAP_FACE_COUNT], uint8_t colorChannels, bool generateMipmaps = true);
    void Bind(uint8_t bindLocation, GLenum target = GL_TEXTURE_2D) const;
    void Free();

    static TextureBuffer CreateColorTextureBuffer(const Color32 &color);
};
} // namespace Engine

#endif