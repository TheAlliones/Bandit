#ifndef ROGUE_SLIDER_H
#define ROGUE_SLIDER_H

#include "../widgets.h"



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
	uint32 scale = current->layout.height/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = current->layout.width-2*knobRadius;
	uint32 barHeight = scale*2;
	uint32 barX = current->layout.x + knobRadius;
	uint32 barY = current->layout.y + scale*3;
	
	uint32 knobX = barX + barWidth * current->data.f[0];
	uint32 knobY = barY + scale;
	
	if(Window_isMouseButtonPressed(window, 0))
	{		
		uint32 ds = SQR(Window_getMouseX(window) - knobX) + SQR(Window_getMouseY(window) - knobY);
		current->data.b[4] = MAX(ds <= knobRadius*knobRadius, current->data.b[4]);
	}
	if(Window_isMouseButtonUp(window, 0)) current->data.b[4] = false;

	if(current->data.b[4]) current->data.f[0] = MIN(MAX(Window_getMouseX(window)-(int32)barX,0)/(float)barWidth,1.0f);

	RenderContext_drawRectEx(window->renderContext,
		barX,
		barY,
		barWidth,
		barHeight,
		scale,
		ROGUE_COLOR_BORDER);

	RenderContext_drawCircle(window->renderContext,
		knobX,
		knobY,
		knobRadius,
		ROGUE_COLOR_HIGHLIGHT);
}



float rogue_Slider()
{
	if(!currentParent) return 0;

	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_SLIDER)
	{
		current->type = ROGUE_SLIDER;
	
		current->data.f[0] = 0;
		current->data.b[4] = false;
	}
	
	ROGUE_STYLE_APPLY(&sliderDefaultStyle);

	return current->data.f[0]; 
}

#endif /* ROGUE_SLIDER_H */
