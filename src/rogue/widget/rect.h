#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "../widgets.h"


rogue_Style rectDefaultStyle =
{	
	.width.value = 100,
	.width.type = ROGUE_SIZE_PIXEL,
	.width.wrap = false,

	.height.value = 100,
	.height.type = ROGUE_SIZE_PIXEL,
	.height.wrap = false,

	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Rect_draw()
{	
	ROGUE_DRAW_RECT(
			current->layout.x, 
			current->layout.y,
			current->layout.width,
			current->layout.height,
			5,
			current->data.c[0]);
}



void rogue_Rect(Color color)
{
	if(!currentParent) return;
	
	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_RECT)
	{
		current->type = ROGUE_RECT;
	}

	ROGUE_NODE_DATA_COLOR_SET(0,color);

	current->style = &rectDefaultStyle;
}


#endif /* ROGUE_RECT_H */
