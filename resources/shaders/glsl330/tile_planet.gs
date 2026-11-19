#version 330 core

layout(points) in;
layout(points, max_vertices = 1) out;

struct VS_OUT {
    vec3 FragPos;
    vec3 FragNormal;
    float FragLayerHeight;
};

in VS_OUT gs_in[];
out VS_OUT gs_out[];

void main()
{
    gl_Position = gl_in[0].gl_Position;
    gs_out[0].FragPos = gs_in[0].FragPos;
    gs_out[0].FragNormal = gs_in[0].FragNormal;
    gs_out[0].FragLayerHeight = gs_in[0].FragLayerHeight;
    EmitVertex();
    EndPrimitive();    
}
