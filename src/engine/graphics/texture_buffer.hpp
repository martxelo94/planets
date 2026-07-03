#ifndef TEXTURE_BUFFER_HPP
#define TEXTURE_BUFFER_HPP

#include "engine/math/types.hpp"
#include <glad/gl.h>

namespace Engine {

struct Color32;

struct TextureBuffer {
private:
    GLuint _id = 0;

public:
    void Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps = true);
    void Bind(uint8_t bindLocation) const;
    void Free();

    static TextureBuffer CreateColorTextureBuffer(const Color32 &color);
};
} // namespace Engine

#endif