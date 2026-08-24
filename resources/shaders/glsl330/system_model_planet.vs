#version 330 core

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in vec3 _normal;
layout(location = 2) in vec2 _uv;
// layout(location = 3) in vec4 _color;
layout(location = 4) in vec3 _tangent;
layout(location = 5) in vec3 _bitangent;

const int MAX_LIGHTS = 16;
out VS_OUT {
    vec3 FragPos;
    vec3 TexCoords;
    vec3 TangentViewPos;
    vec3 TangentFragPos;
    vec3 TangentLightPos[MAX_LIGHTS];
    vec2 uv;
} vs_out;

// Input uniform values
uniform mat4 mvp;   // projection * view * model
// uniform mat4 mv;    // view * model
uniform mat4 m;     // model

uniform vec3 viewPos;


struct PointLight{
	vec3 diffuse;
	vec3 specular;
	vec3 position;	// world space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};
uniform PointLight pointLights[MAX_LIGHTS];
uniform int lightCount;

void main()
{
    vs_out.uv = _uv;
    
    gl_Position = mvp * vec4(_position, 1.f);
        
    vs_out.FragPos = vec3(m * vec4(_position, 1.0));
    vs_out.TexCoords = _position;

    mat3 model = mat3(m);
    vec3 T = normalize(model * _tangent);
    vec3 B = normalize(model * _bitangent);
    vec3 N = normalize(model * _normal);
    mat3 TBN = transpose(mat3(T, B, N));

    vs_out.TangentViewPos = TBN * viewPos;
    vs_out.TangentFragPos = TBN * vs_out.FragPos;
    for(int i = 0; i < lightCount; i++)
        vs_out.TangentLightPos[i] = TBN * pointLights[i].position;
}
