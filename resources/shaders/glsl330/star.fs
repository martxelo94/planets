#version 330 core
in vec2 uv;
out vec4 FragColor;

uniform sampler2D texture_color;
uniform vec3 color;

void main()
{
    vec4 texColor = texture(texture_color, uv);
    FragColor = vec4(texColor.xyz + color, texColor.a);
    float intensity = 10;
    FragColor = vec4(texColor.xyz * intensity, texColor.a);
    // FragColor = vec4(texColor.xyz, texColor.a);
} 