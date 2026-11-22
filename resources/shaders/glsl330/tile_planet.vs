#version 330 core

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in vec3 _normal;
layout(location = 2) in int _layerHeight;

const int MAX_LIGHTS = 16;
out VERTEX {
    vec3 position;
    vec3 normal;
    float layerHeight;
} vs_out;

// Input uniform values
uniform mat4 m;     // model

void main()
{
    vs_out.position = vec3(m * vec4(_position, 1.0));
    vs_out.normal = normalize(vec3(m * vec4(_normal, 0.0)));
    vs_out.layerHeight = _layerHeight;
}
