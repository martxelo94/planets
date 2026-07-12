#version 330 core

in vec3 WorldPos;

layout(location = 0) out vec4 FragColor;

uniform vec3 cameraPos;
uniform float gridSize = 100.0;
uniform float cellSize = 0.025;
uniform vec4 colorThin = vec4(0.5, 0.5, 0.5, 1.0);
uniform vec4 colorThick = vec4(0.0, 0.0, 0.0, 1.0);
uniform float minPixelsBetweenCells = 2.0;
uniform float alphaThreshold = 0.1;

float log10(float x)
{
    float f = log(x) / log(10.0);
    return f;
}
float satf(float x)
{
    float f = clamp(x, 0.0, 1.0);
    return f;
}
vec2 satv(vec2 x)
{
    vec2 v = clamp(x, vec2(0.0), vec2(1.0));
    return v;
}
float max2(vec2 v)
{
    float f = max(v.x, v.y);
    return f;
}

void main(){
    vec2 dvx = vec2(dFdx(WorldPos.x), dFdy(WorldPos.x));
    vec2 dvy = vec2(dFdx(WorldPos.z), dFdy(WorldPos.z));
    
    float lx = length(dvx);
    float ly = length(dvy);

    vec2 dudv = vec2(lx, ly);
    float l = length(dudv);
    float LOD = max(0.0, log10(l * minPixelsBetweenCells / cellSize) + 1);

    float cellSizeLod0 = cellSize * pow(10.0, floor(LOD));
    float cellSizeLod1 = cellSizeLod0 * 10.0;
    float cellSizeLod2 = cellSizeLod1 * 10.0;

    dudv *= 4.0;

    vec2 mod_div_dudv = mod(WorldPos.xz, cellSizeLod0) / dudv;
    float lod0a = max2(vec2(1.0) - abs(satv(mod_div_dudv) * 2.0 - vec2(1.0)));

    mod_div_dudv = mod(WorldPos.xz, cellSizeLod1) / dudv;
    float lod1a = max2(vec2(1.0) - abs(satv(mod_div_dudv) * 2.0 - vec2(1.0)));

    mod_div_dudv = mod(WorldPos.xz, cellSizeLod2) / dudv;
    float lod2a = max2(vec2(1.0) - abs(satv(mod_div_dudv) * 2.0 - vec2(1.0)));

    float LOD_fade = fract(LOD);

    vec4 color;

    if(lod2a > 0.0){
        color = colorThick;
        color.a *= lod2a;
    }else{
        if(lod1a > 0.0){
            color = mix(colorThick, colorThin, LOD_fade);
            color.a *= lod1a;
        }else{
            color = colorThin;
            color.a *= (lod0a * (1.0 - LOD_fade));
        }
    }

    float opacityFalloff = (1.0 - satf(length(WorldPos.xz - cameraPos.xz) / gridSize));
    color.a *= opacityFalloff;
    if(color.a < alphaThreshold) discard;
    FragColor = color;
}