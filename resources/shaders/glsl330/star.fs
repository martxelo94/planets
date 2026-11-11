#version 330 core
in vec3 TexCoord;
out vec4 FragColor;

uniform sampler2D colorGradient;
uniform samplerCube heightMap;
uniform vec3 color;
uniform float intensity;
uniform float colorPower;

void main()
{
    float height = texture(heightMap, TexCoord).r;
    // height = pow(height, colorPower);
    // height = 0.1;
    vec4 texColor = texture(colorGradient, vec2(height, 0));
    // texColor = vec4(height, height, height, 1);

    float power = colorPower;
        // FragColor = vec4(texColor.xyz + color, texColor.a);
    // vec3 finalColor = vec3(pow(texColor.x, shininess), pow(texColor.y, shininess), pow(texColor.z, shininess));
    // vec3 finalColor = vec3(pow(texColor.x, power), pow(texColor.y, power), pow(texColor.z, power));
    vec3 finalColor = texColor.xyz;
    float len = length(finalColor);
    finalColor *= pow(len, colorPower) * intensity;
    FragColor = vec4(finalColor, texColor.a);
    // FragColor = vec4(texColor.xyz, texColor.a);

    // FragColor = vec4(1,1,1,1);
}
