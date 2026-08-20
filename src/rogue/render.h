#ifndef ROGUE_RENDER_H
#define ROGUE_RENDER_H

#include "../base.h"
#include "../renderer.h"
#include <stdlib.h>


#define ROGUE_RENDER_INSTRUCTION_DRAWRECT 0
typedef struct Instruction_drawRect
{
	uint32 type;
	int32 depth;
	int32 xPos;
	int32 yPos;
	int32 width;
	int32 height;
	int32 roundness;
	Color color;
} Instruction_drawRect;

#define ROGUE_RENDER_INSTRUCTION_DRAWCIRCLE 1
typedef struct Instruction_drawCiricle
{
	uint32 type;
	int32 depth;
	int32 xPos;
	int32 yPos;
	int32 size;
	Color color;
} Instruction_drawCiricle;

#define ROGUE_RENDER_INSTRUCTION_DRAWTEXT 2
typedef struct Instruction_drawText
{
	uint32 type;
	int32 depth;
	int32 xPos;
	int32 yPos;
	int32 size;
	Color color;
	char* text;
} Instruction_drawText;

#define ROGUE_RENDER_INSTRUCTION_MODIFYPOSITION 3
typedef struct Instruction_modifyPosition
{
	uint32 type;
	int32 xOffset;
	int32 yOffset;
} Instruction_modifyPosition;

int32 xPtr = 0;
int32 yPtr = 0;

uint32 renderDepth = 0;

uint32* renderQueue = NULL;
uint32* renderQueuePtr = NULL;
uint32 renderQueueInstructionCount = 0;


void renderBegin(RenderContext* ctx)
{
	if(renderQueue == NULL) renderQueue = malloc(KiB(16));
	renderQueuePtr = renderQueue;
	renderQueueInstructionCount = 0;
	renderDepth = RenderContext_getDepth(ctx);
}

void renderEnd(RenderContext* ctx)
{
	if(!renderQueue) return;

	int32 xOffset = 0;
	int32 yOffset = 0;

	renderQueuePtr = renderQueue;
	
	while(renderQueueInstructionCount > 0)
	{
		if(*renderQueuePtr == ROGUE_RENDER_INSTRUCTION_DRAWRECT)
		{
			Instruction_drawRect* instr = (Instruction_drawRect*) renderQueuePtr;
			
			RenderContext_drawRectExD(ctx, instr->depth, instr->xPos + xOffset, instr->yPos + yOffset, instr->width, instr->height, instr->roundness, instr->color);
			
			renderQueuePtr = (uint32*) (instr+1);
		}
		else if(*renderQueuePtr == ROGUE_RENDER_INSTRUCTION_DRAWCIRCLE)
		{
			Instruction_drawCiricle* instr = (Instruction_drawCiricle*) renderQueuePtr;

			RenderContext_drawCircleD(ctx, instr->depth, instr->xPos + xOffset, instr->yPos + yOffset, instr->size, instr->color);

			renderQueuePtr = (uint32*) (instr+1);
		}
		else if(*renderQueuePtr == ROGUE_RENDER_INSTRUCTION_DRAWTEXT)
		{
			Instruction_drawText* instr = (Instruction_drawText*) renderQueuePtr;
			
			RenderContext_drawTextExD(ctx, instr->depth, instr->xPos + xOffset, instr->yPos + yOffset, instr->size, instr->color, instr->text);

			renderQueuePtr = (uint32*) (instr+1);
		}
		else if(*renderQueuePtr == ROGUE_RENDER_INSTRUCTION_MODIFYPOSITION)
		{
			Instruction_modifyPosition* instr = (Instruction_modifyPosition*) renderQueuePtr;
			
			xOffset += instr->xOffset;
			yOffset += instr->yOffset;

			renderQueuePtr = (uint32*) (instr+1);
		}
		renderQueueInstructionCount--;
	}

	RenderContext_skipDepth(ctx, renderDepth - RenderContext_getDepth(ctx));
}


#define ROGUE_XPTR xPtr

#define ROGUE_XPTR_SET(value) do{xPtr = value;}while(0)

#define ROGUE_XPTR_ADD(value) do{xPtr += value;}while(0)

#define ROGUE_YPTR yPtr

#define ROGUE_YPTR_SET(value) do{yPtr = value;}while(0)

#define ROGUE_YPTR_ADD(value) do{yPtr += value;}while(0)

#define ROGUE_DRAW_DEPTH renderDepth

#define ROGUE_DRAW_DEPTH_SKIP() do{renderDepth++;}while(0)

#define ROGUE_DRAW_INSTRUCTION renderQueuePtr;

#define ROGUE_DRAW_RECT_D(d,x,y,w,h,r,c) do{\
	Instruction_drawRect* instr = (Instruction_drawRect*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWRECT;\
	instr->depth = (d);\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->width = (w);\
	instr->height = (h);\
	instr->roundness = (r);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)

#define ROGUE_DRAW_RECT(x,y,w,h,r,c) do{\
	Instruction_drawRect* instr = (Instruction_drawRect*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWRECT;\
	instr->depth = renderDepth;\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->width = (w);\
	instr->height = (h);\
	instr->roundness = (r);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	renderDepth++;\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)



#define ROGUE_DRAW_CIRCLE_D(d,x,y,s,c) do{\
	Instruction_drawCiricle* instr = (Instruction_drawCiricle*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWCIRCLE;\
	instr->depth = (d);\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->size = (s);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)

#define ROGUE_DRAW_CIRCLE(x,y,s,c) do{\
	Instruction_drawCiricle* instr = (Instruction_drawCiricle*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWCIRCLE;\
	instr->depth = renderDepth;\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->size = (s);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	renderDepth++;\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)



#define ROGUE_DRAW_TEXT_D(d,x,y,s,c,t) do{\
	Instruction_drawText* instr = (Instruction_drawText*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWTEXT;\
	instr->depth = (d);\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->size = (s);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	instr->text = (t);\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)

#define ROGUE_DRAW_TEXT(x,y,s,c,t) do{\
	Instruction_drawText* instr = (Instruction_drawText*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_DRAWTEXT;\
	instr->depth = renderDepth;\
	instr->xPos = (x);\
	instr->yPos = (y);\
	instr->size = (s);\
	instr->color[0] = (c)[0];\
	instr->color[1] = (c)[1];\
	instr->color[2] = (c)[2];\
	instr->color[3] = (c)[3];\
	instr->text = (t);\
	renderDepth++;\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)



#define ROGUE_DRAW_OFFSET(x,y) do{\
	Instruction_modifyPosition* instr = (Instruction_modifyPosition*) renderQueuePtr;\
	instr->type = ROGUE_RENDER_INSTRUCTION_MODIFYPOSITION;\
	instr->xOffset = (x);\
	instr->yOffset = (y);\
	renderQueueInstructionCount++;\
	renderQueuePtr = (uint32*)(instr + 1);\
}while(0)

#define ROGUE_DRAW_OFFSET_P(p,x,y) do{\
	Instruction_modifyPosition* instr = (Instruction_modifyPosition*) p;\
	instr->type = ROGUE_RENDER_INSTRUCTION_MODIFYPOSITION;\
	instr->xOffset = (x);\
	instr->yOffset = (y);\
}while(0)



#endif /* ROGUE_RENDER_H */
