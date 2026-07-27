#ifndef ROGUE_SLIDER_H
#define ROGUE_SLIDER_H

#include "../../base.h"
#include "../widget.h"
#include "../colors.h"

#ifndef ROGUE_SLIDER
#define ROGUE_SLIDER 0
#endif /* ROGUE_SLIDER */

#define ROGUE_SLIDER_SIZE 0.05f


typedef struct SliderData
{
	float value;
	bool32 selected;

}SliderData;


void Slider_draw(uint32* width, uint32* height, uint32 parentWidth, uint32 parentHeight)
{
	(void) parentWidth;
	
	SliderData* data = ROGUE_NODE_CURRENT_DATA;

	uint32 widgetHeight = MIN(*height,parentHeight*ROGUE_SLIDER_SIZE);
	uint32 scale = widgetHeight/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = *width-2*knobRadius;
	uint32 barHeight = scale*2;
	uint32 barX = ROGUE_XPTR + knobRadius;
	uint32 barY = ROGUE_YPTR + scale*3;
	
	uint32 knobX = barX + barWidth * data->value;
	uint32 knobY = barY + scale;
	
	if(ROGUE_MOUSE_PRESSED(0))
	{		
		uint32 ds = SQR(ROGUE_MOUSE_X()-knobX)+SQR(ROGUE_MOUSE_X()-knobY);
		data->selected = MAX(ds <= knobRadius*knobRadius,data->selected);
	}
	if(ROGUE_MOUSE_UP(0)) data->selected = false;

	if(data->selected) data->value = MIN(MAX(ROGUE_MOUSE_X()-(int32)barX,0)/(float)barWidth,1.0f);

	ROGUE_DRAW_RECT(barX, barY, barWidth, barHeight, scale, ROGUE_COLOR_BORDER);
	ROGUE_DRAW_CIRCLE(knobX, knobY, knobRadius, ROGUE_COLOR_HIGHLIGHT);

	*height = widgetHeight;

}

void Slider_set()
{
	SliderData* data;

	if(ROGUE_NODE_CURRENT_TYPE != ROGUE_SLIDER)
	{
		ROGUE_NODE_CURRENT_TYPE_SET(ROGUE_SLIDER);
		ROGUE_NODE_CURRENT_DATA_NEW(data, sizeof(SliderData));
		data->value = 0;
		data->selected = false;
		return;
	}
	
	ROGUE_NODE_CURRENT_DATA_KEEP();

}

#endif /* ROGUE_SLIDER_H */
