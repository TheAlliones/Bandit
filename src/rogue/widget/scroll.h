#ifndef ROGUE_SCROLL_H
#define ROGUE_SCROLL_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_hScrollDefaultStyle =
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
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

rogue_Style rogue_vScrollDefaultStyle =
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
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Scroll_preDraw(rogue_Node* current)
{
	if(ROGUE_NODE_CHILDRENCOUNT < 1) return;

	int32 diff = ROGUE_NODE_CSIZE_PRIMARY - ROGUE_NODE_SIZE_PRIMARY;

	if(diff <= 0) return;
	
	int32 offset = diff * ROGUE_NODE_DATA.f[0];

	if(ROGUE_NODE_DIRECTION)
	{
		current->relation.firstChild->layout.y -= offset;
	}
	else
	{
		current->relation.firstChild->layout.x -= offset;
	}

}


void rogue_HScroll_begin(float scroll)
{		
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SCROLL))
	{
		ROGUE_NODE_RESET(ROGUE_SCROLL);
    }
	ROGUE_NODE_DATA.f[0] = scroll;
    
	ROGUE_NODE_STYLE(&rogue_hScrollDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
}

void rogue_VScroll_begin(float scroll)
{	
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
	
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SCROLL))
	{
		ROGUE_NODE_RESET(ROGUE_SCROLL);
		
    }
	ROGUE_NODE_DATA.f[0] = scroll;

	ROGUE_NODE_STYLE(&rogue_vScrollDefaultStyle);

	ROGUE_WINDOW_NODE_GOTO_CHILD();
}

void rogue_Scroll_end()
{
	if(ROGUE_WINDOW_NODE_INVALIDPARENT(ROGUE_SCROLL)) return;

	ROGUE_WINDOW_NODE_GOTO_PARENT();
}

#endif /* ROGUE_SCROLL_H */
