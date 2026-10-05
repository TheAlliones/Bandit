#ifndef ROGUE_PANEL_H
#define ROGUE_PANEL_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_panelDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Panel_draw(rogue_Node* current)
{	
#define ROGUE_PANEL_BORDER 2

	ROGUE_DRAW_RECT(
			ROGUE_NODE_X + ROGUE_PANEL_BORDER,
			ROGUE_NODE_Y + ROGUE_PANEL_BORDER,
			ROGUE_NODE_WIDTH - ROGUE_PANEL_BORDER*2,
			ROGUE_NODE_HEIGHT - ROGUE_PANEL_BORDER*2,
			5,
			ROGUE_COLOR_PRIMARY);

	ROGUE_DRAW_RECT(
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			ROGUE_COLOR_BORDER);
}



void rogue_Panel_begin()
{	
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
		
	if(ROGUE_NODE_WRONGTYPE(ROGUE_PANEL))
	{
		ROGUE_NODE_RESET(ROGUE_PANEL);
	}

	ROGUE_NODE_STYLE(&rogue_panelDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
}

void rogue_Panel_end()
{
	if(ROGUE_WINDOW_NODE_INVALIDPARENT(ROGUE_PANEL)) return;

	ROGUE_WINDOW_NODE_GOTO_PARENT();
}

#endif /* ROGUE_PANEL_H */
