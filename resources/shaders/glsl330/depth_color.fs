#version 330

in vec2 uv;
out vec4 FragColor;

uniform sampler2D depth_texture;
uniform float far;
uniform float near;

float linearize_depth(float z)
{
    z = z * 2.0 - 1.0;  // back to ndc
	return (2.0 * near) / (far + near - z * (far - near));
}

void main()
{
    float depth = texture(depth_texture, uv).r;
	// float depth = texelFetch(depth_texture, ivec2(gl_FragCoord), 0).r;
	depth = linearize_depth(depth);
    FragColor = vec4(vec3(depth), 1.0);
	// FragColor = vec4(uv, 0, 1);
	// if(uv.x >= 0.9)
	// 	FragColor = vec4(1, 0,0,1);
	// if(uv.x <= 0.1)
	// 	FragColor = vec4(0, 0,1,1);
    // FragColor = texture(depth_texture, uv);
}