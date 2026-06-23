#include "text.hpp"
#include "color.hpp"
#include "engine/core/debug.hpp"
#include "shader.hpp"
#include <ft2build.h>
#include FT_FREETYPE_H

#include <glad/gl.h>
#include <vector>

#define FT_SHIFT_VALUE 6

namespace Engine {

Text text;

void Text::Init() {
    Shader shaders[2];
    shaders[0].Compile(_vertexShaderPath.c_str(), GL_VERTEX_SHADER);
    shaders[1].Compile(_fragmentShaderPath.c_str(), GL_FRAGMENT_SHADER);
    _shaderProgram.Compile(shaders, 2);
}

void Text::Free() {
    // TODO: implement me
}

bool Text::LoadFont(char *filePath, uint16_t fontSize) {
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
        FT_UInt glyphIndex = FT_Get_Char_Index(fontFace, glyphIdx);
        error = FT_Load_Glyph(fontFace, glyphIndex, FT_LOAD_DEFAULT);
        if (error != FT_Err_Ok) {
            debug.error("[%s:Load_Glyph] at glyph idx {%i} FT_Error:  %s", __FUNCTION__, glyphIdx, FT_Error_String(error));
            continue;
        }
        error = FT_Render_Glyph(fontFace->glyph, FT_RENDER_MODE_NORMAL);
        if (error != FT_Err_Ok) {
            debug.error("[%s:Render_Glyph] at glyph idx {%i} FT_Error:  %s", __FUNCTION__, glyphIdx, FT_Error_String(error));
            continue;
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
        glGenTextures(1, (GLuint *)&fontAtlasId);
        glActiveTexture(GL_TEXTURE0); // Bound to binding = 1
        glBindTexture(GL_TEXTURE_2D, fontAtlasId);

        glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, textureWidth, textureWidth, 0, GL_RED, GL_UNSIGNED_BYTE, textureBuffer.data());

        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

        error = debug.PopGlErrors(__FUNCTION__);
        if (error > 0)
            return false;
    }
    return true;
}
void Text::Draw(const std::string &str, const vec2 &pos, float fontSize, Color32 color) const {
    if (str.empty())
        return;

    vec2 p = pos;
    for (char c : str) {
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
    }
}

bool Text::ToFile(const char *path) const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_vertexShaderPath)] = _vertexShaderPath;
    jsonObject[VAR_NAME(_fragmentShaderPath)] = _fragmentShaderPath;
    return JsonUtility::ToFile(path, jsonObject);
}
bool Text::FromFile(const char *path) {
    Json::Value jsonObject = JsonUtility::FromFile(path);
    if (jsonObject.isNull())
        return false;
    return true;
}
} // namespace Engine