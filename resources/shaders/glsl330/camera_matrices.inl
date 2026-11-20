layout(std140, binding = 0) uniform CameraMatricesBlock{
    mat4 projection;
    mat4 view;
} block_cameraMatrices;
