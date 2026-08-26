#ifndef ROGUE_SLIDER_H
#define ROGUE_SLIDER_H

#include "widget.h"
#include "../../base.h"
#include "../colors.h"

#ifndef ROGUE_SLIDER
#define ROGUE_SLIDER 0
#endif /* ROGUE_SLIDER */

#define ROGUE_SLIDER_SIZE 0.07f

void Slider_layout(uint32* width, uint32* height)
{
	uint32 widgetHeight = MIN(*height, *width * ROGUE_SLIDER_SIZE);
	
	ROGUE_NODE_LAYOUT_WIDTH_SET(*width);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(widgetHeight);

	*height = widgetHeight;
}

void Slider_update()
{
	uint32 scale = ROGUE_NODE_LAYOUT_HEIGHT/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = ROGUE_NODE_LAYOUT_WIDTH-2*knobRadius;
	uint32 barX = ROGUE_XPTR + knobRadius;
	uint32 barY = ROGUE_YPTR + scale*3;
	
	uint32 knobX = barX + barWidth * ROGUE_NODE_DATA_FLOAT(0);
	uint32 knobY = barY + scale;
	
	if(ROGUE_MOUSE_PRESSED(0))
	{		
		uint32 ds = SQR(ROGUE_MOUSE_X()-knobX)+SQR(ROGUE_MOUSE_Y()-knobY);
		ROGUE_NODE_DATA_BOOL_SET(4, MAX(ds <= knobRadius*knobRadius,ROGUE_NODE_DATA_BOOL(4)));
	}
	if(ROGUE_MOUSE_UP(0)) ROGUE_NODE_DATA_BOOL_SET(4, false);

	if(ROGUE_NODE_DATA_BOOL(4)) ROGUE_NODE_DATA_FLOAT_SET(0, MIN(MAX(ROGUE_MOUSE_X()-(int32)barX,0)/(float)barWidth,1.0f));
}

void Slider_draw()
{
	uint32 scale = ROGUE_NODE_LAYOUT_HEIGHT/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = ROGUE_NODE_LAYOUT_WIDTH-2*knobRadius;
	uint32 barHeight = scale*2;
	uint32 barX = ROGUE_XPTR + knobRadius;
	uint32 barY = ROGUE_YPTR + scale*3;
	
	uint32 knobX = barX + barWidth * ROGUE_NODE_DATA_FLOAT(0);
	uint32 knobY = barY + scale;
	
	ROGUE_DRAW_RECT(barX, barY, barWidth, barHeight, scale, ROGUE_COLOR_BORDER);
	ROGUE_DRAW_CIRCLE(knobX, knobY, knobRadius, ROGUE_COLOR_HIGHLIGHT);
}

float Slider_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_SLIDER)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_SLIDER);
	
		ROGUE_NODE_DATA_FLOAT_SET(0, 0);
	    ROGUE_NODE_DATA_BOOL_SET(4, false);

		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);

	}
	return ROGUE_NODE_DATA_FLOAT(0);
}

#endif /* ROGUE_SLIDER_H */
