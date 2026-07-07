R"GLSL(
#version 330 core

in vec2 v_pos;
in vec3 v_color;
in float v_aspect;

out vec4 FragColor;

void main()
{
		
	float r = 0.5;
	vec2 v = vec2(1-r,1-r*v_aspect);
	vec2 pos = abs(v_pos);
	
	if(pos.x > v.x && pos.y > v.y)
	{
		vec2 d = pos-v;
		d.y /= v_aspect;
		if(length(d) > r) discard;
	}

	FragColor = vec4(v_color,1.0);
}
)GLSL"
