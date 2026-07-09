#version 330 core

in vec3 WorldPos;

layout(location = 0) out vec4 FragColor;

uniform float cellSize = 0.025;
uniform vec4 colorThin = vec4(0.5, 0.5, 0.5, 1.0);
uniform vec4 colorThick = vec4(0.0, 0.0, 0.0, 1.0);

void main(){
    float lod0a = mod(WorldPos.z, cellSize) / dFdy(WorldPos.z);
    vec4 color = colorThick;
    color.a *= lod0a;

    FragColor = color;
}