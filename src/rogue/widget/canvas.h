#ifndef ROGUE_CANVAS_H
#define ROGUE_CANVAS_H

#include "../internal.h"
#include "../helper.h"



rogue_Style canvasDefaultStyle =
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



void Canvas_draw()
{
	ROGUE_DRAW_RECT(	
			ROGUE_NODE_X,
			ROGUE_NODE_Y,
			ROGUE_NODE_WIDTH,
			ROGUE_NODE_HEIGHT,
			5,
			ROGUE_NODE_DATA.c[2]);

	if(ROGUE_NODE_DATA.p[0])
		((rogue_CanvasDrawFunc) ROGUE_NODE_DATA.p[0])(ROGUE_NODE_WIDTH, ROGUE_NODE_HEIGHT);
}



void rogue_Canvas(rogue_CanvasDrawFunc drawFunc, Color clearColor)
{
	if(ROGUE_NODE_NOPARENT) return;

	ROGUE_NODE_MAKE_NEXT();
		
	if(ROGUE_NODE_WRONGTYPE(ROGUE_BUTTON))
	{
		ROGUE_NODE_RESET(ROGUE_BUTTON);
	}	
	
	ROGUE_NODE_DATA.p[0] = drawFunc;

	ROGUE_NODE_DATA.c[2][0] = clearColor[0];
	ROGUE_NODE_DATA.c[2][1] = clearColor[1];
	ROGUE_NODE_DATA.c[2][2] = clearColor[2];
	ROGUE_NODE_DATA.c[2][3] = clearColor[3];
	
	ROGUE_NODE_STYLE(&canvasDefaultStyle);
}


void rogue_Canvas_drawRect(int32 x, int32 y, uint32 width, uint32 height, uint32 roundness, Color color)
{
	ROGUE_DRAW_RECT(
			x + ROGUE_NODE_X, 
			y + ROGUE_NODE_Y,
			width,
			height,
			roundness,
			color);
}

void rogue_Canvas_drawCircle(int32 x, int32 y, uint32 size, Color color)
{
	ROGUE_DRAW_CIRCLE(
			x + ROGUE_NODE_X, 
			y + ROGUE_NODE_Y,
			size,
			color);
}

#endif /* ROGUE_CANVAS_H */
