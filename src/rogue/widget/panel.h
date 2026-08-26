#ifndef ROGUE_PANEL_H
#define ROGUE_PANEL_H

#include "widget.h"
#include "../colors.h"
#include "../../base.h"

#ifndef ROGUE_PANEL
#define ROGUE_PANEL 0
#endif /* ROGUE_PANEL */

#define ROGUE_PANEL_PADDING 0.02f	

void Panel_layout(uint32* width, uint32* height)
{	
	uint32 padding = MIN(ROGUE_WINDOW_WIDTH,ROGUE_WINDOW_HEIGHT) * ROGUE_PANEL_PADDING;
	
	uint32 pWidth = 2*padding;
	uint32 pHeight = 2*padding;

	if(ROGUE_NODE_CHILDRENCOUNT > 0)
	{	
		uint32 childWidth = *width - 2*padding;
		uint32 childHeight = *height - 2*padding;

		ROGUE_NODE_GOTO_CHILD();
		
		ROGUE_NODE_LAYOUT(&childWidth, &childHeight);

		ROGUE_NODE_GOTO_PARENT();

		pWidth += childWidth;
		pHeight += childHeight;
	}

	ROGUE_NODE_LAYOUT_X_SET(padding);
	ROGUE_NODE_LAYOUT_Y_SET(padding);

	ROGUE_NODE_LAYOUT_WIDTH_SET(pWidth);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(pHeight);

	*width = pWidth;
	*height = pHeight;
}

void Panel_update()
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
void Panel_draw()
{	
	uint32 savedDepth = ROGUE_DRAW_DEPTH;
	ROGUE_DRAW_DEPTH_SKIP();
	
	if(ROGUE_NODE_CHILDRENCOUNT > 0)
	{			
		ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_X);
		ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_Y);
		
		ROGUE_NODE_GOTO_CHILD();
		
		ROGUE_NODE_DRAW();

		ROGUE_NODE_GOTO_PARENT();
	
		ROGUE_XPTR_ADD(-ROGUE_NODE_LAYOUT_X);
		ROGUE_YPTR_ADD(-ROGUE_NODE_LAYOUT_Y);
	}

	ROGUE_DRAW_RECT_D(savedDepth, ROGUE_XPTR, ROGUE_YPTR, ROGUE_NODE_LAYOUT_WIDTH, ROGUE_NODE_LAYOUT_HEIGHT, 5, ROGUE_COLOR_SECONDARY);
}

void Panel_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_PANEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_PANEL);
	}
}

#endif /* ROGUE_PANEL_H */
