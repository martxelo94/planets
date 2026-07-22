#version 330 core
layout (location = 0) in vec3 _position;
layout (location = 2) in vec2 _uv;

out vec2 uv;

uniform mat4 transform;

void main()
{
    uv = _uv;
    gl_Position = transform * vec4(_position, 1.0);
}