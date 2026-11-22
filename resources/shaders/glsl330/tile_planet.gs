#version 330 core

#include "camera_matrices_block.glsl"

layout(triangles) in;
layout(triangle_strip, max_vertices = 256) out;

struct VERTEX {
    vec3 position;
    vec3 normal;
    float layerHeight;
};

in VERTEX gs_in[];
out VERTEX gs_out;

void CreateTriangles(int i0, int i1, int i2){
    VERTEX v0, v1, v2;

    // first triangle (i0, i01, mid)
    v0.position = gs_in[i0].position;
    v0.normal = gs_in[i0].normal;
    v0.layerHeight = gs_in[i0].layerHeight;
    vec4 p0 = gl_Position = block_cameraMatrices.vp * vec4(gs_in[i0].position, 1);
    gs_out = v0;
    EmitVertex();

    v1.position = mix(gs_in[i0].position, gs_in[i1].position, 0.5);
    v1.normal = v0.normal;
    v1.layerHeight = v0.layerHeight;
    gl_Position = block_cameraMatrices.vp * vec4(v1.position, 1);
    gs_out = v1;
    EmitVertex();

    v2.position = (gs_in[i0].position + gs_in[i1].position + gs_in[i2].position) / 3;
    v2.normal = v0.normal;
    v2.layerHeight = v0.layerHeight;
    gl_Position = block_cameraMatrices.vp * vec4(v2.position, 1);
    gs_out = v2;
    EmitVertex();

    EndPrimitive();

    // second triangle (mid, i20, i0)
    EmitVertex();

    v1.position = mix(gs_in[i2].position, gs_in[i0].position, 0.5);
    v1.normal = v0.normal;
    v1.layerHeight = v0.layerHeight;
    gl_Position = block_cameraMatrices.vp * vec4(v1.position, 1);
    gs_out = v1;
    EmitVertex();

    gl_Position = p0;
    gs_out = v0;
    EmitVertex();

    EndPrimitive();
}

void main()
{
    CreateTriangles(0, 1, 2);
    CreateTriangles(1, 2, 0);
    CreateTriangles(2, 0, 1);
}
