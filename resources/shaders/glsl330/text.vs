#version 330 core
layout(location = 0) in vec2 position;
layout(location = 1) in mat4 transform;     // ocupa 4 location (4 * vec4)

out VS_OUT{
    vec2 textureCoords;
    flat int index;
} vs_out;

// uniform mat4 transforms[128];
uniform mat4 proj;

void main(){
    // gl_Position = proj * transforms[gl_InstanceID] * vec4(position.xy, 0.0, 1.0);
    gl_Position = proj * transform * vec4(position.xy, 0.0, 1.0);
    vs_out.textureCoords = position.xy;
    vs_out.textureCoords.y = 1.0f - vs_out.textureCoords.y;
    vs_out.index = gl_InstanceID;
}