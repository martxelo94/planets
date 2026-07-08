#ifndef TEXT_FONT_HPP
#define TEXT_FONT_HPP

#include "engine/math/types.hpp"
#include "engine/core/json_utility.hpp"
#include <sys/types.h>
#include <string>

#define ASCII_MIN_PRINTABLE_CHAR   32
#define ASCII_MAX_PRINTABLE_CHAR   127
#define ASCII_PRINTABLE_CHAR_COUNT ASCII_MAX_PRINTABLE_CHAR - ASCII_MIN_PRINTABLE_CHAR

namespace Engine {
struct TextFont {
    struct Glyph {
        vec2 offset;
        float advance;
    };
private:
    // generated data
    Glyph _glyphs[ASCII_PRINTABLE_CHAR_COUNT];
    long _maxGlyphHeight = 0;
    unsigned int _texture = 0;
    // setteable
    uint16_t _pixelSize = 128; // texture size
    std::string _path;

public:
    void Init(const char *relativePath, uint16_t pixelSize);
    void Init();
    void Free();
    void Bind(uint8_t bindLocation) const;

    float GetPixelSize() const; 
    long GetMaxGlyphHeight() const;
    static int GetGlyphIndex(u_char character);
    const Glyph &GetGlyph(u_char character) const;

    JSON_PARSE_DECL(TextFont)
};
} // namespace Engine

#endif