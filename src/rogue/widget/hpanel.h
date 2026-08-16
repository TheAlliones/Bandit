#ifndef ROGUE_HPANEL_H
#define ROGUE_HPANEL_H

#include "widget.h"
#include "../../base.h"
#include "../colors.h"

#ifndef ROGUE_HPANEL
#define ROGUE_HPANEL 0
#endif /* ROGUE_HPANEL */

#define ROGUE_HPANEL_OUTER_PADDING 0.005f	
#define ROGUE_HPANEL_INNER_PADDING 0.01f	



void HPanel_draw(uint32* width, uint32* height)
{	
	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 outerPadding = MAX(*width,*height) * ROGUE_HPANEL_OUTER_PADDING;
	uint32 innerPadding = MAX(*width,*height) * ROGUE_HPANEL_INNER_PADDING;

	uint32 availableWidth = *width-2*outerPadding - innerPadding*(ROGUE_NODE_CHILDRENCOUNT - 1);
	uint32 availableHeight = *height-2*outerPadding;

	uint32 usedHeight = 0;

	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, *width, *height, 5, ROGUE_COLOR_SECONDARY);

	ROGUE_XPTR_ADD(outerPadding);
	ROGUE_YPTR_ADD(outerPadding);
	
	uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;

	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth = availableWidth / (childrenCount-c);
		uint32 childHeight = availableHeight;

		ROGUE_NODE_DRAW(&childWidth, &childHeight);
		
		usedHeight = MAX(usedHeight,childHeight);
		availableWidth -= childWidth;

		ROGUE_XPTR_ADD(childWidth);
		ROGUE_XPTR_ADD(innerPadding);
		
		ROGUE_YPTR_SET(sYPtr + outerPadding);

		ROGUE_NODE_GOTO_NEXT();
	}
	
	ROGUE_NODE_GOTO_PARENT();

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);

	*height = usedHeight + 2*outerPadding;
}

void HPanel_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_HPANEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_HPANEL);
	}
}

#endif /* ROGUE_HPANEL_H */
