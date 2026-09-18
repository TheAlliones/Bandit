R"GLSL(
#version 460 core



struct Instance
{
	int xy;
	int zw;

	int mxmy;
	int mzmw;

	uint rtlr;
	uint rblr;

	uint depth;
	uint color;
};



layout(std430, binding = 0) readonly buffer InstanceBuffer
{
    Instance instances[];
};

layout(location = 0) uniform vec2 u_halfScreenSize;


flat out vec4 v_color;
out vec2 v_pos;
flat out vec2 v_size;
flat out vec4 v_roudness;


void main()
{
	Instance inst = instances[gl_InstanceID];

	float x = float((inst.xy << 16) >> 16);
	float y = float(inst.xy >> 16);

	float z = float((inst.zw << 16) >> 16);
	float w = float(inst.zw >> 16);	

	float ctl = float((inst.rtlr << 16) >> 16);
	float ctr = float(inst.rtlr >> 16);

	float cbl = float((inst.rblr << 16) >> 16);
	float cbr = float(inst.rblr >> 16);
	
	float c = x;
	float d = y;

	if(gl_VertexID == 1 || gl_VertexID == 2) c = z;
	if(gl_VertexID > 1) d = w;

	v_size = vec2((z-x)/2,(w-y)/2);
	v_pos = vec2(c-x,d-y)-v_size;
	v_roudness = vec4(ctl,ctr,cbl,cbr);
	
	float u = (c/u_halfScreenSize.x) - 1;
	float v = 1-(d/u_halfScreenSize.y);

	vec4 pos = vec4(u, v, inst.depth/1000.0, 1);
	
 	v_color = vec4(
        float((inst.color >> 24) & 0xFFu),
        float((inst.color >> 16) & 0xFFu),
        float((inst.color >> 8) & 0xFFu),
        float(inst.color & 0xFFu)
    ) * (1.0 / 255.0);

	gl_Position = pos;
}
)GLSL"
