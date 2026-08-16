R"GLSL(
#version 460 core

struct Instance
{
	int x;
	int y;
	uint w;
	uint h;
	uint color;
	uint text;
	uint depth;
};

layout(std430, binding = 0) readonly buffer InstanceBuffer
{
    Instance instances[];
};

layout (location = 0) in vec2 aPos;

out vec4 v_color;
out vec2 v_uv;
flat out uvec4 v_text;

uniform mat4 u_projection;

vec4 unpackColor(uint c)
{
    return vec4(
        float(c & 0xFFu),
        float((c >> 8) & 0xFFu),
        float((c >> 16) & 0xFFu),
        float((c >> 24) & 0xFFu)
    ) * (1.0 / 255.0);
}
uvec4 unpackText(uint c)
{
    return uvec4(
        c & 0xFFu,
        (c >> 8) & 0xFFu,
        (c >> 16) & 0xFFu,
        (c >> 24) & 0xFFu
    );
}


void main()
{
	Instance inst = instances[gl_InstanceID];

	vec2 localPos = aPos * vec2(inst.w,inst.h);
	vec2 worldPos = localPos + vec2(inst.x,inst.y);
	float depth = -float(inst.depth)*0.001;
	vec4 pos = u_projection * vec4(worldPos, depth, 1);
	
	vec2 hScale = vec2(inst.w,inst.h) / 2;

	v_color = unpackColor(inst.color);
	v_uv = aPos;
	v_text = unpackText(inst.text);
	gl_Position = pos;
}
)GLSL"
