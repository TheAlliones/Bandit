R"GLSL(
#version 460 core

struct Instance
{
	uint x;
	uint y;
	uint w;
	uint h;
	uint color;
	uint roundness;
};

layout(std430, binding = 0) readonly buffer InstanceBuffer
{
    Instance instances[];
};

layout (location = 0) in vec2 aPos;

out vec2 v_pos;
out vec2 v_scale;
out vec4 v_color;
out float v_roundness;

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

void main()
{
	Instance inst = instances[gl_InstanceID];

	vec2 localPos = aPos * vec2(inst.w,inst.h);
	vec2 worldPos = localPos + vec2(inst.x,inst.y);
	vec4 pos = u_projection * vec4(worldPos, 0, 1);
	
	vec2 hScale = vec2(inst.w,inst.h) / 2;

	v_pos = localPos - hScale;
	v_scale = hScale;
	v_color = unpackColor(inst.color);
	v_roundness = inst.roundness;

	gl_Position = pos;
}
)GLSL"
