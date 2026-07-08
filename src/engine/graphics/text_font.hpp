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
    Glyph glyphs[ASCII_PRINTABLE_CHAR_COUNT];
    long maxGlyphHeight = 0;
    unsigned int _texture = 0;
    // setteable
    ivec2 pixelSizes = {128,128};
    float size = 0;
    std::string path;

public:
    void Init(const char *relativePath, uint16_t fontSize);
    void Init();
    void Free();
    void Bind(uint8_t bindLocation) const;

    const ivec2& GetPixelSizes() const; 
    long GetMaxGlyphHeight() const;
    static int GetGlyphIndex(u_char character);
    const Glyph &GetGlyph(u_char character) const;

    JSON_PARSE_DECL(TextFont)
};
} // namespace Engine

#endif