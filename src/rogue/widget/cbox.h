#ifndef ROGUE_CBOX_H
#define ROGUE_CBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_CBOX
#define ROGUE_CBOX 0
#endif /* ROGUE_CBOX */

void CBox_draw(uint32* width, uint32* height)
{	
	if(ROGUE_NODE_CHILDRENCOUNT < 1)
	{
		*width = 0;
		*height = 0;
		return;
	}

	bool32 horizontal = ROGUE_NODE_DATA_BOOL(0);
	bool32 vertical = ROGUE_NODE_DATA_BOOL(1);
	
	uint32* offset = ROGUE_DRAW_INSTRUCTION;
	ROGUE_DRAW_OFFSET(0, 0);

	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;

	uint32 childWidth = *width;
	uint32 childHeight = *height;

	ROGUE_NODE_GOTO_CHILD();
	
	ROGUE_NODE_DRAW(&childWidth, &childHeight);

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);

	int32 xOff = 0; 
	int32 yOff = 0; 


	if(horizontal) xOff = (*width - childWidth)/2;
	else *width = childWidth;

	if(vertical) yOff = (*height - childHeight)/2;
	else *height = childHeight;
	
	ROGUE_DRAW_OFFSET_P(offset, xOff, yOff);
}

void CBox_set(bool32 horizontal, bool32 vertical)
{
	if(ROGUE_NODE_TYPE != ROGUE_CBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_CBOX);
	}
	ROGUE_NODE_DATA_BOOL_SET(0, horizontal);
	ROGUE_NODE_DATA_BOOL_SET(1, vertical);
}

#endif /* ROGUE_CBOX_H */
