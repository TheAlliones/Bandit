R"GLSL(
#version 330 core

in vec2 v_pos;
in vec3 v_color;
in vec2 v_scale;
in float v_roundness;

out vec4 FragColor;

void main()
{
	vec2 pos = abs(v_pos);
	vec2 target = vec2(v_scale.x - v_roundness, v_scale.y - v_roundness);
	float d = length(pos-target);
	
	FragColor = vec4(v_color,1.0);

	if(pos.x >= target.x && pos.y >= target.y && d > v_roundness) discard;

}
)GLSL"
