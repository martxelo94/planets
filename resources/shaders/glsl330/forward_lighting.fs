#version 330 core

// Input vertex attributes (from vertex shader)
in vec3 position;
in vec3 normal;
in vec2 uv;
in vec3 tangent;
in vec3 bitangent;

// Input uniform values
uniform vec3 ambientColor;

struct Material {
    sampler2D diffuseTexture;
    sampler2D normalsTexture;
    sampler2D specularTexture;
	vec3 diffuse;
	vec3 specular;
	float shininess;
};
uniform Material material;
uniform sampler2D heightTexture;

#define     MAX_LIGHTS              16
#define     LIGHT_DIRECTIONAL       0
#define     LIGHT_POINT             1

struct PointLight{
	vec3 diffuse;
	vec3 specular;
	vec3 position;	// camera space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};
uniform PointLight pointLights[MAX_LIGHTS];
uniform int lightCount;

// Output fragment color
out vec4 finalColor;

void ComputePointLight(PointLight light, vec3 view, vec3 n, out vec3 diffuse, out vec3 specular){
    vec3 diff = light.position - position;
    float dist = length(diff);
    vec3 lightDir = diff / dist;
    //attenuation
    float att = 1.0 / (light.attenuation.x + light.attenuation.y * dist + light.attenuation.z * dist * dist);
    att = min(att, 1.0);
    
    //diffuse shading
    diffuse += light.diffuse * att * max(dot(n, lightDir), 0.0);
    
    //specular shading
    vec3 reflected = reflect(-lightDir, n);
    specular += light.specular * att * pow(max(dot(view, reflected), 0.0), material.shininess);
}

void main()
{
	vec4 texColor = texture2D(material.diffuseTexture, uv);
    
    vec3 diffuse = vec3(0,0,0);
    vec3 specular = vec3(0,0,0);
    
    vec3 view = normalize(-position);
    
    // transform to Tangent Space
    mat3 TBN =  mat3(normalize(tangent), normalize(bitangent), normalize(normal)); 
    vec3 normal_tex = normalize(texture2D(material.normalsTexture, uv).rgb * 2.0 - 1.0);
	normal_tex = TBN * normal_tex;
	normal_tex = normalize(normal_tex);
    
    //light calculations
    for(int i = 0; i < lightCount; i++)
        ComputePointLight(pointLights[i], view, normal_tex, diffuse, specular);
    
	// specular *= texture2D(material.specularTexture, uv).r;
    
    //texColor *= vec4(LAmbient * material.ambient + diffuse + specular, 1);
    // do not apply SPECULAR and MATERIAL to match DEFERRED SHADING output
    //texColor *= vec4(LAmbient + diffuse, 1);
    float intensity = 1.0f;
    specular = vec3(0,0,0);
	// finalColor = vec4( texColor.rgb * (intensity  * (diffuse + specular) + ambientColor), texColor.a);
    finalColor = vec4( texColor.rgb * (diffuse + specular) + ambientColor, texColor.a);
    // DEBUG
    // finalColor = vec4(position, 1);
    // finalColor = vec4(1, 0, 0, 1);
    // finalColor = texColor;
    // finalColor = vec4(uv, 0, 1);
    // finalColor = vec4(normal_tex, 1);
    float h = texture(heightTexture, uv).r;
    finalColor = vec4(h,h,h,1);
    // finalColor = texture(material.diffuseTexture, uv);
    // finalColor = texture(material.normalsTexture, uv);
    // finalColor = texture(material.specularTexture, uv);
    // finalColor = vec4(specular, 1);
}
