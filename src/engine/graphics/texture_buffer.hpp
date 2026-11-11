#ifndef TEXTURE_BUFFER_HPP
#define TEXTURE_BUFFER_HPP

#include "math/types.hpp"

#define TEXTURE_CUBEMAP_FACE_COUNT 6

namespace Engine {

struct Color32;
struct Texture;

struct TextureBuffer {
private:
    unsigned int _id = 0;
    GLenum _target = 0;

public:
    // TextureBuffer() = default;
    // TextureBuffer(const TextureBuffer &) = delete;
    // TextureBuffer(const TextureBuffer &) = default;
    // TextureBuffer(TextureBuffer &&rhs);
    // TextureBuffer &operator=(TextureBuffer &&rhs);
    // ~TextureBuffer();

    void Init(const Texture &texture, bool generateMipmaps = true);
    void Init(const ivec2 &size, const void *data, uint8_t colorChannels, bool generateMipmaps = true);
    void InitCubemap(const ivec2 &size, const void *data[TEXTURE_CUBEMAP_FACE_COUNT], uint8_t colorChannels, bool generateMipmaps = true);
    void InitCubemap(const std::array<Texture, TEXTURE_CUBEMAP_FACE_COUNT> &textures, bool generateMipmaps = true);
    void Bind(uint8_t bindLocation) const;
    void Free();
    inline bool IsValid() const { return 0 != _id; }

    static TextureBuffer CreateColorTextureBuffer(const Color32 &color);

#if DEBUG_MODE
    void EditorView(const ivec2 &size) const;
#endif
};
} // namespace Engine

#endif