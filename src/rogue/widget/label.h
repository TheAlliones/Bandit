#ifndef ROGUE_LABEL_H
#define ROGUE_LABEL_H

#include "widget.h"
#include "../../base.h"
#include "../colors.h"

#include <string.h>

#ifndef ROGUE_LABEL
#define ROGUE_LABEL 0
#endif /* ROGUE_LABEL */

#define ROGUE_LABEL_SIZE 0.05f


void Label_layout(uint32* width, uint32* height)
{		
	uint32 charHeight = MIN(*height,ROGUE_WINDOW_HEIGHT*ROGUE_LABEL_SIZE);
	
	char* data = ROGUE_NODE_DATA_POINTER;

	uint32 length = strlen(data);

	uint32 lWidth = length * charHeight/2;
	uint32 lHeight = charHeight;

	ROGUE_NODE_LAYOUT_WIDTH_SET(lWidth);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(lHeight);

	*width = lWidth;
	*height = lHeight;
}

void Label_update()
{

}

void Label_draw()
{		
	char* data = ROGUE_NODE_DATA_POINTER;
	
	ROGUE_DRAW_TEXT(ROGUE_XPTR, ROGUE_YPTR, ROGUE_NODE_LAYOUT_HEIGHT, ROGUE_COLOR_TEXT, data);
}

void Label_set(char* text)
{
	if(ROGUE_NODE_TYPE !=  ROGUE_LABEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_LABEL);	
		
		ROGUE_NODE_LAYOUT_X_SET(0);
		ROGUE_NODE_LAYOUT_Y_SET(0);
	}

	ROGUE_NODE_DATA_POINTER_SET(text);
}

#endif /* ROGUE_LABEL_H */
