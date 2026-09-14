#ifndef ROGUE_LABEL_H
#define ROGUE_LABEL_H

#include "../widgets.h"

#include <string.h>

rogue_Style labelDefaultStyle =
{
	.width.value = 1000,
	.width.type = ROGUE_SIZE_RELATIVE,
	.width.wrap = false,
	
	.height.value = 50,
	.height.type = ROGUE_SIZE_PERCENT_WINDOW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Label_draw()
{		
	char* data = current->data.p[0];
	
	RenderContext_drawTextEx(window->renderContext,
			current->layout.x,
			current->layout.y,
			current->layout.height,
			ROGUE_COLOR_TEXT,
			data);
}

void rogue_Label(char* text)
{
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();

	if(current->type !=  ROGUE_LABEL)
	{
		current->type = ROGUE_LABEL;	
	}

	current->data.p[0] = text;
	current->styleData.relativeFactor = 500 * strlen(text);
	
	ROGUE_STYLE_APPLY(&labelDefaultStyle);
}

#endif /* ROGUE_LABEL_H */
