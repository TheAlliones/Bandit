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


void Label_draw(uint32* width, uint32* height)
{		
	uint32 charHeight = MIN(*height,ROGUE_WINDOW_HEIGHT*ROGUE_LABEL_SIZE);
	
	char* data = ROGUE_NODE_DATA_POINTER;

	ROGUE_DRAW_TEXT(ROGUE_XPTR, ROGUE_YPTR, charHeight, ROGUE_COLOR_TEXT, data);
	
	uint32 length = strlen(data);

	*width = length * charHeight/2;
	*height = charHeight;
}

void Label_set(char* text)
{
	if(ROGUE_NODE_TYPE !=  ROGUE_LABEL)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_LABEL);
	}

	ROGUE_NODE_DATA_POINTER_SET(text);
}

#endif /* ROGUE_LABEL_H */
