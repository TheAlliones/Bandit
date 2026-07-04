#ifndef RENDERER_H
#define RENDERER_H

#include "arena.h"
#include "base.h"

typedef struct mesh
{
	uint32 vao;
	uint32 vbo;
	uint32 mbo;
} Mesh;


typedef struct RenderContext
{
	Mesh mesh;
	uint32 shader;
} RenderContext;


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height);

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height);


void drawRect(RenderContext* context, int16 x, int16 y, int16 w, int16 h);

#endif/* RENDERER_H */
