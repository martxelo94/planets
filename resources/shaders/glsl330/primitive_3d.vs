#version 330 core

layout (location = 0) in vec3 _position;

out vec4 fragPosition;

uniform mat4 mvp;

void main(){
    fragPosition = mvp * vec4(_position, 1.0);
}