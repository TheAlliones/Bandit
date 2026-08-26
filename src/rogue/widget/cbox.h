#ifndef ROGUE_CBOX_H
#define ROGUE_CBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_CBOX
#define ROGUE_CBOX 0
#endif /* ROGUE_CBOX */

void CBox_layout(uint32* width, uint32* height)
{	
	if(ROGUE_NODE_CHILDRENCOUNT < 1)
	{
		*width = 0;
		*height = 0;
		return;
	}

	bool32 horizontal = ROGUE_NODE_DATA_BOOL(0);
	bool32 vertical = ROGUE_NODE_DATA_BOOL(1);
	
	uint32 childWidth = *width;
	uint32 childHeight = *height;

	ROGUE_NODE_GOTO_CHILD();
	
	ROGUE_NODE_LAYOUT(&childWidth, &childHeight);

	ROGUE_NODE_GOTO_PARENT();

	if(horizontal)
	{
		ROGUE_NODE_LAYOUT_X_SET((*width - childWidth)/2);
		ROGUE_NODE_LAYOUT_WIDTH_SET(*width);
	}
	else
	{
		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_WIDTH_SET(childWidth);
		*width = childWidth;
	}

	if(vertical)
	{
		ROGUE_NODE_LAYOUT_Y_SET((*height - childHeight)/2);
		ROGUE_NODE_LAYOUT_HEIGHT_SET(*height);
	}
	else
	{
		ROGUE_NODE_LAYOUT_Y_SET(0);
		ROGUE_NODE_LAYOUT_HEIGHT_SET(childHeight);
		*height = childHeight;
	}


}


void CBox_update()
{		
	if(ROGUE_NODE_CHILDRENCOUNT > 0)
	{	
		ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_X);
		ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_Y);
		
		ROGUE_NODE_GOTO_CHILD();
		
		ROGUE_NODE_UPDATE();

		ROGUE_NODE_GOTO_PARENT();	

		ROGUE_XPTR_ADD(-ROGUE_NODE_LAYOUT_X);
		ROGUE_YPTR_ADD(-ROGUE_NODE_LAYOUT_Y);
	}
}


void CBox_draw()
{	
	if(ROGUE_NODE_CHILDRENCOUNT < 1) return;
	
	ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_X);
	ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_Y);
	
	ROGUE_NODE_GOTO_CHILD();
	
	ROGUE_NODE_DRAW();

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_ADD(-ROGUE_NODE_LAYOUT_X);
	ROGUE_YPTR_ADD(-ROGUE_NODE_LAYOUT_Y);
}

void CBox_set(bool32 horizontal, bool32 vertical)
{
	if(ROGUE_NODE_TYPE != ROGUE_CBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_CBOX);
	
		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);
	}
	ROGUE_NODE_DATA_BOOL_SET(0, horizontal);
	ROGUE_NODE_DATA_BOOL_SET(1, vertical);
}

#endif /* ROGUE_CBOX_H */
