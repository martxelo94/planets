#version 330 core

out vec4 FragColor;

const int MAX_LIGHTS = 16;
in VS_OUT {
    vec3 FragPos;
    vec3 TexCoords;
    vec3 TangentViewPos;
    vec3 TangentFragPos;
    vec3 TangentLightPos[MAX_LIGHTS];
    vec2 uv;
} fs_in;

// Input uniform values
uniform vec3 ambientColor;

struct Material {
    sampler2D diffuseTexture;
    samplerCube normalsTexture;
    sampler2D specularTexture;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};
uniform Material material;
uniform samplerCube heightTexture;

struct PointLight{
	vec3 diffuse;
	vec3 specular;
	vec3 position;	// world space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};
uniform PointLight pointLights[MAX_LIGHTS];
uniform int lightCount;

uniform float heightScale;

#define PARALLAX_MAPPING 0

#if PARALLAX_MAPPING
vec2 ParallaxMapping(vec3 texCoords, vec3 viewDir){
    // number of depth layers
    const float minLayers = 8;
    const float maxLayers = 32;
    float numLayers = mix(maxLayers, minLayers, abs(dot(vec3(0.0, 0.0, 1.0), viewDir)));
    // calculate the size of each layer
    float layerDepth = 1.0 / numLayers;
    // depth of current layer
    float currentLayerDepth = 0.0;
    // the amount to shift the texture coordinates per layer (from vector P)
    vec2 P =  viewDir.xy / viewDir.z * heightScale;
    vec2 deltaTexCoords = P / numLayers;

    // get initial values
    vec3 currentTexCoords = texCoords;
    float currentDepthMapValue = texture(heightTexture, currentTexCoords).r;

    while(currentLayerDepth < currentDepthMapValue){
        // shift texture coordinates along direction of P
        currentTexCoords -= deltaTexCoords;
        // get dethmap value at current texture coordinates
        currentDepthMapValue = texture(heightTexture, currentTexCoords).r;
        // get depth of next layer
        currentLayerDepth += layerDepth;
    }

    // get texture coordinates before collision (reverse operations)
    vec3 prevTexCoords = currentTexCoords + deltaTexCoords;

    // get depth after and before collision for linear interpolation
    float afterDepth = currentDepthMapValue - currentLayerDepth;
    float beforeDepth = texture(heightTexture, prevTexCoords).r - currentLayerDepth * layerDepth;

    // interpolation of texture coordinates
    float weight = afterDepth / (afterDepth - beforeDepth);
    vec2 finalTexCoords = prevTexCoords * weight + currentTexCoords * (1.0 - weight);

    return finalTexCoords;
}
#endif
void ComputePointLight(int idx, vec3 normal, vec3 viewDir, out vec3 diffuse, out vec3 specular){
    // diffuse
    vec3 lightDir = normalize(fs_in.TangentLightPos[idx] - fs_in.TangentFragPos);
    float diff = max(dot(lightDir, normal), 0.0);
    diffuse += diff * pointLights[idx].diffuse;
    // specular
    vec3 reflectDir = reflect(-lightDir, normal);
    vec3 halfwayDir = normalize(lightDir + viewDir);
    float spec = pow(max(dot(normal, halfwayDir), 0.0), 32.0);
    specular += pointLights[idx].specular * spec;
}

void main()
{
    // offset texture coordinates with Parallax Mapping
    vec3 viewDir = normalize(fs_in.TangentViewPos - fs_in.TangentFragPos);
#if PARALLAX_MAPPING
    vec2 texCoords = ParallaxMapping(fs_in.TexCoords, viewDir);
#else
    vec3 texCoords = fs_in.TexCoords;
#endif
    // if(texCoords.x > 1.0 || texCoords.y > 1.0 || texCoords.x < 0.0 || texCoords.y < 0.0)
        // discard;
    
    // obtain normal from normal map
    vec3 normal = texture(material.normalsTexture, texCoords).rgb;
    // vec3 normal = normalize(fs_in.FragPos);
    float height = texture(heightTexture, texCoords).r;
    // get diffuse color
    vec4 color = texture(material.diffuseTexture, vec2(height, 0)).rgba;
    // ambient
    vec3 ambient = ambientColor * color.rgb;
    // sum lights
    vec3 diffuse = vec3(0.0);
    vec3 specular = vec3(0.0);
    for(int i = 0; i < lightCount; i++)
        ComputePointLight(i, normal, viewDir, diffuse, specular);
    vec4 finalColor = vec4(color.rgb, color.a);
    finalColor.xyz *= diffuse;
    finalColor.xyz += ambient;
    // finalColor.xyz += specular;

    FragColor = finalColor;

    // FragColor = vec4(fs_in.uv, 0, 1);
    // FragColor = vec4(texture(heightTexture, texCoords).rrr, 1.0);
    // FragColor = color;
    // FragColor = vec4(texture(material.specularTexture, fs_in.TexCoords).rrr, 1.0);
    // FragColor = vec4(texture(material.normalsTexture, fs_in.TexCoords).rgb, 1.0);
    // FragColor = vec4(texture(material.diffuseTexture, fs_in.TexCoords).rgb, 1.0);
}
