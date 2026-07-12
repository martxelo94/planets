#version 330 core

out vec3 WorldPos;

uniform mat4 vp;
uniform vec3 cameraPos;
uniform float gridSize = 100.0;

const vec3 positions[4] = vec3[4](
    vec3(-1.0, 0.0, -1.0),  // bottom left
    vec3(1.0, 0.0, -1.0),   // bottom right
    vec3(1.0, 0.0, 1.0),    // top right
    vec3(-1.0, 0.0, 1.0)    // top left
);

const int indices[6] = int[6](0, 2, 1, 2, 0 , 3);

void main(){
    int index = indices[gl_VertexID];
    vec4 pos = vec4(positions[index] * gridSize, 1.0);
    pos.x += cameraPos.x;
    pos.z += cameraPos.z;
    gl_Position = vp * pos;
    WorldPos = pos.xyz;
}