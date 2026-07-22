R"GLSL(
#version 420 core

layout (location = 0) in vec2 aPos;

out vec2 v_uv;

uniform mat4 u_projection;

void main()
{
	vec2 localPos = aPos*300;
	vec2 worldPos = localPos + vec2(200,150);
	vec4 pos = u_projection * vec4(worldPos, 0, 1);
	
	v_uv = vec2(aPos.x+1,aPos.y)/8;

	gl_Position = pos;
}
)GLSL"
