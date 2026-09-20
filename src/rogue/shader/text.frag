R"GLSL(
#version 460 core



layout(binding = 0) uniform sampler2D u_fontMap;

in vec2 v_pos;
in vec2 v_uv;
flat in vec4 v_color;
flat in long v_data;
flat in vec4 v_mask;

out vec4 FragColor;



void main()
{	
	if(v_pos.x > v_mask.z) discard;
	if(v_pos.y > v_mask.w) discard;
	if(v_pos.x < v_mask.x) discard;
	if(v_pos.y < v_mask.y) discard;

	int charIndex = int(v_uv.x);

	int character = int((v_data >> (charIndex*8)) & 255);

	vec2 uv = vec2((v_uv.x - charIndex)*(4.5/4.0),v_uv.y);

	if(uv.x > 1.0) discard;

	uv = uv*0.998 + 0.001;
	
	vec2 atlas = vec2(character & 15, character >> 4);
	
	uv = (uv + atlas) * (1.0/16.0);

	if(texture(u_fontMap,uv).r <= 0.0) discard;
	
	FragColor = v_color;
}
)GLSL"
