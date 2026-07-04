#ifndef RENDERER_H
#define RENDERER_H

#include <cglm/cglm.h>

#include "arena.h"
#include "base.h"


typedef struct Mesh Mesh;

typedef struct RenderInstance
{
	vec2 translation;
	vec2 scale;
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
} RenderContext;


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height);

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height);

void RenderContext_beginDraw(RenderContext* context);
void RenderContext_endDraw(RenderContext* context);

void RenderContext_drawRect(RenderContext* context, vec2 pos, vec2 scale);

#endif/* RENDERER_H */
