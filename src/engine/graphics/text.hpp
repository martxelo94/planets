#ifndef TEXT_HPP
#define TEXT_HPP

#include "engine/math/types.hpp"
#include <cstdint>
#include <string>

#define ASCII_MIN_PRINTABLE_CHAR   32
#define ASCII_MAX_PRINTABLE_CHAR   127
#define ASCII_PRINTABLE_CHAR_COUNT ASCII_MAX_PRINTABLE_CHAR - ASCII_MIN_PRINTABLE_CHAR

namespace Engine {
class Text {
    struct Glyph {
        vec2 offset, advance;
        ivec2 textureCoords, size;
    };
    long _fontHeight = 0;
    float _fontSize = 0;
    Glyph _glyphs[ASCII_PRINTABLE_CHAR_COUNT];
    // gl buffers
    unsigned int fontAtlasId = 0;

public:
    void Init();
    void Free();
    bool LoadFont(char *filePath, uint16_t fontSize);
    void Draw(const std::string& str, const vec2& pos) const;
};
} // namespace Engine

#endif