#ifndef ROGUE_SPACE_H
#define ROGUE_SPACE_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_hSpaceDefaultStyle =
{	
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,

	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,

	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

rogue_Style rogue_vSpaceDefaultStyle =
{	
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,

	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,

	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void rogue_hSpace()
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SPACE))
	{
		ROGUE_NODE_RESET(ROGUE_SPACE);
	}

	ROGUE_NODE_STYLE(&rogue_hSpaceDefaultStyle);
}

void rogue_vSpace()
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SPACE))
	{
		ROGUE_NODE_RESET(ROGUE_SPACE);
	}

	ROGUE_NODE_STYLE(&rogue_vSpaceDefaultStyle);
}

#endif /* ROGUE_SPACE_H */
