#version 330 core
layout (location = 0) in vec2 _position;
layout (location = 1) in vec2 _uv;

out vec2 uv;

uniform mat4 transform;

void main()
{
    uv = _uv;
    gl_Position = transform * vec4(_position.x, _position.y, 0.0, 1.0);
}