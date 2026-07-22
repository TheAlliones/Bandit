R"GLSL(
#version 460 core

in vec2 v_pos;
in vec4 v_color;
in vec2 v_scale;
in float v_roundness;

out vec4 FragColor;

void main()
{
	vec2 pos = abs(v_pos);
	vec2 target = vec2(v_scale.x - v_roundness, v_scale.y - v_roundness);
	float d = length(pos-target);
	
	FragColor = v_color;

	if(pos.x >= target.x && pos.y >= target.y && d > v_roundness) discard;

}
)GLSL"
