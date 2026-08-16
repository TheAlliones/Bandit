#ifndef ROGUE_BUTTON_H
#define ROGUE_BUTTON_H

#include "widget.h"
#include "../colors.h"
#include "../../base.h"

#ifndef ROGUE_BUTTON
#define ROGUE_BUTTON 0
#endif /* ROGUE_BUTTON */

#define ROGUE_BUTTON_PADDING 0.01f	

void Button_draw(uint32* width, uint32* height)
{	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_BUTTON_PADDING;
	
	uint32 savedDepth = ROGUE_DRAW_DEPTH;
	ROGUE_DRAW_DEPTH_SKIP();
	
	uint32 bWidth = 2*padding;
	uint32 bHeight = 2*padding;

	if(ROGUE_NODE_CHILDRENCOUNT > 0)
	{	
		uint32 sXPtr = ROGUE_XPTR;
		uint32 sYPtr = ROGUE_YPTR;
	
		uint32 childWidth = *width - 2*padding;
		uint32 childHeight = *height - 2*padding;

		ROGUE_XPTR_ADD(padding);
		ROGUE_YPTR_ADD(padding);

		ROGUE_NODE_GOTO_CHILD();
		
		ROGUE_NODE_DRAW(&childWidth, &childHeight);

		ROGUE_NODE_GOTO_PARENT();

		ROGUE_XPTR_SET(sXPtr);
		ROGUE_YPTR_SET(sYPtr);

		bWidth += childWidth;
		bHeight += childHeight;
	}

	*width = bWidth;
	*height = bHeight;

	if(ROGUE_MOUSE_PRESSED(0))
	{		
		if((ROGUE_MOUSE_X() >= ROGUE_XPTR) && 
		   (ROGUE_MOUSE_Y() >= ROGUE_YPTR) &&
	       (ROGUE_MOUSE_X() <= ROGUE_XPTR + (int32)bWidth) &&
		   (ROGUE_MOUSE_Y() <= ROGUE_YPTR + (int32)bHeight))
		{
			ROGUE_NODE_DATA_BOOL_SET(0, true);
			ROGUE_NODE_DATA_BOOL_SET(1, true);
		}
	}
	else
	{
		ROGUE_NODE_DATA_BOOL_SET(1, false);
	}

	if(ROGUE_MOUSE_UP(0))
	{
		ROGUE_NODE_DATA_BOOL_SET(0, false);
	}

	if(ROGUE_NODE_DATA_BOOL(0))
	{
		ROGUE_DRAW_RECT_D(savedDepth, ROGUE_XPTR, ROGUE_YPTR, bWidth, bHeight, 5, ROGUE_COLOR_BORDER);
	}
	else
	{
		ROGUE_DRAW_RECT_D(savedDepth, ROGUE_XPTR, ROGUE_YPTR, bWidth, bHeight, 5, ROGUE_COLOR_HIGHLIGHT);
	}
}

bool32 Button_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_BUTTON)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_BUTTON);
		ROGUE_NODE_DATA_BOOL_SET(0, false);
		return false;
	}

	return ROGUE_NODE_DATA_BOOL(1);
}

#endif /* ROGUE_BUTTON_H */
