#version 330 core

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in vec3 _normal;
layout(location = 2) in int _layerHeight;

const int MAX_LIGHTS = 16;
out VS_OUT {
    vec3 FragPos;
    vec3 FragNormal;
    float FragLayerHeight;
} vs_out;

// Input uniform values
uniform mat4 mvp;   // projection * view * model
uniform mat4 m;     // model

void main()
{
    // vs_out.uv = _uv;

    gl_Position = mvp * vec4(_position, 1.f);

    vs_out.FragPos = vec3(m * vec4(_position, 1.0));
    vs_out.FragNormal = normalize(vec3(m * vec4(_normal, 0.0)));
    vs_out.FragLayerHeight = _layerHeight;
}
