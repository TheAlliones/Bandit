R"GLSL(
#version 460 core



struct Instance
{
	int xy;
	int zw;

	int mxmy;
	int mzmw;

	long data;

	uint depth;
	uint color;
};



layout(std430, binding = 0) readonly buffer InstanceBuffer
{
    Instance instances[];
};

layout(location = 0) uniform vec2 u_halfScreenSize;

out vec2 v_pos;
out vec2 v_uv;
flat out vec4 v_color;
flat out long v_data;
flat out vec4 v_mask;


void main()
{
	Instance inst = instances[gl_InstanceID];
	
	float x = float((inst.xy << 16) >> 16);
	float y = float(inst.xy >> 16);
	float z = float((inst.zw << 16) >> 16);
	float w = float(inst.zw >> 16);	
	
	float mx = float((inst.mxmy << 16) >> 16);
	float my = float(inst.mxmy >> 16);
	float mz = float((inst.mzmw << 16) >> 16);
	float mw = float(inst.mzmw >> 16);

	float c = (gl_VertexID == 1 || gl_VertexID == 2) ? z : x;
    float d = (gl_VertexID > 1) ? w : y;

	float u = (gl_VertexID == 1 || gl_VertexID == 2) ? 8 : 0;
    float v = (gl_VertexID > 1) ? 1 : 0;

	v_pos = vec2(c,d);
	v_uv = vec2(u, v);
	v_data = inst.data;
	v_mask = vec4(mx,my,mz,mw);
	
	v_color = vec4(
        float((inst.color >> 24) & 255),
        float((inst.color >> 16) & 255),
        float((inst.color >> 8) & 255),
        float(inst.color & 255)
    ) * (1.0 / 255.0);

	vec2 ndc = vec2((c / u_halfScreenSize.x - 1.0), (1.0 - d / u_halfScreenSize.y));
	gl_Position = vec4(ndc, inst.depth* 0.0001, 1.0);
}
)GLSL"
