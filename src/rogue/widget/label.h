#ifndef ROGUE_LABEL_H
#define ROGUE_LABEL_H

#include "../../base.h"
#include "../widget.h"
#include "../colors.h"

#include <string.h>

#ifndef ROGUE_LABEL
#define ROGUE_LABEL 0
#endif /* ROGUE_LABEL */

#define ROGUE_LABEL_SIZE 0.05f


void Label_draw(uint32* width, uint32* height, uint32 parentWidth, uint32 parentHeight)
{		
	(void) width;
	(void) parentWidth;

	uint32 widgetHeight = MIN(*height,parentHeight*ROGUE_LABEL_SIZE);
	
	char* data = ROGUE_NODE_CURRENT_DATA;

	ROGUE_DRAW_TEXT(ROGUE_XPTR, ROGUE_YPTR, widgetHeight, ROGUE_COLOR_TEXT, data);

	*height = widgetHeight;

}

void Label_set(const char* text)
{
	uint32 length = strlen(text)+1;
	char* data;

	if(ROGUE_NODE_CURRENT_TYPE !=  ROGUE_LABEL)
	{
		ROGUE_NODE_CURRENT_TYPE_SET(ROGUE_LABEL);
		ROGUE_NODE_CURRENT_DATA_NEW(data, length);
		memcpy(data, text, length);
		return;
	}
	
	data = ROGUE_NODE_CURRENT_DATA_OLD;
	uint32 oldLength = strlen(data)+1;
	
	if(oldLength != length) 
	{
		ROGUE_NODE_CURRENT_DATA_NEW(data, length);
		memcpy(data,text,length);
		return;
	}

	if(!strcmp(data,text)) memcpy(data,text,length);
	ROGUE_NODE_CURRENT_DATA_KEEP();
}

#endif /* ROGUE_LABEL_H */
