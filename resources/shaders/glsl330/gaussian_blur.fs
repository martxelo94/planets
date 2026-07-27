#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D color_texture;
#define MAX_GAUSSIAN_KERNEL
uniform float[MAX_GAUSSIAN_KERNEL] kernel;  // de mas a menos
uniform int kernelSize;

subroutine vec4 BlurPass();
subroutine uniform BlurPass blurFunction;

subroutine(BlurPass)
vec4 HorizontalPass(){
    vec4 color;
    for(int i = 0; i < kernelSize; i++){
        float k = kernel[i];
        vec4 pixColor = texelFetch(color_texture, ivec2(gl_FragCoord) + ivec2(i, 0), 0);
        color += pixColor  * kernel[i];
        pixColor = texelFetch(color_texture, ivec2(gl_FragCoord) - ivec2(i, 0), 0);
        color += pixColor  * kernel[i];
    }
    return color;
}