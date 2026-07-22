R"GLSL(
#version 420 core

in vec2 v_uv;

layout(binding = 0) uniform sampler2D u_fontMap;

out vec4 FragColor;

void main()
{
	float value = texture(u_fontMap, v_uv).r;
	FragColor = vec4(value, value, value, 1.0);
	if(value < 0.01) discard;
}
)GLSL"
