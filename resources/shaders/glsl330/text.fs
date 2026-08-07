#version 330 core

out vec4 FragColor;

in VS_OUT{
    vec2 textureCoords;
    flat int index;
} fs_in;

uniform sampler2DArray textures;
uniform int glyphIndices[512];
uniform vec4 color;

void main(){
    int glyphIndex = glyphIndices[fs_in.index];
    vec4 sampled = vec4(1.0, 1.0, 1.0, texture(textures, vec3(fs_in.textureCoords.xy, glyphIndex)).r);
    // if(sampled.a == 0)
        // discard;
        // sampled = vec4(1, 0, 0, 0);
    FragColor = color * sampled;
}