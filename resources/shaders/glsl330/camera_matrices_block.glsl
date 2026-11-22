#define INCLUDE
layout(std140) uniform CameraMatricesBlock{
    mat4 projection;
    mat4 view;
    mat4 vp;    // projection * view
} block_cameraMatrices;
#undef INCLUDE
