#version 330 core

#include "camera_matrices_block.glsl"

layout(triangles) in;
layout(triangle_strip, max_vertices = 256) out;

struct VERTEX {
    vec3 position;
    vec3 normal;
    float layerHeight;
};
in VS_OUT {
    vec3 position;
    // vec3 normal;
    float layerHeight;
    float pointLen;
} gs_in[];

out FS_IN {
    vec3 position;
    vec3 normal;
    float layerHeight;
} gs_out;

uniform mat4 m;     // model

const float slope = 0.2;

void CopyToOutput(VERTEX v){
    gs_out.position = v.position;
    gs_out.normal = v.normal;
    gs_out.layerHeight = v.layerHeight;
}

void CreateWall(int i0, int i1, int i2){
    VERTEX v0, v1, v2, v3;
    float l0 = gs_in[i0].layerHeight;
    float l1 = gs_in[i1].layerHeight;
    float ldiff = l0 - l1;
    if(0 == ldiff) return;
    float hldiff = ldiff * 0.5;
    vec3 p0p1 = mix(gs_in[i0].position, gs_in[i1].position, 0.5);

}

void CreateTriangles(int i0, int i1, int i2){
    VERTEX v0, v1, v2, v3;
    vec3 p;
    mat3 m3 = mat3(m);
    // first triangle (i0, i01, mid)
    v0.position = gs_in[i0].position * gs_in[i0].pointLen;
    v0.normal = m3 * gs_in[i0].position;
    v0.layerHeight = gs_in[i0].layerHeight;
    // v0.position += normalize(v0.position) * layerHeight * v0.layerHeight;

    p = (gs_in[i0].position + gs_in[i1].position)* 0.5;
    v1.position = p * gs_in[i0].pointLen;
    v1.normal = v0.normal;
    v1.layerHeight = v0.layerHeight;
    // v1.position += normalize(v1.position) * layerHeight * v1.layerHeight;

    p = (gs_in[i0].position + gs_in[i1].position + gs_in[i2].position) / 3;
    v2.position = p * gs_in[i0].pointLen;
    v2.normal = v0.normal;
    v2.layerHeight = v0.layerHeight;
    // v2.position += normalize(v2.position) * layerHeight * v2.layerHeight;

    // second triangle (mid, i20, i0)

    p = (gs_in[i2].position + gs_in[i0].position) * 0.5;
    v3.position = p * gs_in[i0].pointLen;
    v3.normal = v0.normal;
    v3.layerHeight = v0.layerHeight;
    // v0.position += normalize(v1.position) * layerHeight * v1.layerHeight;

    // v0.position = normalize(v0.position) * dot(v0.position, v2.position);

    v0.position = vec3(m * vec4(v0.position, 1));
    v1.position = vec3(m * vec4(v1.position, 1));
    v2.position = vec3(m * vec4(v2.position, 1));
    v3.position = vec3(m * vec4(v3.position, 1));

    // Emit vertices
    vec4 p0 = gl_Position = block_cameraMatrices.vp * vec4(v0.position, 1);
    CopyToOutput(v0);
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v1.position, 1);
    CopyToOutput(v1);
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v2.position, 1);
    CopyToOutput(v2);
    EmitVertex();
    EndPrimitive();

    // second triangle (mid, i20, i0)
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v3.position, 1);
    CopyToOutput(v3);
    EmitVertex();
    gl_Position = p0;
    CopyToOutput(v0);
    EmitVertex();
    EndPrimitive();
}

void main()
{
    CreateTriangles(0, 1, 2);
    CreateTriangles(1, 2, 0);
    CreateTriangles(2, 0, 1);
}
