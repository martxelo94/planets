#ifndef TEXT_HPP
#define TEXT_HPP

#include "engine/math/types.hpp"
#include "shader_program.hpp"
#include "engine/core/json_utility.hpp"
#include <cstdint>
#include <string>

#define ASCII_MIN_PRINTABLE_CHAR   32
#define ASCII_MAX_PRINTABLE_CHAR   127
#define ASCII_PRINTABLE_CHAR_COUNT ASCII_MAX_PRINTABLE_CHAR - ASCII_MIN_PRINTABLE_CHAR

namespace Engine {
struct Color32;

class Text {
    struct Glyph {
        vec2 offset, advance;
        ivec2 textureCoords, size;
    };
    Glyph _glyphs[ASCII_PRINTABLE_CHAR_COUNT];

    long _fontHeight = 0;
    // gl buffers
    unsigned int fontAtlasId = 0;
    ShaderProgram _shaderProgram;
    
    std::string _vertexShaderPath, _fragmentShaderPath;

public:
    void Init();
    void Free();
    bool LoadFont(char *filePath, uint16_t fontSize);
    void Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color) const;

    JSON_FILE_IO_DECL(Text)
};
extern Text text;
} // namespace Engine

#endif