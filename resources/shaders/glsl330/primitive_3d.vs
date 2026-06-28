#version 330 core

layout (location = 0) in vec3 _position;

out vec4 position;

uniform mat4 mvp;

void main(){
    position = mvp * vec4(_position, 1.0);
}