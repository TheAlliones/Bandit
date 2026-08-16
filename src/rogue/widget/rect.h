#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_RECT
#define ROGUE_RECT 0
#endif /* ROGUE_RECT */



void Rect_draw(uint32* width, uint32* height)
{
	Color* data = ROGUE_NODE_DATA_COLOR(0);

	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, *width, *height, 5, *data);
}

void Rect_set(Color color)
{
	if(ROGUE_NODE_TYPE != ROGUE_RECT)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_RECT);
	}

	ROGUE_NODE_DATA_COLOR_SET(0,color);
}

#endif /* ROGUE_RECT_H */
