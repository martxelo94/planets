const int MAX_LIGHTS = 16;
struct PointLight{
    vec3 diffuse;
    vec3 specular;
    vec3 position;	// world space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};

layout(std140, binding = 1) uniform PointLightsBlock{
    PointLight lights[MAX_LIGHTS];
    int count;
} block_pointLights;
