#ifndef ROGUE_VBOX_H
#define ROGUE_VBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_VBOX
#define ROGUE_VBOX 0
#endif /* ROGUE_VBOX */

#define ROGUE_VBOX_INNER_PADDING 0.01f	



void VBox_draw(uint32* width, uint32* height)
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;
	
	uint32 innerPadding = MAX(*width,*height) * ROGUE_VBOX_INNER_PADDING;

	uint32 usedWidth = 0;
	uint32 usedHeight = innerPadding * (MAX(1,childrenCount)-1);

	uint32 availableWidth = *width;
	uint32 availableHeight = *height - usedHeight;
	
	ROGUE_NODE_GOTO_CHILD();
	
	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth = availableWidth;
		uint32 childHeight = availableHeight / (childrenCount-c);

		ROGUE_NODE_DRAW(&childWidth, &childHeight);
		
		usedWidth = MAX(usedWidth,childWidth);
		usedHeight += childHeight;

		availableHeight -= childHeight;
		
		ROGUE_XPTR_SET(sXPtr);
		
		ROGUE_YPTR_ADD(childHeight);
		ROGUE_YPTR_ADD(innerPadding);

		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);

	*width = usedWidth;
	*height = usedHeight;
}

void VBox_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_VBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_VBOX);
	}
}

#endif /* ROGUE_VBOX_H */
