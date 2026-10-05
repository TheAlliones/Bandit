#ifndef ROGUE_SLIDER_H
#define ROGUE_SLIDER_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_sliderDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 30,
	.height.type = ROGUE_SIZE_PERCENT_WINDOW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

rogue_Style rogue_sliderVDefaultStyle =
{
	.width.value = 30,
	.width.type = ROGUE_SIZE_PIXEL,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};


void Slider_draw(rogue_Node* current)
{
	float value = (ROGUE_NODE_DATA.b[9] ? *((float*)ROGUE_NODE_DATA.p[0]) : ROGUE_NODE_DATA.f[0]);
	int32 scale = (ROGUE_NODE_SIZE_SECONDARY)/8;
	
	int32 knobRadius = scale*3;
	
	int32 barLength = ROGUE_NODE_SIZE_PRIMARY-2*knobRadius;
	int32 barSize = scale*2;
	int32 barPrim = ROGUE_NODE_LOCATION_PRIMARY + knobRadius;
	int32 barSec = ROGUE_NODE_LOCATION_SECONDARY+ scale*3;

	int32 knobPrim = barPrim + barLength * ((value - ROGUE_NODE_DATA.f[2])/ROGUE_NODE_DATA.f[3]);
	int32 knobSec = barSec + scale;
	
	if(ROGUE_MOUSE_BUTTON_UP) ROGUE_NODE_DATA.b[8] = false;

	if(ROGUE_MOUSE_BUTTON_PRESSED)
	{		
		if(ROGUE_NODE_PS_CHOOSE(ROGUE_MOUSE_X, ROGUE_MOUSE_Y) >= barPrim - knobRadius &&
			ROGUE_NODE_PS_CHOOSE(ROGUE_MOUSE_Y, ROGUE_MOUSE_X) >= knobSec - knobRadius&&
			ROGUE_NODE_PS_CHOOSE(ROGUE_MOUSE_X, ROGUE_MOUSE_Y) <= barPrim + barLength + knobRadius &&
			ROGUE_NODE_PS_CHOOSE(ROGUE_MOUSE_Y, ROGUE_MOUSE_X) <= knobSec + knobRadius)
		{
			ROGUE_NODE_DATA.b[8] = true;
		}
	}
	
	if(ROGUE_NODE_DATA.b[8])
	{
		value = MIN(MAX(ROGUE_NODE_PS_CHOOSE(ROGUE_MOUSE_X,ROGUE_MOUSE_Y)-(int32)barPrim,0)/(float)barLength,1.0f) * ROGUE_NODE_DATA.f[3] + ROGUE_NODE_DATA.f[2];
	}
	
	if(value < ROGUE_NODE_DATA.f[2]) value = ROGUE_NODE_DATA.f[2];
	if(value > ROGUE_NODE_DATA.f[2] + ROGUE_NODE_DATA.f[3]) value = ROGUE_NODE_DATA.f[2] + ROGUE_NODE_DATA.f[3];
	
	if(ROGUE_NODE_DATA.b[9])
	{
		*((float*)ROGUE_NODE_DATA.p[0]) = value;
	}
	else
	{
		ROGUE_NODE_DATA.f[0] = value;
	}	

	ROGUE_DRAW_CIRCLE_D(
		ROGUE_NODE_PS_CHOOSE(knobPrim, knobSec),
		ROGUE_NODE_PS_CHOOSE(knobSec, knobPrim),
		knobRadius,
		ROGUE_COLOR_HIGHLIGHT);	

	ROGUE_DRAW_RECT(
		ROGUE_NODE_PS_CHOOSE(barPrim, barSec),
		ROGUE_NODE_PS_CHOOSE(barSec, barPrim),
		ROGUE_NODE_PS_CHOOSE(barLength, barSize),
		ROGUE_NODE_PS_CHOOSE(barSize, barLength),
		scale,
		ROGUE_COLOR_BORDER);


}

#define ROGUE_SLIDER_SETUP(min,max,style) {\
	if(!ROGUE_WINDOW_NODE_PARENT) return min;\
	\
	rogue_Node* current;\
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);\
	\
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SLIDER))\
	{\
		ROGUE_NODE_RESET(ROGUE_SLIDER);\
		\
		ROGUE_NODE_DATA.f[0] = min;\
		ROGUE_NODE_DATA.b[8] = false;\
	}\
	\
	ROGUE_NODE_DATA.b[9] = false;\
	ROGUE_NODE_DATA.f[2] = min;\
	ROGUE_NODE_DATA.f[3] = max - min;\
	\
	ROGUE_NODE_STYLE(style);\
	return ROGUE_NODE_DATA.f[0];\
}

#define ROGUE_SLIDER_R_SETUP(min,max,style) {\
	if(!ROGUE_WINDOW_NODE_PARENT) return;\
	\
	rogue_Node* current;\
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);\
	\
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SLIDER))\
	{\
		ROGUE_NODE_RESET(ROGUE_SLIDER);\
		\
		ROGUE_NODE_DATA.b[8] = false;\
	}\
	\
	ROGUE_NODE_DATA.b[9] = true;\
	ROGUE_NODE_DATA.p[0] = value;\
	ROGUE_NODE_DATA.f[2] = min;\
	ROGUE_NODE_DATA.f[3] = max - min;\
	\
	ROGUE_NODE_STYLE(style);\
}



float rogue_Slider()
{
	ROGUE_SLIDER_SETUP(0, 1, &rogue_sliderDefaultStyle);
}

float rogue_Slider_V()
{
	ROGUE_SLIDER_SETUP(0, 1, &rogue_sliderVDefaultStyle);
}

float rogue_Slider_M(float min, float max)
{
	ROGUE_SLIDER_SETUP(min, max, &rogue_sliderDefaultStyle);
}

float rogue_Slider_VM(float min, float max)
{
	ROGUE_SLIDER_SETUP(min, max, &rogue_sliderVDefaultStyle);
}

void rogue_Slider_R(float* value, float min, float max)
{
	ROGUE_SLIDER_R_SETUP(min,max,&rogue_sliderDefaultStyle);
}

void rogue_Slider_VR(float* value, float min, float max)
{
	ROGUE_SLIDER_R_SETUP(min,max,&rogue_sliderVDefaultStyle);
}
#endif /* ROGUE_SLIDER_H */
