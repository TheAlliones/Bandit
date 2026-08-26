#ifndef ROGUE_VBOX_H
#define ROGUE_VBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_VBOX
#define ROGUE_VBOX 0
#endif /* ROGUE_VBOX */

#define ROGUE_VBOX_PADDING 0.01f	


void VBox_layout(uint32* width, uint32* height)
{	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_VBOX_PADDING;

	uint32 usedWidth = 0;
	uint32 usedHeight = padding * (MAX(1,childrenCount)-1);

	uint32 availableWidth = *width;
	uint32 availableHeight = *height - usedHeight;
	
	ROGUE_NODE_GOTO_CHILD();
	
	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth = availableWidth;
		uint32 childHeight = availableHeight / (childrenCount-c);

		ROGUE_NODE_LAYOUT(&childWidth, &childHeight);
		
		usedWidth = MAX(usedWidth,childWidth);
		usedHeight += childHeight;

		availableHeight -= childHeight;
		
		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_NODE_LAYOUT_WIDTH_SET(usedWidth);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(usedHeight);

	*width = usedWidth;
	*height = usedHeight;
}


void VBox_update()
{		
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_VBOX_PADDING;

	if(childrenCount <= 0) return;

	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{
		ROGUE_NODE_UPDATE();
		
		ROGUE_XPTR_SET(sXPtr);
		
		ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_HEIGHT);
		ROGUE_YPTR_ADD(padding);
	
		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();	

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);
}



void VBox_draw()
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_VBOX_PADDING;

	ROGUE_NODE_GOTO_CHILD();
	
	for(uint32 c = 0; c < childrenCount; ++c)
	{
		ROGUE_NODE_DRAW();
		
		ROGUE_XPTR_SET(sXPtr);
		
		ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_HEIGHT);
		ROGUE_YPTR_ADD(padding);

		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);
}

void VBox_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_VBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_VBOX);	

		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);
	}
}

#endif /* ROGUE_VBOX_H */
