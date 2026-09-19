R"GLSL(
#version 460 core

flat in vec4 v_color;
in vec2 v_uv;
flat in long v_data;

layout(binding = 0) uniform sampler2D u_fontMap;

out vec4 FragColor;

void main()
{
	int i = int(v_uv.x);
	int c = int((v_data >> (i*8)) & 255);

	float u = (v_uv.x - i);
	float v = (v_uv.y);

	if(u > (4.0/4.5)) discard;

	u = u* (4.5/4.0);

	u = u*0.998 + 0.001;
	v = v*0.998 + 0.001;

	int y = c/16;
	int x = c - (y * 16);
	
	vec2 uv = (vec2(u,v)+vec2(x,y))/16;

	if(texture(u_fontMap,uv).r <= 0.0) discard;
	
	FragColor = v_color;
}
)GLSL"
