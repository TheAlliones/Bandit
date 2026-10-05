#ifndef ROGUE_BUTTON_H
#define ROGUE_BUTTON_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_buttonDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,
	
	.grow = 10,
	.padding = 10,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_CENTER,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};



void Button_draw(rogue_Node* current)
{		
	if(ROGUE_MOUSE_BUTTON_PRESSED)
	{		
		if((ROGUE_MOUSE_X >= ROGUE_NODE_X) && 
		   (ROGUE_MOUSE_Y >= ROGUE_NODE_Y) &&
	       (ROGUE_MOUSE_X <= ROGUE_NODE_XEND) &&
		   (ROGUE_MOUSE_Y <= ROGUE_NODE_YEND))
		{
			ROGUE_NODE_DATA.b[0] = true;
			ROGUE_NODE_DATA.b[1] = true;
		}
	}
	else
	{
		ROGUE_NODE_DATA.b[1] = false;
	}

	if(ROGUE_MOUSE_BUTTON_UP)
	{
		ROGUE_NODE_DATA.b[0] = false;
	}

	ROGUE_DRAW_RECT_D(
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			(ROGUE_NODE_DATA.b[0] ?
				ROGUE_COLOR_BORDER : 
				ROGUE_COLOR_HIGHLIGHT));
}



bool32 rogue_Button_begin()
{
	if(!ROGUE_WINDOW_NODE_PARENT) return false;
	
	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_BUTTON))
	{
		ROGUE_NODE_RESET(ROGUE_BUTTON);
		
		ROGUE_NODE_DATA.b[0] = false;
		ROGUE_NODE_DATA.b[1] = false;
	}

	bool32 value = 	ROGUE_NODE_DATA.b[1];
	
	ROGUE_NODE_STYLE(&rogue_buttonDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
	
	return value;
}

void rogue_Button_end()
{	
	if(ROGUE_WINDOW_NODE_INVALIDPARENT(ROGUE_BUTTON)) return;

	ROGUE_WINDOW_NODE_GOTO_PARENT();
}

#endif /* ROGUE_BUTTON_H */
