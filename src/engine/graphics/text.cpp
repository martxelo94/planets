#include <string>
#include <vector>
// #include <glad/gl.h>

#include "text.hpp"
#include "color.hpp"
#include "core/json_utility.hpp"
#include "math/types.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "mesh_2d.hpp"
#include "utility.hpp"
#include "core/window.hpp"
#include "core/file_system.hpp"
#include "defines.hpp"
#include "core/time.hpp"

#define JSON_PATH "json/singleton/text.json"

namespace Engine {

Text text;

Text::TextElement::TextElement(const std::string &str, const vec2 &pos, Color32 color, float fontSize)
    : str(str)
    , pos(pos)
    , color(color)
    , fontSize(fontSize) {}

void Text::Init() {

    FromFile(ResourcesPath(JSON_PATH).c_str());

    Shader shaders[2];
    shaders[0].Compile(ResourcesPath(_vertexShaderPath).c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath(_fragmentShaderPath).c_str(), GL_FRAGMENT_SHADER);
    if (_shader.program.Compile(shaders, 2)) {
        _shader.colorLoc = _shader.program.GetUniformLocation(UNIFORM_COLOR);
        _shader.projectionLoc = _shader.program.GetUniformLocation(UNIFORM_PROJECTION);
        // _shader.transformsLoc = _shader.program.GetUniformLocation("transforms");
        _shader.glyphIndicesLoc = _shader.program.GetUniformLocation("glyphIndices");
        assert(_shader.program.Validate());
    }
    shaders[0].Free();
    shaders[1].Free();

    // Mesh with only positions
    Mesh2D quadMesh = Mesh2D::Quad({0.5f, 0.5f}, 1.0f, 1.0f);
    quadMesh.boneIndices.clear();
    quadMesh.boneWeights.clear();
    quadMesh.colors.clear();
    quadMesh.uvs.clear();
    _quad.Init(quadMesh);
    glGenBuffers(1, &_matrixArrayBuffer);
    glBindBuffer(GL_ARRAY_BUFFER, _matrixArrayBuffer);
    glBufferData(GL_ARRAY_BUFFER, TEXT_RENDER_BUFFER_SIZE * sizeof(mat4), NULL, GL_DYNAMIC_DRAW);
    _quad.Bind();
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(vec4), (void *)0);
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(vec4), (void *)(1 * sizeof(vec4)));
    glEnableVertexAttribArray(3);
    glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(vec4), (void *)(2 * sizeof(vec4)));
    glEnableVertexAttribArray(4);
    glVertexAttribPointer(4, 4, GL_FLOAT, GL_FALSE, 4 * sizeof(vec4), (void *)(3 * sizeof(vec4)));

    glVertexAttribDivisor(1, 1);
    glVertexAttribDivisor(2, 1);
    glVertexAttribDivisor(3, 1);
    glVertexAttribDivisor(4, 1);

    // _font.Init("fonts/Hack-Regular.ttf", 48);
    _font.Init();
}

void Text::Free() {
    glDeleteBuffers(1, &_matrixArrayBuffer);
    _font.Free();
    _shader.program.Free();
    _quad.Free();

    ToFile(ResourcesPath(JSON_PATH).c_str());
}

// TUTORIAL: https://www.youtube.com/watch?v=S0PyZKX4lyI
void Text::Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color) {
    _drawCalls.emplace_back(str, pos, color, fontSize);
}
void Text::DrawFPS(const vec2 &pos, float fontSize) {
    const std::string fps = std::to_string((int)time.frameRate);
    const float t = time.frameRate / time.targetFrameRate;
    const Color32 color = glm::mix((glm::vec<4, uint8_t>)Color32::red, (glm::vec<4, uint8_t>)Color32::green, t);
    Draw(fps, pos, fontSize, color);
}
void Text::DrawFrame() {
    for (int i = 0; i < _drawCalls.size(); ++i) {
        DrawTextElement(_drawCalls[i]);
    }
    _drawCalls.clear();
}
void Text::DrawTextElement(const TextElement &textElement) {
    glDisable(GL_DEPTH_TEST);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_BLEND);
    int segments = textElement.str.length() / TEXT_RENDER_BUFFER_SIZE;
    int hondarra = textElement.str.length() % TEXT_RENDER_BUFFER_SIZE;
    int start = 0;

    vec2 p = textElement.pos;
    for (int i = 0; i < segments; ++i) {
        p = DrawSegment(textElement.str, start, start + TEXT_RENDER_BUFFER_SIZE, p, textElement.fontSize, textElement.color);
        start += TEXT_RENDER_BUFFER_SIZE;
    }
    DrawSegment(textElement.str, start, start + hondarra, p, textElement.fontSize, textElement.color);
    glEnable(GL_DEPTH_TEST);
}
vec2 Text::DrawSegment(const std::string &str, int strStart, int strEnd, const vec2 &pos, float fontSize, Color32 color) {
    mat4 transforms[TEXT_RENDER_BUFFER_SIZE];
    vec2 p = pos;
    int workingIndex = 0;
    const float fontPixelSize = _font.GetPixelSize();
    const float invFontPixelSize = 1.0f / fontPixelSize;
    const float size = fontSize * invFontPixelSize;
    const vec3 scale = vec3{vec2{fontSize}, 0.0f};
    const float lineHeight = _font.GetMaxGlyphHeight() * size;
    for (std::string::const_iterator it = str.cbegin() + strStart; it != str.cbegin() + strEnd; ++it) {
        const uint8_t c = *it;
        if (c == '\n') {
            p.y -= lineHeight;
            p.x = pos.x;
            continue;
        }
        if (c < ASCII_MIN_PRINTABLE_CHAR)
            continue;
        if (c > ASCII_MAX_PRINTABLE_CHAR)
            continue;

        const TextFont::Glyph &glyph = _font.GetGlyph(c);
        const vec3 position = {p.x + glyph.offset.x * size,
                               p.y + glyph.offset.y * size - fontSize - lineHeight,
                               0.0f};
        p.x += glyph.advance * size;
        if (c == ' ') {
            continue;
        }
        // const vec3 scale = vec3{vec2{glyph.size} * fontSize, 0.0f};
        transforms[workingIndex] = glm::translate(position) * glm::scale(scale);

        _glyphIndexBuffer[workingIndex] = TextFont::GetGlyphIndex(c);
        workingIndex++;
    }
    _shader.program.Use();
    _font.Bind(0);
    _quad.Bind();
    color.SetUniformRGBA(_shader.colorLoc);
    // SetUniform(_shader.transformsLoc, transforms, workingIndex);
    mat4 projection = window.Projection();
    SetUniform(_shader.projectionLoc, projection);
    SetUniform(_shader.glyphIndicesLoc, (const int *)_glyphIndexBuffer, workingIndex);
    glBindBuffer(GL_ARRAY_BUFFER, _matrixArrayBuffer);
    glBufferSubData(GL_ARRAY_BUFFER, 0, workingIndex * sizeof(mat4), transforms);
    _quad.DrawInstanced(workingIndex);
    return p;
}

bool Text::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_font)] = JsonUtility::ToJson(_font);
    jsonObject[VAR_NAME(_vertexShaderPath)] = JsonUtility::ToJson(_vertexShaderPath);
    jsonObject[VAR_NAME(_fragmentShaderPath)] = JsonUtility::ToJson(_fragmentShaderPath);
    return JsonUtility::ToFile(path, jsonObject);
}
bool Text::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(_font)], _font);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_vertexShaderPath)], _vertexShaderPath);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_fragmentShaderPath)], _fragmentShaderPath);
    return true;
}
} // namespace Engine