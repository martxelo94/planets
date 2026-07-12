#ifndef TEXT_HPP
#define TEXT_HPP

#include "engine/math/types.hpp"
#include "shader_program.hpp"
#include "mesh_buffer.hpp"
#include "text_font.hpp"
#include "engine/core/json_utility.hpp"
#include <cstdint>
#include <string>

#define TEXT_RENDER_BUFFER_SIZE 512

namespace Engine {
struct Color32;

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

public:
    void Init();
    void Free();
    void Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color);

    // Utility functions
    void DrawFPS(const vec2& pos, float fontSize);

private:
    vec2 DrawSegment(const std::string &str, int strStart, int strEnd, const vec2 &pos, float fontSize, Color32 color);

public:
    JSON_FILE_IO_DECL(Text)
};
extern Text text;
} // namespace Engine

#endif