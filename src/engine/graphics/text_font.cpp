#include "core/json_utility.hpp"
#include <ft2build.h>
#include FT_FREETYPE_H

// #include <glad/gl.h>
#include <limits>

#include "text_font.hpp"
#include "core/debug.hpp"
#include "core/file_system.hpp"
#include "defines.hpp"

#define FT_SHIFT_VALUE 6

namespace Engine {
void TextFont::Init(const char *relativePath, uint16_t pixelSize) {
    _path = relativePath;
    _pixelSize = pixelSize;
    Init();
}
void TextFont::Init() {
    assert(!_path.empty());
    assert(_pixelSize > 0);

    int errorCount = 0;
    FT_Library fontLibrary;
    FT_Error error = FT_Init_FreeType(&fontLibrary);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    FT_Face fontFace;
    error = FT_New_Face(fontLibrary, ResourcesPath(_path).c_str(), 0, &fontFace);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    error = FT_Set_Pixel_Sizes(fontFace, _pixelSize, _pixelSize);
    if (error != FT_Err_Ok) {
        debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
        errorCount++;
    }
    _maxGlyphHeight = std::numeric_limits<long>::min();
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);

    glGenTextures(1, &_texture);
    glActiveTexture(GL_TEXTURE0);
    glBindTexture(GL_TEXTURE_2D_ARRAY, _texture);
    glTexImage3D(GL_TEXTURE_2D_ARRAY, 0, GL_R8, _pixelSize, _pixelSize, ASCII_PRINTABLE_CHAR_COUNT, 0, GL_RED, GL_UNSIGNED_BYTE, 0);

    for (FT_ULong glyphIdx = ASCII_MIN_PRINTABLE_CHAR; glyphIdx < ASCII_MAX_PRINTABLE_CHAR; ++glyphIdx) {
        error = FT_Load_Char(fontFace, glyphIdx, FT_LOAD_RENDER);
        if (error != FT_Err_Ok) {
            debug.error("[%s] FT_Error:  %s", __FUNCTION__, FT_Error_String(error));
            errorCount++;
            continue;
        }
        const FT_GlyphSlot &ftGlyph = fontFace->glyph;
        const FT_Bitmap &bitmap = ftGlyph->bitmap;

        _maxGlyphHeight = glm::max((fontFace->size->metrics.ascender - fontFace->size->metrics.descender) >> FT_SHIFT_VALUE, _maxGlyphHeight);

        Glyph &glyph = _glyphs[glyphIdx - ASCII_MIN_PRINTABLE_CHAR];
        glyph.advance = (int)(ftGlyph->advance.x >> FT_SHIFT_VALUE);
        glyph.offset = {ftGlyph->bitmap_left, ftGlyph->bitmap_top};

        int textureIndex = glyphIdx - ASCII_MIN_PRINTABLE_CHAR;
        glTexSubImage3D(GL_TEXTURE_2D_ARRAY,
                        0, 0, 0, textureIndex,
                        bitmap.width, bitmap.rows, 1,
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

    debug.PopGlErrors(CODE_LOCATION_TEXT_FORMAT);
}

void TextFont::Free() {
    if (_texture == 0)
        return;
    glDeleteTextures(1, &_texture);
    _texture = 0;
    _path.clear();
}
void TextFont::Bind(uint8_t bindLocation) const {
    assert(_texture != 0);
    assert(bindLocation <= (GL_TEXTURE31 - GL_TEXTURE0));
    glActiveTexture(GL_TEXTURE0 + bindLocation);
    glBindTexture(GL_TEXTURE_2D_ARRAY, _texture);
}
float TextFont::GetPixelSize() const {
    return _pixelSize;
}
long TextFont::GetMaxGlyphHeight() const {
    return _maxGlyphHeight;
}
int TextFont::GetGlyphIndex(uint8_t character) {
    return character - ASCII_MIN_PRINTABLE_CHAR;
}
const TextFont::Glyph &TextFont::GetGlyph(uint8_t character) const {
    return _glyphs[TextFont::GetGlyphIndex(character)];
}

Json::Value TextFont::ToJson() const {
    Json::Value jsonObject = Json::Value(Json::objectValue);
    jsonObject[VAR_NAME(_pixelSize)] = JsonUtility::ToJson(_pixelSize);
    jsonObject[VAR_NAME(_path)] = JsonUtility::ToJson(_path);
    return jsonObject;
}
void TextFont::FromJson(const Json::Value &jsonObject) {
    JsonUtility::FromJson(jsonObject[VAR_NAME(_pixelSize)], _pixelSize);
    JsonUtility::FromJson(jsonObject[VAR_NAME(_path)], _path);
}

} // namespace Engine