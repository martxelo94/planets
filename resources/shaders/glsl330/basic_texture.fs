#version 330 core
in vec2 uv;
out vec4 FragColor;

uniform sampler2D texture;

void main()
{
    FragColor = texture2D(texture, uv);
    // FragColor = texture(diffuse, uv) * vec4(uv, 0, 1);
    // FragColor = vec4(uv, 0, 1);
} 