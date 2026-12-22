#ifndef TEXT_HPP
#define TEXT_HPP

// #include "math/types.hpp"
#include "shader_program.hpp"
#include "mesh_buffer.hpp"
#include "color.hpp"
#include "text_font.hpp"
#include "core/json_utility.hpp"
#include <cstdint>
#include <string>

#define TEXT_RENDER_BUFFER_SIZE 512

namespace Engine {

class Text {
    TextFont _font;

    struct {
        ShaderProgram program;
        int colorLoc;
        int projectionLoc;
        // int transformsLoc;
        int glyphIndicesLoc;
    } _shader;
    uint32_t _glyphIndexBuffer[TEXT_RENDER_BUFFER_SIZE];
    MeshBuffer _quad;
    unsigned int _matrixArrayBuffer;
    // int _charactersLoc[TEXT_RENDER_BUFFER_SIZE];

    std::string _vertexShaderPath, _fragmentShaderPath;

    struct TextElement {
        const std::string str;
        const vec2 pos;
        const Color32 color;
        const float fontSize;
        TextElement(const std::string &str, const vec2 &pos, Color32 color, float fontSize);
    };
    std::vector<TextElement> _drawCalls;

public:
    void Init();
    void Free();
    void Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color);

    // Utility functions
    void DrawFPS(const vec2 &pos, float fontSize);

    void DrawFrame();

private:
    void DrawTextElement(const TextElement &textElement);
    vec2 DrawSegment(const std::string &str, int strStart, int strEnd, const vec2 &pos, float fontSize, Color32 color);

    JSON_PARSE_DECL
public:
    JSON_FILE_IO_DECL
};
extern Text text;
} // namespace Engine

#endif