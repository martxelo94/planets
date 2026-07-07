#include <vector>

#include "text.hpp"
#include "color.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/math/types.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "mesh_2d.hpp"
#include "utility.hpp"
#include "engine/core/debug.hpp"
#include "engine/defines.hpp"

#define JSON_PATH "json/singleton/text.json"

namespace Engine {

Text text;

void Text::Init() {

    FromFile(ResourcesPath(JSON_PATH).c_str());

    Shader shaders[2];
    shaders[0].Compile(ResourcesPath(_vertexShaderPath).c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(ResourcesPath(_fragmentShaderPath).c_str(), GL_FRAGMENT_SHADER);
    if (_shader.program.Compile(shaders, 2)) {
        _shader.colorLoc = _shader.program.GetUniformLocation(UNIFORM_COLOR);
        _shader.projectionLoc = _shader.program.GetUniformLocation("projection");
        _shader.transformsLoc = _shader.program.GetUniformLocation("transforms");
        _shader.glyphIndicesLoc = _shader.program.GetUniformLocation("glyphIndices");
    }
    shaders[0].Free();
    shaders[1].Free();

    // Mesh with only positions
    Mesh2D quadMesh = Mesh2D::Quad({0.5f, 0.5f}, 1.0f, 1.0f);
    quadMesh.boneIndices.clear();
    quadMesh.boneWeights.clear();
    quadMesh.indices.clear();
    quadMesh.colors.clear();
    quadMesh.uvs.clear();
    _quad = MeshBuffer(quadMesh);

    _font.Init("fonts/Hack-Regular.ttf", 48);
}

void Text::Free() {
    _font.Free();
    _shader.program.Free();
    _quad.Free();

    ToFile(ResourcesPath(JSON_PATH).c_str());
}

// TUTORIAL: https://www.youtube.com/watch?v=S0PyZKX4lyI
void Text::Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color) {
    if (str.empty())
        return;

    mat4 transforms[TEXT_RENDER_BUFFER_SIZE];
    vec2 p = pos;
    int workingIndex = 0;
    for (std::string::const_iterator it = str.cbegin(); it != str.cend(); ++it) {
        const uint8_t c = *it;
        if (c < ASCII_MIN_PRINTABLE_CHAR)
            continue;
        if (c > ASCII_MAX_PRINTABLE_CHAR)
            continue;
        if (c == '\n') {
            p.y += _font.GetMaxGlyphHeight() * fontSize;
            p.x = pos.x;
            continue;
        }
        const TextFont::Glyph &glyph = _font.GetGlyph(c);
        const vec3 position = {p.x + glyph.offset.x * fontSize,
                               p.y - (glyph.size.y - glyph.offset.y) * fontSize, 0.0f};
        p.x += glyph.advance.x * fontSize;
        if (c == ' ') {
            continue;
        }
        const vec3 scale = vec3{vec2{glyph.size} * fontSize, 1.0f};
        transforms[workingIndex] = glm::translate(position) * glm::scale(scale);

        _glyphIndexBuffer[workingIndex] = TextFont::GetGlyphIndex(c);
        workingIndex++;
    }
    _shader.program.Use();
    _font.Bind(0);
    _quad.Bind();
    color.SetUniformRGBA(_shader.colorLoc);
    SetUniform(_shader.transformsLoc, transforms, workingIndex);
    SetUniform(_shader.glyphIndicesLoc, (const int*)_glyphIndexBuffer, workingIndex);
    _quad.DrawArraysInstanced(workingIndex);
}
void Text::DrawNaive(const std::string &str, const vec2 &pos, float fontSize, Color32 color) {
}
void Text::DrawInstanced(const std::string &str, const vec2 &pos, float fontSize, Color32 color) {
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