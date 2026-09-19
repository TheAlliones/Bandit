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


flat out vec4 v_color;
out vec2 v_uv;
flat out long v_data;


void main()
{
	Instance inst = instances[gl_InstanceID];

	float x = float((inst.xy << 16) >> 16);
	float y = float(inst.xy >> 16);

	float z = float((inst.zw << 16) >> 16);
	float w = float(inst.zw >> 16);	

	float c = x;
	float d = y;

	v_uv = vec2(0,0);

	if(gl_VertexID == 1 || gl_VertexID == 2) c = z;
	if(gl_VertexID > 1) d = w;


	if(gl_VertexID == 1 || gl_VertexID == 2) v_uv.x = 8;
	if(gl_VertexID > 1) v_uv.y = 1;


	float u = (c/u_halfScreenSize.x) - 1;
	float v = 1-(d/u_halfScreenSize.y);

	gl_Position = vec4(u, v, inst.depth/1000.0, 1);

 	v_color = vec4(
        float((inst.color >> 24) & 0xFFu),
        float((inst.color >> 16) & 0xFFu),
        float((inst.color >> 8) & 0xFFu),
        float(inst.color & 0xFFu)
    ) * (1.0 / 255.0);
	
	v_data = inst.data;

}
)GLSL"
