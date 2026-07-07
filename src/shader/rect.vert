R"GLSL(
#version 330 core

layout (location = 0) in vec2 aPos;
layout (location = 1) in vec2 aTranslation;
layout (location = 2) in vec2 aScale;
layout (location = 3) in vec3 aColor;
layout (location = 4) in float aRotation;

out vec2 v_pos;
out vec3 v_color;
out float v_aspect;

uniform mat4 u_projection;



vec2 rotate(vec2 p, float a)
{
	float c = cos(a);
	float s = sin(a);
    return vec2(
        c * p.x - s * p.y,
        s * p.x + c * p.y
    );
}



void main()
{
	vec2 localPos = aPos * aScale;
	localPos = rotate(localPos, aRotation);
	localPos += vec2(0.5) * aScale;

	vec2 worldPos = localPos + aTranslation;
	vec4 pos = u_projection * vec4(worldPos, 0, 1);
		
	v_pos = aPos*2;
	v_color = aColor;
	v_aspect = aScale.x/aScale.y;

	gl_Position = pos;
}
)GLSL"
