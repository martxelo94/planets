#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D color_texture;
uniform sampler2D blur_texture;
uniform float exposure;

void main()
{
	const float gamma = 2.2;
	vec3 color = texture(color_texture, uv).rgb;
	vec3 blur = texture(blur_texture, uv).rgb;
	color += blur;	// additive blending
	// FragColor = vec4(blur, 1);
	// return;
	// tone mapping
	vec3 result = vec3(1.0) - exp(-color * exposure);
	// gamma correction
	result = pow(result, vec3(1.0 / gamma));
	FragColor = vec4(result, 1);
    
}