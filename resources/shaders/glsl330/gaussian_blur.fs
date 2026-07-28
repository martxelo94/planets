#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D color_texture;
#define MAX_GAUSSIAN_KERNEL 64
uniform float[MAX_GAUSSIAN_KERNEL] kernel;  // de mas a menos
uniform int kernelSize;
uniform vec2 direction; // set vertical or horizontal

vec4 LinearPass(){
    vec4 color;
    for(int i = 0; i < kernelSize; i++){
        ivec2 offset = ivec2(direction) * i;
        float k = kernel[i];
        vec4 pixColor = texelFetch(color_texture, ivec2(gl_FragCoord) + offset, 0);
        color += pixColor  * kernel[i];
        pixColor = texelFetch(color_texture, ivec2(gl_FragCoord) - offset, 0);
        color += pixColor  * kernel[i];
    }
    return color;
}
void main(){
    FragColor = LinearPass();
}