#version 330 core
layout (location = 0) in vec3 _position;

out vec3 TexCoord;

uniform mat4 transform;

void main()
{
    TexCoord = _position;
    gl_Position = transform * vec4(_position, 1.0);
}