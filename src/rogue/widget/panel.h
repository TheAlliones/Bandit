#ifndef ROGUE_PANEL_H
#define ROGUE_PANEL_H

#include "../widgets.h"



rogue_Style panelDefaultStyle =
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



void Panel_draw()
{	
	RenderContext_drawRectEx(window->renderContext,
			current->layout.x, 
			current->layout.y,
			current->layout.width,
			current->layout.height,
			5,
			ROGUE_COLOR_BORDER);
	
	RenderContext_drawRectEx(window->renderContext,
			current->layout.x+2, 
			current->layout.y+2,
			current->layout.width-4,
			current->layout.height-4,
			5,
			ROGUE_COLOR_PRIMARY);

}



void rogue_Panel_begin()
{	
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_PANEL)
	{
		current->type = ROGUE_PANEL;
	}

	ROGUE_STYLE_APPLY(&panelDefaultStyle);

	ROGUE_NODE_GOTO_CHILD();
}

void rogue_Panel_end()
{
	if(!currentParent) return;

	if(currentParent->type != ROGUE_PANEL) return;
	if(!currentParent->relation.parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}

#endif /* ROGUE_PANEL_H */
