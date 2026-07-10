R"GLSL(
#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTranslation;
layout (location = 2) in vec2 aScale;
layout (location = 3) in vec3 aColor;
layout (location = 4) in float aRoundness;

out vec2 v_pos;
out vec2 v_scale;
out vec3 v_color;
out float v_roundness;

uniform mat4 u_projection;

void main()
{
	vec2 localPos = aPos * aScale;
	vec2 worldPos = localPos + aTranslation;
	vec4 pos = u_projection * vec4(worldPos, 0, 1);
	
	vec2 hScale = aScale / 2;

	v_pos = localPos - hScale;
	v_scale = hScale;
	v_color = aColor;
	v_roundness = aRoundness;

	gl_Position = pos;
}
)GLSL"
