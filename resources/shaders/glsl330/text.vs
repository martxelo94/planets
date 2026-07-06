#version 330 core
layout(location = 0) in mat3 transform;

out ivec2 _textureCoords;

layout (std330, binding = 0) buffer GlyphSBO
{
    Glyph glyphs[];
};

uniform int characters[512];

void main(){
    int character = characters[gl_InstanceID];
    vec2 offset = glyphs[character].offset;
    vec2 advance = glyphs[character].advance;
    ivec2 textureCoord = glyphs[character].textureCoords;
    ivec2 size = glyphs[character].size;

    vec2 vertices[6] = {
        offset, // top left
        offset + vec2(0, advance.y), // bottom left
        offset + vec2(advance.x, 0), // top right

        offset + vec2(advance.x, 0), // top right
        offset + vec2(0, advance.y), // bottom left
        offset + advance;            // bottom right
    };
    ivec2 textureCoords[6] = {
        textureCoord,                            // top left
        textureCoord + ivec2(0, size.y),   // bottom left
        textureCoord + ivec2(size.x, 0),   // top right

        textureCoord + ivec2(size.x, 0),   // top right
        textureCoord + ivec2(0, size.y),   // bottom left
        textureCoord + size;              // bottom right
    };

    _textureCoords = textureCoords[gl_VertexID];
    gl_Position = vec4(vertices[gl_VertexID], 0.0, 1.0);
}