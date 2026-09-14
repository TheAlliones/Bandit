#ifndef ROGUE_CANVAS_H
#define ROGUE_CANVAS_H

#include "../widgets.h"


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
	RenderContext_drawRectEx(window->renderContext,
			current->layout.x, 
			current->layout.y,
			current->layout.width,
			current->layout.height,
			5,
			current->data.c[2]);

	if(current->data.p[0])
		((rogue_CanvasDrawFunc) current->data.p[0])(current->layout.width,current->layout.height);
}



void rogue_Canvas(rogue_CanvasDrawFunc drawFunc, Color clearColor)
{
	if(!currentParent) return;
	
	ROGUE_NODE_MAKE_NEXT();
	
	if(current->type != ROGUE_CANVAS)
	{
		current->type = ROGUE_CANVAS;
	}
	
	current->data.p[0] = drawFunc;

	current->data.c[2][0] = clearColor[0];
	current->data.c[2][1] = clearColor[1];
	current->data.c[2][2] = clearColor[2];
	current->data.c[2][3] = clearColor[3];
	
	ROGUE_STYLE_APPLY(&canvasDefaultStyle);
}


void rogue_Canvas_drawRect(int32 x, int32 y, uint32 width, uint32 height, uint32 roundness, Color color)
{
	RenderContext_drawRectEx(window->renderContext,
			x + current->layout.x, 
			y + current->layout.y,
			width,
			height,
			roundness,
			color);
}

void rogue_Canvas_drawCircle(int32 x, int32 y, uint32 size, Color color)
{
	RenderContext_drawCircle(window->renderContext,
			x + current->layout.x, 
			y + current->layout.y,
			size,
			color);
}

#endif /* ROGUE_CANVAS_H */
