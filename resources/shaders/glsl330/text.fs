#version 330 core

out vec4 FragColor;
in vec2 uvs;

uniform sampler2D texture;
uniform vec4 color;

void main(){
    vec4 tColor = sampleTexture(texture, uvs);
    FragColor = vec4(fColor, 1.0) * color * tColor;
}