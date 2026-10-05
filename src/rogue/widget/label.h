#ifndef ROGUE_LABEL_H
#define ROGUE_LABEL_H

#include "../internal.h"
#include "../helper.h"

#include <string.h>



rogue_Style labelDefaultStyle =
{
	.width.value = 1000,
	.width.type = ROGUE_SIZE_RELATIVE,
	.width.wrap = false,
	
	.height.value = 16,
	.height.type = ROGUE_SIZE_PIXEL,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Label_draw(rogue_Node* current)
{		
	ROGUE_DRAW_TEXT(
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_HEIGHT,
			ROGUE_COLOR_TEXT,
			ROGUE_NODE_DATA.p[0],
			ROGUE_NODE_DATA.u[2]);
}

void rogue_Label(char* text)
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);

	if(ROGUE_NODE_WRONGTYPE(ROGUE_LABEL))
	{
		ROGUE_NODE_RESET(ROGUE_LABEL);
	}

	uint32 leng = strlen(text);
	
	ROGUE_NODE_DATA.p[0] = text;
	ROGUE_NODE_DATA.u[2] = leng;
	
	ROGUE_NODE_STYLEDATA.relativeFactor = 562 * leng;
	
	ROGUE_NODE_STYLE(&labelDefaultStyle);
}

#endif /* ROGUE_LABEL_H */
