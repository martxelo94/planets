#version 330 core

layout (location = 0) in vec2 _position;

out vec4 fragPosition;

void main(){
    fragPosition = vec4(_position, 0.0, 1.0);
}