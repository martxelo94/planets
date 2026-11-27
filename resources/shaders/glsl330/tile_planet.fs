#version 330 core
#include "point_lights_block.glsl"

in FS_IN {
    vec3 position;
    vec3 normal;
    float layerHeight;
    // vec3 color;
} fs_in;

out vec4 FragColor;

// Input uniform values
uniform vec3 ambientColor;
uniform sampler2D heightGradientTexture;  // 0 idx texture
uniform vec3 viewPos;
uniform int layerHeightCount;

vec4 GetHeightColor(){
    float h = round(fs_in.layerHeight);
    float t = h / layerHeightCount;
    vec4 c = texture(heightGradientTexture, vec2(t, 0.5));
    return c;
}

void main()
{
    vec3 viewDir = normalize(fs_in.position - viewPos);
    vec4 color = GetHeightColor();
    vec3 normal = fs_in.normal;

    // sum lights
    vec3 diffuse = vec3(0.0);
    vec3 specular = vec3(0.0);
    for(int i = 0; i < block_pointLights.count; i++)
        diffuse += GetPointLightColor(block_pointLights.lights[i], fs_in.position, normal);

    vec3 lightSum = ambientColor + diffuse + specular;
    vec3 result = lightSum * color.rgb;
    // result *= fs_in.color;

    FragColor = vec4(result, 1.0);

    // FragColor = color;
}
