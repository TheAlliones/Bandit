R"GLSL(
#version 460 core

in vec2 v_pos;
flat in vec2 v_size;
flat in vec4 v_roudness;
flat in vec4 v_color;

out vec4 FragColor;

void main()
{
	FragColor = v_color;
	 
	vec2 pos = abs(v_pos);
	int corner = int(v_pos.x > 0) + 2 * int(v_pos.y > 0);
	float radius = v_roudness[corner];
	vec2 target = v_size - vec2(radius,radius);
	float dist = length(pos-target);

	if(pos.x > target.x && pos.y > target.y && dist > radius) discard;
}
)GLSL"
