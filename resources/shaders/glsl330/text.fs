#version 330 core

in vec2 _textureCoords;

layout (binding = 0) uniform sampler2DArray texture;
uniform vec4 color;

void main(){
    vec4 tColor = texelFetch(texture, ivec2(uvs), 0);
    gl_FragColor = color * tColor;
}