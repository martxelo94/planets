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
    // vec3 color;
} gs_out;

uniform mat4 m;     // model
uniform int layerHeightCount;

uniform float slope;

void CopyToOutput(VERTEX v){
    gs_out.position = v.position;
    gs_out.normal = v.normal;
    gs_out.layerHeight = v.layerHeight;
    // gs_out.color = vec3(1);
}

vec3 Circumcenter(vec3 A, vec3 B, vec3 C){
    vec3 a = A - C;
    vec3 b = B - C;
    float a2 = dot(a, a);
    float b2 = dot(b, b);
    vec3 axb = cross(a, b);
    float det = 2 * dot(axb, axb);
    vec3 p = cross(a2 * b - b2 * a, axb) / det;
    p += C;
    return p;
}

vec3 Projection(vec3 a, vec3 b){
    return (dot(a, b) / dot(b, b)) * b;
}

void EmitQuad(VERTEX v0, VERTEX v1, VERTEX v2, VERTEX v3)
{
    v0.position = vec3(m * vec4(v0.position, 1));
    v1.position = vec3(m * vec4(v1.position, 1));
    v2.position = vec3(m * vec4(v2.position, 1));
    v3.position = vec3(m * vec4(v3.position, 1));

    vec4 p0 = gl_Position = block_cameraMatrices.vp * vec4(v0.position, 1);
    CopyToOutput(v0);
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v1.position, 1);
    CopyToOutput(v1);
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v2.position, 1);
    CopyToOutput(v2);
    // gs_out.color = vec3(0);
    // gs_out.layerHeight = 0;
    EmitVertex();
    EndPrimitive();

    // second triangle
    EmitVertex();
    gl_Position = block_cameraMatrices.vp * vec4(v3.position, 1);
    CopyToOutput(v3);
    EmitVertex();
    gl_Position = p0;
    CopyToOutput(v0);
    EmitVertex();
    EndPrimitive();

}

void EmitTriangle(VERTEX v0, VERTEX v1, VERTEX v2){
    v0.position = vec3(m * vec4(v0.position, 1));
    v1.position = vec3(m * vec4(v1.position, 1));
    v2.position = vec3(m * vec4(v2.position, 1));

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

}

void CreateWall(VERTEX v0, VERTEX v1, VERTEX v2, VERTEX v3, VERTEX v11){
    float l0 = v0.layerHeight;
    float l1 = v1.layerHeight;
    float ldiff = l0 - l1;
    if(0 == ldiff) return;

    l0 = v2.layerHeight;
    l1 = v11.layerHeight;

    vec3 p0p1 = v1.position - v0.position;
    vec3 p0p3 = v3.position - v0.position;

    vec3 normal;
    if(l0 > l1){

        normal = normalize(cross(p0p1, p0p3));
        v0.normal = v1.normal = v3.normal = normal;
        EmitTriangle(v0, v1, v3);

        vec3 p1p11 = v11.position - v1.position;
        normal = normalize(cross(p1p11, v3.position - v1.position));
        v1.normal = v11.normal = v3.normal = normal;
        EmitTriangle(v1, v11, v3);

        normal = normalize(cross(v2.position - v1.position, p1p11));
        v1.normal = v2.normal = v11.normal = normal;
        EmitTriangle(v1, v2, v11);

        return;
    }

    normal = normalize(cross(v1.position - v0.position, v3.position - v0.position));
    v0.normal = v1.normal = v2.normal = v3.normal = mat3(m) * normal;

    EmitQuad(v0, v1, v2, v3);
}
void CreateTilePiece(int i0, int i1, int i2, vec3 circumcenter, out VERTEX v0, out VERTEX v1, out VERTEX v2, out VERTEX v3){

    // vec3 p;
    // vec3 p1p0 = gs_in[i0].position - gs_in[i1].position;
    // vec3 p2p0 =  gs_in[i0].position -gs_in[i2].position;

    float l1l0 = gs_in[i0].layerHeight - gs_in[i1].layerHeight;
    float l2l0 = gs_in[i0].layerHeight - gs_in[i2].layerHeight;
    // l1l0 = gs_in[i0].layerHeight;
    // l2l0 = gs_in[i0].layerHeight;
    l1l0 = clamp(abs(l1l0), 0 , 1);
    l2l0 = clamp(abs(l2l0), 0 , 1);
    int layerCount = layerHeightCount;
    // vec3 d01 = mix(vec3(0), p1p0 * 0.5, l1l0 / layerCount) * slope;
    // vec3 d02 = mix(vec3(0), p2p0 * 0.5, l2l0  / layerCount) * slope;

    // first triangle (i0, i01, mid)
    vec3 p0 = gs_in[i0].position;
    vec3 p1 = mix(gs_in[i0].position, gs_in[i1].position, 0.5);
    vec3 p2 = circumcenter;
    vec3 p3 = mix(gs_in[i2].position, gs_in[i0].position, 0.5);

    // vec3 cp0 = p0 - circumcenter;
    vec3 cp1 = p1 - circumcenter;
    vec3 cp3 = p3 - circumcenter;

    float s1 = slope * l1l0 * gs_in[i0].layerHeight / layerCount;
    float s2 = slope * l2l0 * gs_in[i0].layerHeight / layerCount;

    p2 += cp1 * s1 + cp3 * s2;
    vec3 p0p2 = p2 - p0;
    vec3 p0p1 = p1 - p0;
    vec3 p0p3 = p3 - p0;

    p1 = p0 + Projection(p0p2, p0p1);
    p3 = p0 + Projection(p0p2, p0p3);

    v0.position =  p0 * gs_in[i0].pointLen;
    v1.position =  p1 * gs_in[i0].pointLen;
    v2.position = p2 * gs_in[i0].pointLen;
    v3.position = p3  * gs_in[i0].pointLen;

    v0.normal = v1.normal = v2.normal = v3.normal = mat3(m) * gs_in[i0].position;
    v0.layerHeight = v1.layerHeight = v2.layerHeight = v3.layerHeight = gs_in[i0].layerHeight;
        // v0.position = normalize(v0.position) * dot(v0.position, v2.position);

    EmitQuad(v0, v1, v2, v3);
}

