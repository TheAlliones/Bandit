#ifndef ROGUE_CANVAS_H
#define ROGUE_CANVAS_H

#include "../internal.h"
#include "../helper.h"



rogue_Style rogue_canvasDefaultStyle =
{	
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,

	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,

	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};



void Canvas_draw(rogue_Node* current)
{
	if(ROGUE_NODE_DATA.p[0])
		((rogue_CanvasDrawFunc) ROGUE_NODE_DATA.p[0])(ROGUE_NODE_WIDTH, ROGUE_NODE_HEIGHT);

	ROGUE_DRAW_RECT(	
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			ROGUE_NODE_DATA.c[2]);
	
}



void rogue_Canvas(rogue_CanvasDrawFunc drawFunc, Color clearColor)
{
	if(!ROGUE_WINDOW_NODE_PARENT) return;

	rogue_Node* current;
	ROGUE_WINDOW_NODE_MAKE_NEXT(current);
		
	if(ROGUE_NODE_WRONGTYPE(ROGUE_CANVAS))
	{
		ROGUE_NODE_RESET(ROGUE_CANVAS);
	}	
	
	ROGUE_NODE_DATA.p[0] = drawFunc;

	ROGUE_NODE_DATA.c[2] = clearColor;
	
	ROGUE_NODE_STYLE(&rogue_canvasDefaultStyle);
}


void rogue_Canvas_drawRect(int32 x, int32 y, uint32 width, uint32 height, uint32 roundness, Color color)
{
	ROGUE_DRAW_RECT(
			x + 0, 
			y + 0,
			width,
			height,
			roundness,
			color);
}

void rogue_Canvas_drawCircle(int32 x, int32 y, uint32 size, Color color)
{
	ROGUE_DRAW_CIRCLE(
			x + 0, 
			y + 0,
			size,
			color);
}

#endif /* ROGUE_CANVAS_H */
