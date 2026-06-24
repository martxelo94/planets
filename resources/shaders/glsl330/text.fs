#version 330 core

layout (location = 0) in vec2 _textureCoords;

layout (binding = 0) uniform sampler2D texture;
uniform vec4 color;

void main(){
    vec4 tColor = texelFetch(texture, ivec2(uvs), 0);
    gl_FragColor = color * tColor;
}