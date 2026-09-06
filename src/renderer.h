#ifndef RENDERER_H
#define RENDERER_H

#include "arena.h"
#include "base.h"

typedef struct MemArena MemArena;
typedef struct Mesh Mesh;
typedef struct Shader Shader;
typedef struct Texture Texture;
typedef struct RectRQueue RectRQueue;
typedef struct TextRQueue TextRQueue;

typedef struct RenderContext
{
	uint32 width;
	uint32 height;
	bool32 sizeChanged;

	Mesh* mesh;
	Shader* rectShader;
	Shader* textShader;
	Texture* font;

	RectRQueue* rectQueues;
	TextRQueue* textQueues;
	
	uint32 currentDepth;

	float clearColor[3];
} RenderContext;


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height);
void RenderContext_destroy(RenderContext* context);

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height);

RectRQueue* RenderContext_addRectQueue(RenderContext* context, MemArena* arena, uint32 capactiy);
TextRQueue* RenderContext_addTextQueue(RenderContext* context, MemArena* arena, uint32 capactiy);

void RenderContext_beginDraw(RenderContext* context);
bool32 RenderContext_endDraw(RenderContext* context);

void RenderContext_setClearColor(RenderContext* context, Color color);

#define RenderContext_getDepth(context) (context)->currentDepth
#define RenderContext_skipDepth(context, amount) do{(context)->currentDepth += (amount);}while(0)

void RenderContext_drawRectEx(RenderContext* context, int32 x, int32 y, uint32 w, uint32 h, uint32 roundness, Color color);
void RenderContext_drawRectExD(RenderContext* context, uint32 depth, int32 x, int32 y, uint32 w, uint32 h, uint32 roundness, Color color);

#define RenderContext_drawCircle(context,x,y,radius,color) RenderContext_drawRectEx((context),((x)-(radius)),((y)-(radius)),(radius)*2,(radius)*2,(radius),color)
#define RenderContext_drawCircleD(context,depth,x,y,radius,color) RenderContext_drawRectExD((context),(depth),((x)-(radius)),((y)-(radius)),(radius)*2,(radius)*2,(radius),color)

void RenderContext_drawTextEx(RenderContext* context, int32 x, int32 y, uint32 size, Color color, char* text);
void RenderContext_drawTextExD(RenderContext* context, uint32 depth, int32 x, int32 y, uint32 size, Color color, char* text);

#endif/* RENDERER_H */
