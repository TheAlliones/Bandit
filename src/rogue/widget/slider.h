#ifndef ROGUE_SLIDER_H
#define ROGUE_SLIDER_H

#include "../internal.h"
#include "../helper.h"



rogue_Style sliderDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 50,
	.height.type = ROGUE_SIZE_PERCENT_WINDOW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Slider_draw()
{
	uint32 scale = ROGUE_NODE_HEIGHT/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = ROGUE_NODE_WIDTH-2*knobRadius;
	uint32 barHeight = scale*2;
	uint32 barX = ROGUE_NODE_X + knobRadius;
	uint32 barY = ROGUE_NODE_Y + scale*3;
	
	uint32 knobX = barX + barWidth * ROGUE_NODE_DATA.f[0];
	uint32 knobY = barY + scale;
	
	if(ROGUE_MOUSE_BUTTON_PRESSED)
	{		
		uint32 ds = SQR(ROGUE_MOUSE_X - knobX) + SQR(ROGUE_MOUSE_Y - knobY);
		ROGUE_NODE_DATA.b[4] = MAX(ds <= knobRadius*knobRadius, ROGUE_NODE_DATA.b[4]);
	}
	if(ROGUE_MOUSE_BUTTON_UP) ROGUE_NODE_DATA.b[4] = false;

	if(ROGUE_NODE_DATA.b[4]) ROGUE_NODE_DATA.f[0] = MIN(MAX(ROGUE_MOUSE_X-(int32)barX,0)/(float)barWidth,1.0f);
	
	ROGUE_DRAW_RECT(
		barX,
		barY,
		barWidth,
		barHeight,
		scale,
		ROGUE_COLOR_BORDER);

	ROGUE_DRAW_CIRCLE_D(
		knobX,
		knobY,
		knobRadius,
		ROGUE_COLOR_HIGHLIGHT);
}



float rogue_Slider()
{
	if(ROGUE_NODE_NOPARENT) return 0;

	ROGUE_NODE_MAKE_NEXT();
		
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SLIDER))
	{
		ROGUE_NODE_RESET(ROGUE_SLIDER);
		
		ROGUE_NODE_DATA.f[0] = 0;
		ROGUE_NODE_DATA.b[4] = false;
	}

	ROGUE_NODE_STYLE(&sliderDefaultStyle);

	return ROGUE_NODE_DATA.f[0]; 
}

#endif /* ROGUE_SLIDER_H */
