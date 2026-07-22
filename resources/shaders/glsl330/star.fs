#version 330 core
in vec2 uv;
out vec4 FragColor;

uniform sampler2D texture;
uniform vec3 color;

void main()
{
    vec4 texColor = texture2D(texture, uv);
    FragColor = vec4(texColor.xyz * color, texColor.a);
} 