#ifndef ROGUE_BOX_H
#define ROGUE_BOX_H

#include "../widgets.h"



rogue_Style hboxDefaultStyle =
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

rogue_Style vboxDefualtStyle =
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
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_BOX)
	{
		current->type = ROGUE_BOX;	
	}
	
	if(current->style != &hboxDefaultStyle) current->style = &hboxDefaultStyle;

	ROGUE_NODE_GOTO_CHILD();
}

void rogue_VBox_begin()
{	
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_BOX)
	{
		current->type = ROGUE_BOX;	
	}

	if(current->style != &vboxDefualtStyle) current->style = &vboxDefualtStyle;

	ROGUE_NODE_GOTO_CHILD();
}

void rogue_Box_end()
{
	if(!currentParent) return;

	if(currentParent->type != ROGUE_BOX) return;
	if(!currentParent->relation.parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}
#endif /* ROGUE_BOX_H */
