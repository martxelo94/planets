#version 330 core

// Input vertex attributes
layout(location = 0) in vec3 _position;
layout(location = 1) in vec3 _normal;
layout(location = 2) in vec2 _uv;
// layout(location = 3) in vec4 _color;
layout(location = 4) in vec3 _tangent;
layout(location = 5) in vec3 _bitangent;

// Input uniform values
uniform mat4 mvp;   // projection * view * model
uniform mat4 mv;    // view * model

// Output vertex attributes (to fragment shader)
out vec3 position;
out vec3 normal;
out vec2 uv;
out vec3 tangent;
out vec3 bitangent;

out vec4 fragPosition;

// NOTE: Add your custom variables here

void main()
{
        position = vec3(mv * vec4(_position, 1.f));
		normal = transpose(inverse(mat3(mv))) * _normal;
		uv = _uv;
		tangent = mat3(mv) * _tangent;
		bitangent = mat3(mv) * _bitangent;
		gl_Position = mvp * vec4(_position, 1.f);
}
