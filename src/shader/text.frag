R"GLSL(
#version 420 core

in vec4 v_color;
in vec2 v_uv;
flat in uvec4 v_text;

layout(binding = 0) uniform sampler2D u_fontMap;

out vec4 FragColor;

void main()
{
	uint letterIndex = uint(v_uv.x/0.25);
	uint letter = v_text[letterIndex]; 
	uint offX = uint(mod(letter,16));
	uint offY = letter/16;
	float u = (mod(v_uv.x*4,1)+offX)/16-0.5/128.0;
	float v = (v_uv.y+offY)/16;
	vec2 uv = vec2(u,v);
	float value = texture(u_fontMap, uv).r;
	vec3 color = v_color.rgb * value;
	FragColor = vec4(color,v_color.a);
	if(value < 0.01) discard;
}
)GLSL"
