#ifndef ROGUE_HBOX_H
#define ROGUE_HBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_HBOX
#define ROGUE_HBOX 0
#endif /* ROGUE_HBOX */

#define ROGUE_HBOX_PADDING 0.01f	


void HBox_layout(uint32* width, uint32* height)
{	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_HBOX_PADDING;

	uint32 usedWidth = padding * (MAX(1,childrenCount)-1);
	uint32 usedHeight = 0;

	uint32 availableWidth = *width - usedWidth;
	uint32 availableHeight = *height;
	
	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth = availableWidth / (childrenCount-c);
		uint32 childHeight = availableHeight;

		ROGUE_NODE_LAYOUT(&childWidth, &childHeight);
		
		usedWidth += childWidth;
		usedHeight = MAX(usedHeight, childHeight);

		availableWidth -= childWidth;

		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();
	
	ROGUE_NODE_LAYOUT_WIDTH_SET(usedWidth);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(usedHeight);
	
	*height = usedHeight;
	*width = usedWidth;
}


void HBox_update()
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;

	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_HBOX_PADDING;
	
	if(childrenCount <= 0) return;

	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{
		ROGUE_NODE_UPDATE();
			
		ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_WIDTH);
		ROGUE_XPTR_ADD(padding);
		
		ROGUE_YPTR_SET(sYPtr);
	
		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();	

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);
}


void HBox_draw()
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_HBOX_PADDING;
	
	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{
		ROGUE_NODE_DRAW();
		
		ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_WIDTH);
		ROGUE_XPTR_ADD(padding);
		
		ROGUE_YPTR_SET(sYPtr);

		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();
	
	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);
}

void HBox_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_HBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_HBOX);	
		
		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);
	}
}

#endif /* ROGUE_HBOX_H */
