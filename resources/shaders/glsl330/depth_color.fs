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
            float depthValue = texture(depth_texture, uv).r;
			depthValue = linearize_depth(depthValue);
            FragColor = vec4(vec3(depthValue), 1.0);
            //FragColor = texture(depth_texture, uv);
		}