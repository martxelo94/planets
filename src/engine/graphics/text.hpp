#ifndef TEXT_HPP
#define TEXT_HPP

#include "engine/math/types.hpp"
#include "shader_program.hpp"
#include "texture_buffer.hpp"
#include "engine/core/json_utility.hpp"
#include <cstdint>
#include <string>

#define ASCII_MIN_PRINTABLE_CHAR   32
#define ASCII_MAX_PRINTABLE_CHAR   127
#define ASCII_PRINTABLE_CHAR_COUNT ASCII_MAX_PRINTABLE_CHAR - ASCII_MIN_PRINTABLE_CHAR
#define TEXT_RENDER_BUFFER_SIZE 512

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
    TextureBuffer _fontTexture;
    unsigned int _glyphBufferId = 0;
    unsigned int _characterBufferId = 0;
    ShaderProgram _shaderProgram;
    int _colorLoc = 0;
    uint8_t _characterBuffer[TEXT_RENDER_BUFFER_SIZE];
    // int _charactersLoc[TEXT_RENDER_BUFFER_SIZE];
    
    float _fontSize = 0;
    std::string _vertexShaderPath, _fragmentShaderPath;
    std::string _fontPath;

public:
    void Init();
    void Free();
    bool LoadFont(const char *filePath, uint16_t fontSize);
    void Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color);

    JSON_FILE_IO_DECL(Text)
};
extern Text text;
} // namespace Engine

#endif