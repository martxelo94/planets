#version 330 core

out vec4 FragColor;

const int MAX_LIGHTS = 16;
in VS_OUT {
    vec3 FragPos;
    vec3 FragNormal;
    float FragLayerHeight;
} fs_in;

// Input uniform values
uniform vec3 ambientColor;

uniform sampler2D heightGradientTexture;  // 0 idx texture

struct PointLight{
    vec3 diffuse;
    vec3 specular;
    vec3 position;	// world space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
    float intensity;
};
uniform PointLight pointLights[MAX_LIGHTS];
uniform int lightCount;

uniform vec3 viewPos;
uniform int layerHeightCount;

// uniform float heightScale;
vec3 ComputeDiffuseLight(int idx, vec3 normal, vec3 lightDir){
    float diff = max(dot(normal, lightDir), 0.0);
    return diff * pointLights[idx].diffuse;
}
vec3 ComputeSpecularLight(int idx, vec3 normal, vec3 viewDir, vec3 lightDir){
    vec3 reflectDir = reflect(lightDir, normal);
    float spec = pow(max(dot(viewDir, reflectDir), 0.0), 32);
    return spec * pointLights[idx].specular;
}
void ComputePointLight(int idx, vec3 normal, vec3 viewDir, out vec3 diffuse, out vec3 specular){
    vec3 lightDiff = pointLights[idx].position - fs_in.FragPos;
    float dist2 = dot(lightDiff, lightDiff);
    float dist = sqrt(dist2);
    vec3 lightDir = lightDiff / dist;
    vec3 att = pointLights[idx].attenuation;
    float attenuation = 1.0 / (att.x + att.y * dist + att.z * dist2);
    float intensity = pointLights[idx].intensity;
    float mul = attenuation * intensity;
    // diffuse
    diffuse += ComputeDiffuseLight(idx, normal, lightDir) * mul;
    // specular
    specular += ComputeSpecularLight(idx, normal, viewDir, lightDir) * mul;
}

vec4 GetHeightColor(){
    float h = round(fs_in.FragLayerHeight);
    float t = h / layerHeightCount;
    vec4 c = texture(heightGradientTexture, vec2(t, 0.5));
    return c;
}

void main()
{
    vec3 viewDir = normalize(fs_in.FragPos - viewPos);
    vec4 color = GetHeightColor();
    vec3 normal = fs_in.FragNormal;

    // sum lights
    vec3 diffuse = vec3(0.0);
    vec3 specular = vec3(0.0);
    for(int i = 0; i < lightCount; i++)
        ComputePointLight(i, normal, viewDir, diffuse, specular);
    vec3 lightSum = ambientColor + diffuse + specular;
    vec3 result = lightSum * color.rgb;

    FragColor = vec4(result, 1.0);

    // FragColor = color;
}
