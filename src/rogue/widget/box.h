#ifndef ROGUE_BOX_H
#define ROGUE_BOX_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_hboxDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};

rogue_Style rogue_vboxDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};

void rogue_HBox_begin()
{	
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_BOX))
	{
		ROGUE_NODE_RESET(ROGUE_BOX);
    }

    ROGUE_NODE_STYLE(&rogue_hboxDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
}

void rogue_VBox_begin()
{	
	if(!ROGUE_WINDOW_NODE_PARENT) return;
	
	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_BOX))
	{
		ROGUE_NODE_RESET(ROGUE_BOX);
    }

	ROGUE_NODE_STYLE(&rogue_vboxDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
}

void rogue_Box_end()
{
	if(ROGUE_WINDOW_NODE_INVALIDPARENT(ROGUE_BOX)) return;

	ROGUE_WINDOW_NODE_GOTO_PARENT();
}
#endif /* ROGUE_BOX_H */
