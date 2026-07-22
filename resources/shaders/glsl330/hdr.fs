#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D hdr_texture;

const float threshold = 1.2;

void main()
{
	vec3 color = texture(hdr_texture, uv).rgb;
    // vec3 color = texelFetch(hdr_texture, ivec2(gl_FragCoord), 0).rgb;
    // quick discard
    float len2 = dot(color, color);
    if(len2 < threshold * threshold)
        discard;
    FragColor = vec4(color, 1);
}