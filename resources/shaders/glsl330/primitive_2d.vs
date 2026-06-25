#version 330 core

layout (location = 0) in vec2 _position;

uniform mat4 mvp;

void main(){
    gl_Position = mvp * vec4(_position, 1.0);
}