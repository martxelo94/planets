
#define INCLUDE
struct PointLight{
    vec4 color;
    vec3 position;	// world space!
    float intensity;
    vec3 attenuation;	// x: constant, y: linear, z: quadratic
};

vec3 GetPointLightColor(const PointLight light, const vec3 worldPosition,const vec3 normal){
    vec3 diff = worldPosition - light.position;
    float dist2 = dot(diff, diff);
    float dist = sqrt(dist2);
    vec3 dir = diff / dist;
    
    float diffuseFactor = max(0.0, dot(normal, -dir));
    float totalAttenuation = light.attenuation.x
    + light.attenuation.y * dist
    + light.attenuation.z * dist2;
    return light.color.xyz * light.intensity *  diffuseFactor / totalAttenuation;
}
#undef INCLUDE