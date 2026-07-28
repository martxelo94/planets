#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D hdr_texture;

const float threshold = 5.2;

void main()
{
	vec3 color = texture(hdr_texture, uv).rgb;
    // vec3 color = texelFetch(hdr_texture, ivec2(gl_FragCoord), 0).rgb;
    // quick discard
    float len2 = dot(color, color);
    float threshold2 = threshold * threshold;
    if(len2 < threshold2)
    // if(len2 < 1000.0)
        FragColor = vec4(0,0,0,0);
    else
        FragColor = vec4(color, 1);
}