#ifndef ROGUE_TESTER_H
#define ROGUE_TESTER_H

#include "widget.h"
#include "../../base.h"
#include "../colors.h"

#ifndef ROGUE_TESTER
#define ROGUE_TESTER 0
#endif /* ROGUE_TESTER */

void Tester_layout(uint32* width, uint32* height)
{
	uint32 w = ROGUE_NODE_DATA_UINT(0);
	uint32 h = ROGUE_NODE_DATA_UINT(1);

	ROGUE_NODE_LAYOUT_WIDTH_SET(w);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(h);

	*width = w;
	*height = h;
}

void Tester_draw()
{
	ROGUE_DRAW_RECT(ROGUE_XPTR, ROGUE_YPTR, ROGUE_NODE_LAYOUT_WIDTH, ROGUE_NODE_LAYOUT_HEIGHT, 5, ROGUE_COLOR_BORDER);
	ROGUE_DRAW_RECT(ROGUE_XPTR+5, ROGUE_YPTR+5, ROGUE_NODE_LAYOUT_WIDTH-10, ROGUE_NODE_LAYOUT_HEIGHT-10, 3, ROGUE_COLOR_HIGHLIGHT);
}

void Tester_set(uint32 width, uint32 height)
{
	if(ROGUE_NODE_TYPE != ROGUE_TESTER)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_TESTER);
	}

	ROGUE_NODE_DATA_UINT_SET(0,width);
	ROGUE_NODE_DATA_UINT_SET(1,height);
}

#endif /* ROGUE_TESTER_H */
