#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_rectDefaultStyle =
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



void Rect_draw(rogue_Node* current)
{	
	ROGUE_DRAW_RECT(
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			ROGUE_NODE_DATA.c[0]);
}



void rogue_Rect(Color color)
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_RECT))
	{
		ROGUE_NODE_RESET(ROGUE_RECT);
	}
	
	ROGUE_NODE_DATA.c[0] = color;

	ROGUE_NODE_STYLE(&rogue_rectDefaultStyle);
}


#endif /* ROGUE_RECT_H */
