#include "engine/core/json_utility.hpp"
#include <ft2build.h>
#include FT_FREETYPE_H

#include <glad/gl.h>
#include <limits>

#include "text_font.hpp"
#include "engine/core/debug.hpp"
#include "engine/defines.hpp"

#define FT_SHIFT_VALUE 6

namespace Engine {
void TextFont::Init(const char *relativePath, uint16_t fontSize) {
    path = relativePath;
    size = fontSize;
    Init();
}
void TextFont::Init() {
    int errorCount = 0;
    FT_Library fontLibrary;
    FT_Error error = FT_Init_FreeType(&fontLibrary);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    FT_Face fontFace;
    error = FT_New_Face(fontLibrary, ResourcesPath(path).c_str(), 0, &fontFace);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    error = FT_Set_Pixel_Sizes(fontFace, 0, size);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }

    maxGlyphHeight = std::numeric_limits<long>::min();

    error = FT_Set_Pixel_Sizes(fontFace, pixelSizes.x, pixelSizes.y);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glGenTextures(1, &_texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_ARRAY, _texture);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_R8, pixelSizes.x, pixelSizes.y, ASCII_PRINTABLE_CHAR_COUNT, 0, GL_RED, GL_UNSIGNED_BYTE, 0);

    for (FT_ULong glyphIdx = ASCII_MIN_PRINTABLE_CHAR; glyphIdx < ASCII_MAX_PRINTABLE_CHAR; ++glyphIdx) {
        error = FT_Load_Char(fontFace, glyphIdx, FT_LOAD_RENDER);
        if (error != FT_Err_Ok) {
            debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
            errorCount++;
            continue;
        }
        const FT_GlyphSlot &ftGlyph = fontFace->glyph;
        const FT_Bitmap &bitmap = ftGlyph->bitmap;

        maxGlyphHeight = glm::max((fontFace->size->metrics.ascender - fontFace->size->metrics.descender) >> FT_SHIFT_VALUE, maxGlyphHeight);

        Glyph &glyph = glyphs[glyphIdx - ASCII_MIN_PRINTABLE_CHAR];
        glyph.size = {bitmap.width, bitmap.rows};
        // glyph.textureCoords = {col, row};
        glyph.advance = {(int)(ftGlyph->advance.x >> FT_SHIFT_VALUE), (int)(ftGlyph->advance.y >> FT_SHIFT_VALUE)};
        glyph.offset = {ftGlyph->bitmap_left, ftGlyph->bitmap_top};

        int textureIndex = glyphIdx - ASCII_MIN_PRINTABLE_CHAR;
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY,
                        0, 0, 0, textureIndex,
                        glyph.size.x, glyph.size.y, 1,
                        GL_RED, GL_UNSIGNED_BYTE,
                        bitmap.buffer);

        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D_ARRAY, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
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
    glBindTexture(GL_TEXTURE_2D_ARRAY, 0);
}

void TextFont::Free() {
    if (_texture == 0)
        return;
    glDeleteTextures(1, &_texture);
    _texture = 0;
}
void TextFont::Bind(uint8_t bindLocation) const {
    assert(_texture != 0);
    assert(bindLocation <= (GL_TEXTURE31 - GL_TEXTURE0));
    glActiveTexture(GL_TEXTURE0 + bindLocation);
    glBindTexture(GL_TEXTURE_2D_ARRAY, _texture);
}
const ivec2 &TextFont::GetPixelSizes() const {
    return pixelSizes;
}
long TextFont::GetMaxGlyphHeight() const {
    return maxGlyphHeight;
}
int TextFont::GetGlyphIndex(u_char character) {
    return character - ASCII_MIN_PRINTABLE_CHAR;
}
const TextFont::Glyph &TextFont::GetGlyph(u_char character) const {
    return glyphs[TextFont::GetGlyphIndex(character)];
}

Json::Value TextFont::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(size)] = JsonUtility::ToJson(size);
    jsonObject[VAR_NAME(path)] = JsonUtility::ToJson(path);
    return jsonObject;
}
void TextFont::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(size)], size);
    JsonUtility::FromJson(jsonObject[VAR_NAME(path)], path);
}

} // namespace Engine