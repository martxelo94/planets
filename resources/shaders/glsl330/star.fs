#version 330 core
in vec3 TexCoord;
out vec4 FragColor;

uniform sampler2D colorGradient;
uniform samplerCube heightMap;
uniform vec3 color;
uniform float shininess;

void main()
{
    float height = texture(heightMap, TexCoord).r;
    vec4 texColor = texture(colorGradient, vec2(height, 0));
    // FragColor = vec4(texColor.xyz + color, texColor.a);
    vec3 finalColor = texColor.xyz + color;
    finalColor *= shininess;
    FragColor = vec4(finalColor, texColor.a);
    // FragColor = vec4(texColor.xyz, texColor.a);

    // FragColor = vec4(1,1,1,1);
}
