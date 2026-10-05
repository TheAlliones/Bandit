#ifndef ROGUE_CHECKBOX_H
#define ROGUE_CHECKBOX_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_checkBoxDefaultStyle =
{
	.width.value = 1000,
	.width.type = ROGUE_SIZE_RELATIVE,
	.width.wrap = false,
	
	.height.value = 30,
	.height.type = ROGUE_SIZE_PERCENT_WINDOW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 5,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_CENTER,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};



void CheckBox_draw(rogue_Node* current)
{		
	if(ROGUE_MOUSE_BUTTON_PRESSED)
	{		
		if((ROGUE_MOUSE_X >= ROGUE_NODE_X) && 
		   (ROGUE_MOUSE_Y >= ROGUE_NODE_Y) &&
	       (ROGUE_MOUSE_X <= ROGUE_NODE_XEND) &&
		   (ROGUE_MOUSE_Y <= ROGUE_NODE_YEND))
		{
			if(ROGUE_NODE_DATA.b[4])
			{
				*((bool32*)ROGUE_NODE_DATA.p[0]) = !*((bool32*)ROGUE_NODE_DATA.p[0]);
			}
			else
			{
				ROGUE_NODE_DATA.b[0] = !ROGUE_NODE_DATA.b[0];
			}
		}
	}

	if(ROGUE_NODE_DATA.b[4])
	{
		if(*((bool32*)ROGUE_NODE_DATA.p[0]))
		{	
			ROGUE_DRAW_CIRCLE_CD(
					ROGUE_NODE_X + ROGUE_NODE_PADDING,
					ROGUE_NODE_Y + ROGUE_NODE_PADDING,
					ROGUE_NODE_WIDTH/2 - ROGUE_NODE_PADDING,
					ROGUE_COLOR_TEXT);
		}
	}
	else
	{
		if(ROGUE_NODE_DATA.b[0])
		{
			ROGUE_DRAW_CIRCLE_CD(
					ROGUE_NODE_X + ROGUE_NODE_PADDING,
					ROGUE_NODE_Y + ROGUE_NODE_PADDING,
					ROGUE_NODE_WIDTH/2 - ROGUE_NODE_PADDING,
					ROGUE_COLOR_TEXT);
		}
	}

	ROGUE_DRAW_RECT(
		ROGUE_NODE_X,
		ROGUE_NODE_Y,
		ROGUE_NODE_WIDTH,
		ROGUE_NODE_HEIGHT,
		3,
		ROGUE_COLOR_BORDER);

}



bool32 rogue_CheckBox()
{
	if(!ROGUE_WINDOW_NODE_PARENT) return false;
	
	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_CHECKBOX))
	{
		ROGUE_NODE_RESET(ROGUE_CHECKBOX);
		
		ROGUE_NODE_DATA.b[0] = false;
	}
	
	ROGUE_NODE_DATA.b[4] = false;
	
	ROGUE_NODE_STYLE(&rogue_checkBoxDefaultStyle);
	return ROGUE_NODE_DATA.b[0];
}

void rogue_CheckBox_R(bool32* value)
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;
		
	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_CHECKBOX))
	{
		ROGUE_NODE_RESET(ROGUE_CHECKBOX);
	}

	ROGUE_NODE_DATA.p[0] = value;
	ROGUE_NODE_DATA.b[4] = true;
	
	ROGUE_NODE_STYLE(&rogue_checkBoxDefaultStyle);
}


#endif /* ROGUE_BUTTON_H */
