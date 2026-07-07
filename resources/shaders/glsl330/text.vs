#version 330 core
layout(location = 0) in vec2 position;

out VS_OUT{
    ivec2 textureCoords;
    flat int index;
} vs_out;

uniform mat4 projection;
uniform mat4 transforms[512];

void main(){
    gl_Position = projection * transforms[gl_InstanceID] * vec4(position.xy, 0.0, 1.0);
    vs_out.textureCoords = position.xy;
    vs_out.textureCoords.y = 1.0f - vs_out.textureCoords.y;
    vs_out.index = gl_InstanceID;
}