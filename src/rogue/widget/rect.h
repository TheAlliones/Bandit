#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_RECT
#define ROGUE_RECT 0
#endif /* ROGUE_RECT */

void Rect_layout(uint32* width, uint32* height)
{
	ROGUE_NODE_LAYOUT_WIDTH_SET(*width);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(*height);
}

void Rect_update()
{

}

void Rect_draw()
{
	Color* data = ROGUE_NODE_DATA_COLOR(0);

	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, ROGUE_NODE_LAYOUT_WIDTH, ROGUE_NODE_LAYOUT_HEIGHT, 5, *data);
}

void Rect_set(Color color)
{
	if(ROGUE_NODE_TYPE != ROGUE_RECT)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_RECT);
	
		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);
	}

	ROGUE_NODE_DATA_COLOR_SET(0,color);
}

#endif /* ROGUE_RECT_H */
