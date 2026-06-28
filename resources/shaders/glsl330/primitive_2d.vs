#version 330 core

layout (location = 0) in vec2 _position;

out vec4 position;

uniform mat4 mvp;

void main(){
    position = mvp * vec4(_position, 0.0, 1.0);
}