#ifndef ROGUE_VPANEL_H
#define ROGUE_VPANEL_H

#include "widget.h"
#include "../../base.h"
#include "../colors.h"

#ifndef ROGUE_VPANEL
#define ROGUE_VPANEL 0
#endif /* ROGUE_VPANEL */

#define ROGUE_VPANEL_OUTER_PADDING 0.005f	
#define ROGUE_VPANEL_INNER_PADDING 0.01f	



void VPanel_draw(uint32* width, uint32* height)
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 outerPadding = MAX(*width,*height) * ROGUE_VPANEL_OUTER_PADDING;
	uint32 innerPadding = MAX(*width,*height) * ROGUE_VPANEL_INNER_PADDING;

	uint32 availableWidth = *width-2*outerPadding;
	uint32 availableHeight = *height-2*outerPadding - innerPadding*(ROGUE_NODE_CHILDRENCOUNT-1);

	uint32 usedWidth = 0;
	
	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, *width, *height, 5, ROGUE_COLOR_SECONDARY);
	
	ROGUE_XPTR_ADD(outerPadding);
	ROGUE_YPTR_ADD(outerPadding);
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;

	ROGUE_NODE_GOTO_CHILD();
	
	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth = availableWidth;
		uint32 childHeight = availableHeight / (childrenCount-c);

		ROGUE_NODE_DRAW(&childWidth, &childHeight);
		
		usedWidth = MAX(usedWidth,childWidth);
		availableHeight -= childHeight;
		
		ROGUE_XPTR_SET(sXPtr + outerPadding);
		
		ROGUE_YPTR_ADD(childHeight);
		ROGUE_YPTR_ADD(innerPadding);

		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);

	*width = usedWidth + 2* outerPadding;
}

void VPanel_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_VPANEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_VPANEL);
	}
}

#endif /* ROGUE_VPANEL_H */
