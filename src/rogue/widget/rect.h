#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "../internal.h"
#include "../helper.h"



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
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			ROGUE_NODE_DATA.c[0]);
}



void rogue_Rect(Color color)
{
	if(ROGUE_NODE_NOPARENT) return;

	ROGUE_NODE_MAKE_NEXT();

	if(ROGUE_NODE_WRONGTYPE(ROGUE_BUTTON))
	{
		ROGUE_NODE_RESET(ROGUE_BUTTON);
	}
	
	ROGUE_NODE_DATA.c[0][0] = color[0];
	ROGUE_NODE_DATA.c[0][1] = color[1];
	ROGUE_NODE_DATA.c[0][2] = color[2];
	ROGUE_NODE_DATA.c[0][3] = color[3];

	ROGUE_NODE_STYLE(&rectDefaultStyle);
}


#endif /* ROGUE_RECT_H */
