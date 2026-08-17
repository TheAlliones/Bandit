#ifndef ROGUE_PANEL_H
#define ROGUE_PANEL_H

#include "widget.h"
#include "../colors.h"
#include "../../base.h"

#ifndef ROGUE_PANEL
#define ROGUE_PANEL 0
#endif /* ROGUE_PANEL */

#define ROGUE_PANEL_PADDING 0.02f	

void Panel_draw(uint32* width, uint32* height)
{	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_PANEL_PADDING;
	
	uint32 savedDepth = ROGUE_DRAW_DEPTH;
	ROGUE_DRAW_DEPTH_SKIP();
	
	uint32 pWidth = 2*padding;
	uint32 pHeight = 2*padding;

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

		pWidth += childWidth;
		pHeight += childHeight;
	}

	*width = pWidth;
	*height = pHeight;
	
	ROGUE_DRAW_RECT_D(savedDepth, ROGUE_XPTR, ROGUE_YPTR, pWidth, pHeight, 5, ROGUE_COLOR_SECONDARY);
}

void Panel_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_PANEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_PANEL);
	}

}

#endif /* ROGUE_PANEL_H */
