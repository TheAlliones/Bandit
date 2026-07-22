#ifndef RENDERER_H
#define RENDERER_H

#include "arena.h"
#include "base.h"

typedef struct MemArena MemArena;
typedef struct Mesh Mesh;
typedef struct Shader Shader;
typedef struct Texture Texture;
typedef struct RectRQueue RectRQueue;

typedef struct RenderContext
{
	uint32 width;
	uint32 height;

	Mesh* mesh;
	Shader* rectShader;
	//Shader* textShader;
	Texture* font;

	RectRQueue* rectQueues;

	float clearColor[3];
} RenderContext;


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height);
void RenderContext_destroy(RenderContext* context);

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height);

RectRQueue* RenderContext_addRectQueue(RenderContext* context, MemArena* arena, uint32 capactiy);

void RenderContext_beginDraw(RenderContext* context);
bool32 RenderContext_endDraw(RenderContext* context);

void RenderContext_setClearColor(RenderContext* context, Color color);


void RenderContext_drawRectEx(RenderContext* context, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roundness, Color color);

#define RenderContext_drawCircle(context,x,y,radius,color) RenderContext_drawRectEx((context),((x)-(radius)),((y)-(radius)),(radius)*2,(radius)*2,(radius),color)

//void RenderContext_drawText(RenderContext* context, uint16 x, uint16 y, uint16 size, Color color, const char* text);
//void RenderContext_drawTextQ(RenderContext* context, RenderQueue* queue, uint16 x, uint16 y, uint16 size, Color color, const char* text);

#endif/* RENDERER_H */
