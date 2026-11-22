#version 330 core

#include "camera_matrices_block.glsl"
#include "point_lights_block.glsl"

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in vec3 _normal;
layout(location = 2) in vec2 _uv;
// layout(location = 3) in vec4 _color;
layout(location = 4) in vec3 _tangent;
layout(location = 5) in vec3 _bitangent;

out VS_OUT {
    vec3 FragPos;
    vec3 normal;
    vec3 TexCoords;
    vec3 TangentViewPos;
    vec3 TangentFragPos;
    vec3 TangentLightPos[MAX_LIGHTS];
    vec2 uv;
} vs_out;

uniform mat4 m;     // model

uniform vec3 viewPos;

void main()
{
    vs_out.uv = _uv;
    
    gl_Position = block_cameraMatrices.vp * m * vec4(_position, 1.f);
        
    vs_out.FragPos = vec3(m * vec4(_position, 1.0));
    vs_out.TexCoords = _position;
    
    mat3 model = mat3(m);
    vs_out.normal = model * _normal;
    vec3 T = normalize(model * _tangent);
    vec3 B = normalize(model * _bitangent);
    vec3 N = normalize(model * _normal);
    mat3 TBN = transpose(mat3(T, B, N));

    vs_out.TangentViewPos = TBN * viewPos;
    vs_out.TangentFragPos = TBN * vs_out.FragPos;
    for(int i = 0; i < block_pointLights.count; i++)
        vs_out.TangentLightPos[i] = TBN * block_pointLights.lights[i].position;
}
