#version 330
layout (location = 0) in vec3 _position;

out vec3 TexCoords;

uniform mat4 transform;

void main(){
    TexCoords = _position;
    vec4 pos = transform * vec4(_position, 1.0);
    gl_Position = pos.xyww;
}