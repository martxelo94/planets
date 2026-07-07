#version 330 core

out vec4 FragColor;

int VS_OUT{
    ivec2 textureCoords;
    flat int index;
} fs_in;

layout (binding = 0) uniform sampler2DArray textures;
uniform int glyphIndices[512];
uniform vec4 color;

void main(){
    int glyphIndex = glyphIndices[fs_in.index];
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(textures, vec3(fs_in.textureCoords.xy, glyphIndex).r);
    FragColor = color * sampled;
}