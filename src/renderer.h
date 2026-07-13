#ifndef RENDERER_H
#define RENDERER_H

#include <cglm/cglm.h>

#include "arena.h"
#include "base.h"


typedef struct Mesh Mesh;


typedef uint8 Color[3];

typedef struct RenderInstance
{
	uint16 translation[2];
	uint16 scale[2];
	uint8 color[3];
	uint16 roundness;
} RenderInstance;

typedef struct RenderQueue
{
	RenderInstance* instances;
	uint32 capacity;
	uint32 size;
	uint32 lastSize;
	bool32 changed;
} RenderQueue;

typedef struct RenderContext
{
	Mesh* mesh;
	uint32 shader;
	RenderQueue queue;
	float clearColor[3];
} RenderContext;


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height);
void RenderContext_destroy(RenderContext* context);

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height);

void RenderContext_beginDraw(RenderContext* context);
void RenderContext_endDraw(RenderContext* context);

void RenderContext_setClearColor(RenderContext* context, Color color);  
void RenderContext_clearWindow(RenderContext* context);

void RenderContext_drawRectEx(RenderContext* context, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roudness, Color color);
#define RenderContext_drawCircle(context,x,y,scale,color) RenderContext_drawRectEx((context),(x),(y),(scale),(scale),(scale)/2,color)

#endif/* RENDERER_H */
