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
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_SPACED,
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
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_SPACED,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Scroll_draw()
{
	int32 offset =  ROGUE_NODE_DATA.f[0] * (ROGUE_NODE_CSIZE_SECONDARY - ROGUE_NODE_SIZE_SECONDARY);
	rogue_Node* content = rogueContext->current->relation.firstChild->relation.firstChild;

	if(content && offset > 0)
	{
		if(ROGUE_NODE_DIRECTION)
		{
			content->layout.x -= offset;
		}
		else
		{
			content->layout.y -= offset;
		}
	}
}



#define ROGUE_SCROLL_SETUP(style) {\
	if(ROGUE_NODE_NOPARENT) return;\
	\
	ROGUE_NODE_MAKE_NEXT();\
	\
	if(ROGUE_NODE_WRONGTYPE(ROGUE_SCROLL))\
	{\
		ROGUE_NODE_RESET(ROGUE_SCROLL);\
	}\
	\
	ROGUE_NODE_STYLE(style);\
	\
	float* value = &ROGUE_NODE_DATA.f[0];\
	\
	if(ROGUE_NODE_DIRECTION)\
	{\
		ROGUE_NODE_GOTO_CHILD();\
		rogue_HBox_begin();\
		rogue_Box_end();\
		rogue_Slider_R(value,0.0,1.0);\
	}\
	else\
	{\
		ROGUE_NODE_GOTO_CHILD();\
		rogue_VBox_begin();\
		rogue_Box_end();\
		rogue_Slider_VR(value,0.0,1.0);\
	}\
	\
	ROGUE_NODE_GOTO_PARENT();\
	\
	ROGUE_NODE_GOTO_CHILD();\
	ROGUE_NODE_GOTO_CHILD();\
}


void rogue_HScroll_begin()
{	
	ROGUE_SCROLL_SETUP(&rogue_hScrollDefaultStyle);
}

void rogue_VScroll_begin()
{	
	ROGUE_SCROLL_SETUP(&rogue_vScrollDefaultStyle);
}

void rogue_Scroll_end()
{
	if(ROGUE_NODE_INVALIDPARENT(ROGUE_BOX)) return;
	if(ROGUE_NODE_INVALIDPARENTPARENT(ROGUE_SCROLL)) return;

	ROGUE_NODE_GOTO_PARENT();
	ROGUE_NODE_GOTO_PARENT();
}

#endif /* ROGUE_SCROLL_H */
