#ifndef ROGUE_BUTTON_H
#define ROGUE_BUTTON_H

#include "../widgets.h"



rogue_Style buttonDefaultStyle =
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



void Button_draw()
{		
	if(ROGUE_MOUSE_PRESSED(0))
	{		
		if((ROGUE_MOUSE_X() >= current->layout.x) && 
		   (ROGUE_MOUSE_Y() >= current->layout.y) &&
	       (ROGUE_MOUSE_X() <= current->layout.x + (int32) current->layout.width) &&
		   (ROGUE_MOUSE_Y() <= current->layout.y + (int32) current->layout.height))
		{
			current->data.b[0] = true;
			current->data.b[1] = true;
		}
	}
	else
	{
		current->data.b[1] = false;
	}

	if(ROGUE_MOUSE_UP(0))
	{
		current->data.b[0] = false;
	}

	ROGUE_DRAW_RECT(
			current->layout.x,
			current->layout.y,
			current->layout.width,
			current->layout.height,
			5,
			(current->data.b[0] ?
				ROGUE_COLOR_BORDER : 
				ROGUE_COLOR_HIGHLIGHT));
}



bool32 rogue_Button_begin()
{
	if(!currentParent) return false;

	ROGUE_NODE_MAKE_NEXT();
	
	if(ROGUE_NODE_TYPE != ROGUE_BUTTON)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_BUTTON);
		
		current->data.b[0] = true;
		current->data.b[1] = true;
	}

	bool32 value = 	current->data.b[1];
	
	current->style = &buttonDefaultStyle;

	ROGUE_NODE_GOTO_CHILD();
	
	return value;
}

void rogue_Button_end()
{	
	if(!currentParent) return;

	if(currentParent->type != ROGUE_BUTTON) return;
	if(!currentParent->relation.parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}

#endif /* ROGUE_BUTTON_H */
