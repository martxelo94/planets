#version 330 core

#include "point_lights_block.glsl"

out vec4 FragColor;

// const int MAX_LIGHTS = 16;
in VS_OUT {
    vec3 FragPos;
    vec3 normal;
    vec3 TexCoords;
    vec3 TangentViewPos;
    vec3 TangentFragPos;
    vec3 TangentLightPos[MAX_LIGHTS];
    vec2 uv;
} fs_in;

// Input uniform values
uniform vec3 ambientColor;

uniform sampler2D diffuseTexture;
uniform samplerCube normalsTexture;
uniform sampler2D specularTexture;
uniform vec3 diffuseColor;
uniform vec3 specularColor;
uniform float shininess;

uniform samplerCube heightTexture;

// struct PointLight{
//     vec3 diffuse;
//     vec3 specular;
//     vec3 position;	// world space!
//     vec3 attenuation;	// x: constant, y: linear, z: quadratic
// };
// uniform PointLight pointLights[MAX_LIGHTS];
// uniform int lightCount;

uniform float heightScale;

void main()
{
    // offset texture coordinates with Parallax Mapping
    vec3 viewDir = normalize(fs_in.TangentViewPos - fs_in.TangentFragPos);
    vec3 texCoords = fs_in.TexCoords;

    // obtain normal from normal map
    // vec3 normal = texture(normalsTexture, texCoords).rgb;
    // vec3 normal = normalize(fs_in.FragPos);
    vec3 normal = fs_in.normal;
    float height = texture(heightTexture, texCoords).r;
    // get diffuse color
    vec4 color = texture(diffuseTexture, vec2(height, 0)).rgba;
    // ambient
    vec3 ambient = ambientColor * color.rgb;
    // sum lights
    vec3 diffuse = vec3(0.0);
    vec3 specular = vec3(0.0);
    for(int i = 0; i < block_pointLights.count; i++)
        diffuse += GetPointLightColor(block_pointLights.lights[i], fs_in.FragPos, normal);
    vec4 finalColor = vec4(color.rgb, color.a);
    finalColor.xyz *= diffuse;
    finalColor.xyz += ambient;
    // finalColor.xyz += specular;

    FragColor = finalColor;

    // FragColor = vec4(diffuse, 1);
    // FragColor = vec4(fs_in.normal, 1);
    // FragColor = vec4(fs_in.uv, 0, 1);
    // FragColor = vec4(texture(heightTexture, texCoords).rrr, 1.0);
    // FragColor = color;
    // FragColor = vec4(texture(material.specularTexture, fs_in.TexCoords).rrr, 1.0);
    // FragColor = vec4(texture(material.normalsTexture, fs_in.TexCoords).rgb, 1.0);
    // FragColor = vec4(texture(material.diffuseTexture, fs_in.TexCoords).rgb, 1.0);
}
