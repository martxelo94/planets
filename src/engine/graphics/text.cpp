#include "text.hpp"
#include "color.hpp"
#include "engine/core/json_utility.hpp"
#include "engine/math/types.hpp"
#include "shader.hpp"
#include "types.hpp"
#include "engine/core/debug.hpp"
#include "engine/defines.hpp"

#include <ft2build.h>
#include FT_FREETYPE_H

#include <glad/gl.h>
#include <vector>

#define FT_SHIFT_VALUE 6
#define JSON_PATH "json/singleton/text.json"


namespace Engine {

Text text;

void Text::Init() {

    FromFile(ResourcesPath(JSON_PATH).c_str());

    Shader shaders[2];
    shaders[0].Compile(_vertexShaderPath.c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(_fragmentShaderPath.c_str(), GL_FRAGMENT_SHADER);
    _shaderProgram.Compile(shaders, 2);
    _colorLoc = _shaderProgram.GetUniformLocation(UNIFORM_COLOR);
    // for(int i = 0; i < TEXT_RENDER_BUFFER_SIZE; ++i){
    //     _charactersLoc[i] = _shaderProgram.GetUniformLocation(TextFormat("characters[%i]", i));
    // }
    LoadFont(_fontPath.c_str(), _fontSize);
}

void Text::Free() {
    _fontTexture.Free();
    glDeleteBuffers(1, &_glyphBufferId);
    _glyphBufferId = 0;
    glDeleteBuffers(1, &_characterBufferId);
    _characterBufferId = 0;

    ToFile(ResourcesPath(JSON_PATH).c_str());
}

bool Text::LoadFont(const char *filePath, uint16_t fontSize) {
    int errorCount = 0;
    FT_Library fontLibrary;
    FT_Error error = FT_Init_FreeType(&fontLibrary);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    FT_Face fontFace;
    error = FT_New_Face(fontLibrary, filePath, 0, &fontFace);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    error = FT_Set_Pixel_Sizes(fontFace, 0, fontSize);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }

    int padding = 2;
    int row = 0;
    int col = padding;

    const int textureWidth = 512;
    std::vector<uint8_t> textureBuffer(textureWidth * textureWidth);

    for (FT_ULong glyphIdx = ASCII_MIN_PRINTABLE_CHAR; glyphIdx < ASCII_MAX_PRINTABLE_CHAR; ++glyphIdx) {
        FT_UInt glyphIndex = FT_Get_Char_Index(fontFace, glyphIndex);
        FT_Load_Glyph(fontFace, glyphIndex, FT_LOAD_DEFAULT);
        error = FT_Render_Glyph(fontFace->glyph, FT_RENDER_MODE_NORMAL);
        if (error != FT_Err_Ok) {
            debug.error("[%s] at glyph idx {%i} FT_Error:  %s", __FUNCTION__, glyphIdx, FT_Error_String(error));
            errorCount++;
        }
        const FT_GlyphSlot &ftGlyph = fontFace->glyph;
        const FT_Bitmap &bitmap = ftGlyph->bitmap;
        if (col + bitmap.width + padding >= textureWidth) {
            col = padding;
            row += fontSize;
        }

        // TODO: update max font height to some persistent data
        _fontHeight = glm::max((fontFace->size->metrics.ascender - fontFace->size->metrics.descender) >> FT_SHIFT_VALUE, _fontHeight);

        const uint32_t fontFaceRows = bitmap.rows;
        const uint32_t fontFaceWidth = bitmap.width;
        for (uint32_t y = 0; y < fontFaceRows; ++y) {
            for (uint32_t x = 0; x < fontFaceWidth; ++x) {
                textureBuffer[(row + y) * textureWidth + col + x] = bitmap.buffer[y * fontFaceWidth + x];
            }
        }
        Glyph &glyph = _glyphs[glyphIdx - ASCII_MIN_PRINTABLE_CHAR];
        glyph.textureCoords = {col, row};
        glyph.size = {bitmap.width, bitmap.rows};
        glyph.advance = {(int)(ftGlyph->advance.x >> FT_SHIFT_VALUE), (int)(ftGlyph->advance.y >> FT_SHIFT_VALUE)};
        glyph.offset = {ftGlyph->bitmap_left, ftGlyph->bitmap_top};

        col += bitmap.width + padding;
    }

    error = FT_Done_Face(fontFace);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    error = FT_Done_FreeType(fontLibrary);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    if (errorCount > 0)
        return false;
    // Upload OpenGL Texture
    {
        _fontTexture.Init({textureWidth, textureWidth}, textureBuffer.data(), 1, false);

        glGenBuffers(1, &_glyphBufferId);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, _glyphBufferId);
        glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(Glyph) * ASCII_PRINTABLE_CHAR_COUNT, _glyphs, GL_STATIC_DRAW);

        glGenBuffers(1, &_characterBufferId);
        glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 1, _characterBufferId);
        glBufferData(GL_SHADER_STORAGE_BUFFER, sizeof(uint8_t) * TEXT_RENDER_BUFFER_SIZE, _characterBuffer, GL_DYNAMIC_DRAW);

        error = debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
        if (error > 0)
            return false;
    }
    return true;
}

// TUTORIAL: https://www.youtube.com/watch?v=S0PyZKX4lyI
void Text::Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color) {
    if (str.empty())
        return;

    mat3 transforms[TEXT_RENDER_BUFFER_SIZE];
    vec2 p = pos;
    for (int i = 0; i < str.size(); ++i) {
        uint8_t c = str[i];
        if (c < ASCII_MIN_PRINTABLE_CHAR)
            continue;
        if (c > ASCII_MAX_PRINTABLE_CHAR)
            continue;
        if (c == '\n') {
            p.y += _fontHeight * fontSize;
            p.x = pos.x;
            continue;
        }
        const Glyph &glyph = _glyphs[c - ASCII_MIN_PRINTABLE_CHAR];
        transforms[i] = glm::translate(glm::scale(mat3(), vec2{glyph.size}), p);
        p += glyph.advance * fontSize;

        _characterBuffer[i] = c;
    }
    // TODO
}

bool Text::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_vertexShaderPath)] = JsonUtility::ToJson(_vertexShaderPath);
    jsonObject[VAR_NAME(_fragmentShaderPath)] = JsonUtility::ToJson(_fragmentShaderPath);
    return JsonUtility::ToFile(path, jsonObject);
}
bool Text::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    JsonUtility::FromJson(jsonObject[VAR_NAME(_vertexShaderPath)], _vertexShaderPath);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_fragmentShaderPath)], _fragmentShaderPath);
    return true;
}
} // namespace Engine