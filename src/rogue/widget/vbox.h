#ifndef ROGUE_VBOX_H
#define ROGUE_VBOX_H

#include "widget.h"
#include "../../base.h"

#ifndef ROGUE_VBOX
#define ROGUE_VBOX 0
#endif /* ROGUE_VBOX */

void VBox_layout(uint32* width, uint32* height)
{	
	const uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;

	const uint32 direction = ROGUE_NODE_STYLE_DIRECTION;

	const uint32 padding = ROGUE_WIDGET_CALC_PADDING;
	const uint32 spacing = ROGUE_WIDGET_CALC_SPACING;

	const uint32 totalWidthSpacing  = (direction == ROGUE_STYLE_DIRECTION_HORIZONTAL ? (spacing * (MAX(1,childrenCount)-1)) : 0);
	const uint32 totalHeightSpacing = (direction == ROGUE_STYLE_DIRECTION_VERTICAL   ? (spacing * (MAX(1,childrenCount)-1)) : 0);

	uint32 childrenWidth  = totalWidthSpacing;
	uint32 childrenHeight = totalHeightSpacing;
 
	uint32 availableWidth  = *width  - ((2 * padding) + totalWidthSpacing);
	uint32 availableHeight = *height - ((2 * padding) + totalHeightSpacing);
	
	ROGUE_NODE_GOTO_CHILD();
	
	for(uint32 c = 0; c < childrenCount; ++c)
	{
		uint32 childWidth  = availableWidth  / (direction == ROGUE_STYLE_DIRECTION_HORIZONTAL ? (childrenCount - c) : 1);
		uint32 childHeight = availableHeight / (direction == ROGUE_STYLE_DIRECTION_VERTICAL   ? (childrenCount - c) : 1);

		ROGUE_NODE_LAYOUT(&childWidth, &childHeight);
		
		childrenWidth  = direction == ROGUE_STYLE_DIRECTION_HORIZONTAL  ? (childrenWidth  + childWidth)  : MAX(childrenWidth , childWidth);
		childrenHeight = direction == ROGUE_STYLE_DIRECTION_VERTICAL    ? (childrenHeight + childHeight) : MAX(childrenHeight, childHeight);

		if(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) availableWidth  -= childWidth;
		if(direction == ROGUE_STYLE_DIRECTION_VERTICAL)   availableHeight -= childHeight;
		
		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();

	ROGUE_NODE_LAYOUT_WIDTH_SET(*width);
	ROGUE_NODE_LAYOUT_HEIGHT_SET(*height);

	ROGUE_NODE_LAYOUT_CHILDRENWIDTH_SET(childrenWidth);
	ROGUE_NODE_LAYOUT_CHILDRENHEIGHT_SET(childrenHeight);
}

void VBox_draw()
{		
	const uint32 sXPtr = ROGUE_XPTR;
	const uint32 sYPtr = ROGUE_YPTR;
	
	const uint32 childrenCount = ROGUE_NODE_CHILDRENCOUNT;

	const uint32 direction = ROGUE_NODE_STYLE_DIRECTION;
	const uint32 arrangement = ROGUE_NODE_STYLE_ARRANGEMENT;

	const uint32 minorSize = ROGUE_WIDGET_CALC_MINOR_SIZE();

	const uint32 padding = ROGUE_WIDGET_CALC_PADDING;
	const uint32 spacing = ROGUE_WIDGET_CALC_SPACING;

	const int32 emptySpace = ROGUE_WIDGET_CALC_EMPTY_SPACE(padding);
	const uint32 frontSpace = ROGUE_WIDGET_CALC_FRONT_SPACE(emptySpace, childrenCount);
	const uint32 betweenSpace = ROGUE_WIDGET_CALC_BETWEEN_SPACE(emptySpace, spacing, childrenCount);
	
	ROGUE_XPTR_ADD(padding);
	ROGUE_YPTR_ADD(padding);
		
	if(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ROGUE_XPTR_ADD(frontSpace);
	if(direction == ROGUE_STYLE_DIRECTION_VERTICAL)   ROGUE_YPTR_ADD(frontSpace);

	ROGUE_NODE_GOTO_CHILD();

	for(uint32 c = 0; c < childrenCount; ++c)
	{		
		const uint32 childMinorSize = ROGUE_WIDGET_CALC_MINOR_SIZE();
		const uint32 childFrontSpace = ROGUE_WIDGET_CALC_CHILD_FRONT_SPACE(arrangement, minorSize, childMinorSize, padding);
		
		if(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ROGUE_YPTR_ADD(childFrontSpace);
		if(direction == ROGUE_STYLE_DIRECTION_VERTICAL)   ROGUE_XPTR_ADD(childFrontSpace);

		ROGUE_NODE_DRAW();

		if(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ROGUE_YPTR_SET(sYPtr + padding);
		if(direction == ROGUE_STYLE_DIRECTION_VERTICAL)   ROGUE_XPTR_SET(sXPtr + padding);
			
		if(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ROGUE_XPTR_ADD(ROGUE_NODE_LAYOUT_WIDTH  + betweenSpace);
		if(direction == ROGUE_STYLE_DIRECTION_VERTICAL)   ROGUE_YPTR_ADD(ROGUE_NODE_LAYOUT_HEIGHT + betweenSpace);
		
		ROGUE_NODE_GOTO_NEXT();
	}

	ROGUE_NODE_GOTO_PARENT();	

	ROGUE_XPTR_SET(sXPtr);
	ROGUE_YPTR_SET(sYPtr);

}

void VBox_set()
{
	if(ROGUE_NODE_TYPE != ROGUE_VBOX)
	{
		ROGUE_NODE_TYPE_SET(ROGUE_VBOX);	
	}
}

#endif /* ROGUE_VBOX_H */
