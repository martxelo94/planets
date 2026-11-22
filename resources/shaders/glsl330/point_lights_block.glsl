#define INCLUDE
#include "point_light.glsl"

const int MAX_LIGHTS = 16;
layout(std140) uniform PointLightsBlock{
    PointLight lights[MAX_LIGHTS];
    int count;
} block_pointLights;
#undef INCLUDE
