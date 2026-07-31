#version 330 core
in vec2 uv;
out vec4 FragColor;

uniform sampler2D diffuseTexture;

void main()
{
    FragColor = texture(diffuseTexture, uv);
    // FragColor = vec4(1);
    // FragColor = vec4(uv, 0, 1) * FragColor;
} 