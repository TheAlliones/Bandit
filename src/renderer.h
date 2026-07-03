#ifndef RENDERER_H
#define RENDERER_H

#include "arena.h"
#include "base.h"

typedef struct renderContext
{
	uint32 vao;
	uint32 shader;
} renderContext;

renderContext* renderContext_create(memArena* arena, uint32 width, uint32 height);

void renderContext_resize(renderContext* context, uint32 width, uint32 height);


void drawRect(renderContext* context, int16 x, int16 y, int16 w, int16 h);

#endif/* RENDERER_H */
