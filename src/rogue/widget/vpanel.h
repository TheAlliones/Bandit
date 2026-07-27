#ifndef ROGUE_VPANEL_H
#define ROGUE_VPANEL_H

#include "../../base.h"
#include "../widget.h"
#include "../colors.h"

#ifndef ROGUE_VPANEL
#define ROGUE_VPANEL 0
#endif /* ROGUE_VPANEL */

#define ROGUE_VPANEL_OUTER_PADDING 0.005f	
#define ROGUE_VPANEL_INNER_PADDING 0.01f	



void VPanel_draw(uint32* width, uint32* height, uint32 parentWidth, uint32 parentHeight)
{	
	(void) parentWidth;
	(void) parentHeight;

	uint32 sXPtr = ROGUE_XPTR;
	uint32 sYPtr = ROGUE_YPTR;
	
	uint32 outerPadding = MAX(*width,*height) * ROGUE_VPANEL_OUTER_PADDING;
	uint32 innerPadding = MAX(*width,*height) * ROGUE_VPANEL_INNER_PADDING;

	uint32 availableWidth = *width-2*outerPadding;
	uint32 availableHeight = *height-2*outerPadding - innerPadding*(ROGUE_NODE_CURRENT_CHILDRENCOUNT);

	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_XPTR, *width, *height, 5, ROGUE_COLOR_SECONDARY);

	ROGUE_XPTR_ADD(outerPadding);
	ROGUE_YPTR_ADD(outerPadding);
	
	for(uint32 c = 0; c < ROGUE_NODE_CURRENT_CHILDRENCOUNT; ++c)
	{
		uint32 childWidth = availableWidth;
		uint32 childHeight = availableHeight / (ROGUE_NODE_CURRENT_CHILDRENCOUNT-c);

		ROGUE_NODE_CURRENT_DRAW_CHILD(&childWidth, &childHeight, *width, *height);

		availableHeight -= childHeight;

		ROGUE_XPTR_SET(sXPtr + outerPadding);
		ROGUE_YPTR_ADD(childHeight);
		ROGUE_YPTR_ADD(innerPadding);
	}

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);
}

void VPanel_set()
{
	if(ROGUE_NODE_CURRENT_TYPE != ROGUE_VPANEL)
	{
		ROGUE_NODE_CURRENT_TYPE_SET(ROGUE_VPANEL);
	}
}

#endif /* ROGUE_VPANEL_H */
