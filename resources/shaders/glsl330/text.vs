#version 330 core
layout (location = 0) in vec2 _pos;
layout (location = 1) in vec2 _uvs;

out vec2 uvs;

uniform vec2 pos_offsets[1024];
uniform vec2 uvs_offsets[1024];

void main(){
    uvs = _uvs + uvs_offsets[gl_InstanceID];
    gl_Position = vec4(_pos + pos_offsets[gl_InstanceID], 0.0, 1.0);
}