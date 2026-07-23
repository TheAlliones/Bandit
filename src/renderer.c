#include "renderer.h"
#include "arena.h"
#include "base.h"
#include "rqueue.h"

#include <cglm/cglm.h>
#include <glad/glad.h>
#include <math.h>
#include <string.h>

#define MESH_IMPLEMENTATION
#include "mesh.h"

#define SHADER_IMPLEMENTATION
#include "shader.h"

#define TEXTURE_IMPLEMENTATION
#include "texture.h"




const char *rectVSource =
#include "shader/rect.vert"
;

const char *rectFSource =
#include "shader/rect.frag"
;

const char *textVSource =
#include "shader/text.vert"
;

const char *textFSource =
#include "shader/text.frag"
;

RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height)
{
	RenderContext* ctx = MemArena_push(arena, sizeof(RenderContext),true);
	
	ctx->width = width;
	ctx->height = height;
	//Queue
	RenderContext_addRectQueue(ctx, arena, 256);
	RenderContext_addTextQueue(ctx, arena, 256);

	//Mesh
	ctx->mesh = Mesh_createQuad(arena);

	//Texture
	ctx->font = Texture_createFromBitMapFile(arena,128,128, "assets/BanditFont.bf");
	
	// Shader
	ctx->rectShader = Shader_create(arena, rectVSource, rectFSource);
	ctx->textShader = Shader_create(arena, textVSource, textFSource);

	RenderContext_resize(ctx,width,height);

	return ctx;
}

void RenderContext_destroy(RenderContext* ctx)
{
	Mesh_destroy(ctx->mesh);
	Shader_destroy(ctx->rectShader);

	RectRQueue* queue = ctx->rectQueues;
	while(queue)
	{
		RQueue_destroy(queue);
		queue = queue->next;
	}

}

void RenderContext_resize(RenderContext* ctx, uint32 width, uint32 height)
{
	ctx->width = width;
	ctx->height = height;

	glViewport(0,0,width,height);

	mat4 projection;
	glm_ortho(0.0f, (float) width, (float) height, 0.0f, -1.0f, 1.0f, projection);	
	
	Shader_setProjection(ctx->rectShader, (float*)projection);
	Shader_setProjection(ctx->textShader, (float*) projection);
}

RectRQueue* RenderContext_addRectQueue(RenderContext* ctx, MemArena* arena, uint32 capactiy)
{
	RectRQueue* queue;
	RQueue_create(arena, queue, RectRQueue, RectInstance, capactiy);

	if(!ctx->rectQueues)
	{
		ctx->rectQueues = queue;
	}
	else
	{
		RectRQueue* cq = ctx->rectQueues;
		while(cq->next) queue = queue->next;
		cq->next = queue;
	}

	return queue;
}
TextRQueue* RenderContext_addTextQueue(RenderContext* ctx, MemArena* arena, uint32 capactiy)
{
	TextRQueue* queue;
	RQueue_create(arena, queue, TextRQueue, TextInstance, capactiy);

	if(!ctx->textQueues)
	{
		ctx->textQueues = queue;
	}
	else
	{
		TextRQueue* cq = ctx->textQueues;
		while(cq->next) queue = queue->next;
		cq->next = queue;
	}

	return queue;
}


void RenderContext_beginDraw(RenderContext* ctx)
{
	RectRQueue* queue = ctx->rectQueues;
	while(queue)
	{
		RQueue_reset(queue);
		queue = queue->next;
	}
}

bool32 RenderContext_endDraw(RenderContext* ctx)
{
	bool32 changed = false;
	RectRQueue* rqueue = ctx->rectQueues;
	TextRQueue* tqueue = ctx->textQueues;

	while(rqueue)
	{
		if(RQueue_changed(rqueue)) changed = true;
		rqueue = rqueue->next;
	}
	while(tqueue)
	{
		if(RQueue_changed(tqueue)) changed = true;
		tqueue = tqueue->next;
	}

	if(!changed) return false;
	
	glClear(GL_COLOR_BUFFER_BIT);
	
	rqueue = ctx->rectQueues;
	tqueue = ctx->textQueues;
	while(rqueue)
	{
		RQueue_bind(rqueue, RectInstance);
		
		Shader_use(ctx->rectShader);
		
		Mesh_drawInstances(ctx->mesh, rqueue->size);
		
		rqueue = rqueue->next;
	}
	while(tqueue)
	{
		RQueue_bind(tqueue, TextInstance);
	
		Texture_bind(ctx->font, 0);
		Shader_use(ctx->textShader);
		
		Mesh_drawInstances(ctx->mesh,tqueue->size);

		tqueue = tqueue->next;
	}
	return true;
}

void RenderContext_setClearColor(RenderContext* ctx, Color color)
{
	(void) ctx;
	float clearColor[3];
	clearColor[0] = color[0] / 255.0f;
	clearColor[1] = color[1] / 255.0f;
	clearColor[2] = color[2] / 255.0f;

	glClearColor(clearColor[0],clearColor[1],clearColor[2], 1.0f);
}

void RenderContext_drawRectEx(RenderContext* ctx, int32 x, int32 y, uint32 w, uint32 h, uint32 roundness, Color color)
{
	RectRQueue_addRect(ctx->rectQueues,x,y,w,h,roundness,color);
}

void RenderContext_drawTextEx(RenderContext* ctx, int32 x, int32 y, uint32 size, Color color, char* text)
{
  do {
    uint32 length = strlen(text);
    uint32 pices = (length + 3) / 4;
    uint32 letterIndex = 0;
    for (uint32 i = 0; i < pices; ++i) {
      int32 xPos = (x) + (i * 4 * (size));
      uint32 width = (size) * 4;
      if ((ctx->textQueues)->size >= (ctx->textQueues)->capacity)
        return;
      TextInstance *instance =
          &((TextInstance *)((ctx->textQueues) + 1))[(ctx->textQueues)->size];
      if (instance->translation[0] != xPos || instance->translation[1] != (y)) {
        instance->translation[0] = (xPos);
        instance->translation[1] = (y);
        (ctx->textQueues)->changed = 1;
      }
      if (instance->scale[0] != width || instance->scale[1] != (size)) {
        instance->scale[0] = width;
        instance->scale[1] = (size);
        (ctx->textQueues)->changed = 1;
      }
      if (instance->color[0] != (color)[0] ||
          instance->color[1] != (color)[1] ||
          instance->color[2] != (color)[2] ||
          instance->color[3] != (color)[3]) {
        instance->color[0] = (color)[0];
        instance->color[1] = (color)[1];
        instance->color[2] = (color)[2];
        instance->color[3] = (color)[3];
        (ctx->textQueues)->changed = 1;
      }
      for (uint32 j = 0; j < 4; ++j) {
        char letter = (letterIndex < length) ? (text)[letterIndex++] : ' ';
        if (instance->text[j] != letter)
          instance->text[j] = letter;
      }
      (ctx->textQueues)->size++;
    }
  } while (0);
}
