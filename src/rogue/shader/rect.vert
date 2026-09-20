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

out vec2 v_pos;
flat out vec4 v_color;
flat out vec2 v_size;
flat out vec4 v_roudness;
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

	float ctl = float((inst.rtlr << 16) >> 16);
	float ctr = float(inst.rtlr >> 16);
	float cbl = float((inst.rblr << 16) >> 16);
	float cbr = float(inst.rblr >> 16);	
	

	float c = (gl_VertexID == 1 || gl_VertexID == 2) ? z : x;
    float d = (gl_VertexID > 1) ? w : y;

	v_size = vec2((z-x)/2,(w-y)/2);
	v_pos = vec2(c-x,d-y)-v_size;
	v_roudness = vec4(ctl,ctr,cbl,cbr);
	v_mask = vec4(mx - x - v_size.x,my - y - v_size.y,mz - x - v_size.x,mw - y- v_size.y);
		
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
