#version 330

// Input vertex attributes (from vertex shader)
in vec3 fragPosition;
in vec2 fragTexCoord;
in vec4 fragColor;
in vec3 fragNormal;

// Input uniform values
uniform sampler2D texture0;
uniform vec4 colDiffuse;

// Output fragment color
out vec4 finalColor;

// NOTE: Add your custom variables here

#define     MAX_LIGHTS              4
#define     LIGHT_DIRECTIONAL       0
#define     LIGHT_POINT             1

struct Light {
    int enabled;
    int type;
    vec3 position;
    vec3 target;
    vec4 color;
};
struct PointLight{
	vec3 diffuse;
	vec3 specular;
	vec3 position;	// camera space!
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};
uniform PointLight pointLights[MAX_LIGHTS];
uniform int lightCount;
// Input lighting values
uniform vec4 ambient;
uniform vec3 viewPos;

        void compute_point_light(PointLight light, vec3 view, vec3 n, out vec3 diffuse, out vec3 specular){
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
    // Texel color fetching from texture sampler
    vec4 texelColor = texture(texture0, fragTexCoord);
    vec3 lightDot = vec3(0.0);
    vec3 normal = normalize(fragNormal);
    vec3 viewD = normalize(viewPos - fragPosition);
    vec3 specular = vec3(0.0);

    vec4 tint = colDiffuse*fragColor;

    // NOTE: Implement here your fragment shader code

    for (int i = 0; i < MAX_LIGHTS; i++)
    {
        if (lights[i].enabled == 1)
        {
            vec3 light = vec3(0.0);

            if (lights[i].type == LIGHT_DIRECTIONAL)
            {
                light = -normalize(lights[i].target - lights[i].position);
            }

            if (lights[i].type == LIGHT_POINT)
            {
                light = normalize(lights[i].position - fragPosition);
            }

            float NdotL = max(dot(normal, light), 0.0);
            lightDot += lights[i].color.rgb*NdotL;

            float specCo = 0.0;
            if (NdotL > 0.0) specCo = pow(max(0.0, dot(viewD, reflect(-(light), normal))), 16.0); // 16 refers to shine
            specular += specCo;
        }
    }

    // finalColor = (texelColor*((tint + vec4(specular, 1.0))*vec4(lightDot, 1.0)));
    finalColor = (texelColor*(tint + vec4(lightDot, 1.0)));
    finalColor += texelColor*(ambient/10.0)*tint;

    // Gamma correction
    finalColor = pow(finalColor, vec4(1.0/2.2));
    // finalColor = vec4(lightDot, 1);
    // finalColor = vec4(specular, 1);
}