void CreateFlatTriangle(){
    vec3 v[3];
    for(int i = 0; i < 3; i++)
        v[i] = gs_in[i].position * gs_in[i].pointLen;
    vec3 p0p1 = v[1] - v[0];
    vec3 p0p2 = v[2] - v[0];
    vec3 normal = mat3(m) * normalize(cross(p0p1, p0p2));

    gs_out.position = vec3(m * vec4(v[0], 1)) ;
    gs_out.normal = normal;
    gs_out.layerHeight = gs_in[0].layerHeight;
    gl_Position =  block_cameraMatrices.vp * vec4(gs_out.position, 1);
    EmitVertex();

    gs_out.position = vec3(m * vec4(v[1], 1)) ;
    gs_out.normal = normal;
    gs_out.layerHeight = gs_in[1].layerHeight;
    gl_Position =  block_cameraMatrices.vp * vec4(gs_out.position, 1);
    EmitVertex();

    gs_out.position = vec3(m * vec4(v[2], 1)) ;
    gs_out.normal = normal;
    gs_out.layerHeight = gs_in[2].layerHeight;
    gl_Position =  block_cameraMatrices.vp * vec4(gs_out.position, 1);
    EmitVertex();

    EndPrimitive();
}

void main()
{
    CreateFlatTriangle();

    return;

    VERTEX v0[3], v1[3], v2[3], v3[3];
    // vec3 circumcenter = Circumcenter(gs_in[0].position, gs_in[1].position, gs_in[2].position);
    vec3 circumcenter = (gs_in[0].position + gs_in[1].position + gs_in[2].position) / 3;

    // vec3 p0p1 = gs_in[1].position - gs_in[0].position;
    // vec3 p0p2 = gs_in[2].position - gs_in[0].position;
    // vec3 triangleNormal = normalize(cross(p0p1, p0p2));

    CreateTilePiece(0, 1, 2, circumcenter, v0[0], v1[0], v2[0], v3[0]);
    CreateTilePiece(1, 2, 0, circumcenter, v0[1], v1[1], v2[1], v3[1]);
    CreateTilePiece(2, 0, 1, circumcenter, v0[2], v1[2], v2[2], v3[2]);

    if(1 >= layerHeightCount) return;

    CreateWall(v1[0], v3[1], v2[1], v2[0], v2[2]);
    CreateWall(v1[1], v3[2], v2[2], v2[1], v2[0]);
    CreateWall(v1[2], v3[0], v2[0], v2[2], v2[1]);
}
