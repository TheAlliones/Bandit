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
	uint letter = v_text[letterIndex]-97; 
	uint offX = uint(mod(letter,8));
	uint offY = letter/8;
	vec2 uv = vec2(mod(v_uv.x*4,1)+offX,v_uv.y+offY)/8;
	float value = texture(u_fontMap, uv).r;
	vec3 color = v_color.rgb * value;
	FragColor = vec4(color,v_color.a);
	if(value < 0.01) discard;
}
)GLSL"
