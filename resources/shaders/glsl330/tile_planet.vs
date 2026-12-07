#version 330 core

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in int _layerHeight;

out VS_OUT {
    vec3 position;  // normalized
    float layerHeight;
    float pointLen;
} vs_out;

// Input uniform values
uniform mat4 m;     // model

const float layerHeight = 0.1;

void main()
{
    float pointLen = length(_position);
    vs_out.position = _position / pointLen;
    vs_out.pointLen = pointLen + layerHeight * _layerHeight;
    // vec3 pos = _position + normalize(_position) * layerHeight * _layerHeight;
    // vs_out.position = vec3(m * vec4(pos, 1.0));
    // vs_out.normal = normalize(vec3(m * vec4(_normal, 0.0)));
    // vs_out.position = pos;
    // vs_out.normal = _normal;
    vs_out.layerHeight = _layerHeight;
}
