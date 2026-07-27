#ifndef ROGUE_RECT_H
#define ROGUE_RECT_H

#include "../../base.h"
#include "../widget.h"

#ifndef ROGUE_RECT
#define ROGUE_RECT 0
#endif /* ROGUE_RECT */



void Rect_draw(uint32* width, uint32* height, uint32 parentWidth, uint32 parentHeight)
{
	(void) parentWidth;
	(void) parentHeight;

	Color* data = ROGUE_NODE_CURRENT_DATA;

	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, *width, *height, 5, &data);
}

void Rect_set(Color color)
{
	Color* data;

	if(ROGUE_NODE_CURRENT_TYPE != ROGUE_RECT)
	{
		ROGUE_NODE_CURRENT_TYPE_SET(ROGUE_RECT);
		ROGUE_NODE_CURRENT_DATA_NEW(data, sizeof(Color));
		*data[0] = color[0];
		*data[1] = color[1];
		*data[2] = color[2];
		*data[3] = color[3];
		return;
	}
	
	data = ROGUE_NODE_CURRENT_DATA_OLD;
	*data[0] = color[0];
	*data[1] = color[1];
	*data[2] = color[2];
	*data[3] = color[3];
	ROGUE_NODE_CURRENT_DATA_KEEP();
}

#endif /* ROGUE_RECT_H */
