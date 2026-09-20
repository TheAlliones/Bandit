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
	 
	int corner = int(v_pos.x > 0) + 2 * int(v_pos.y > 0);
	float radius = v_roudness[corner];
	
	vec2 pos = abs(v_pos); 
	vec2 delta = pos - v_size + radius;
 	
	if (delta.x > 0.0 && delta.y > 0.0 && dot(delta, delta) > radius * radius) discard;
}
)GLSL"
