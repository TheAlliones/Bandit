#include "renderer.h"
#include "arena.h"
#include "base.h"

#include <cglm/cglm.h>
#include <glad/glad.h>
#include <math.h>


#define MESH_IMPLEMENTATION
#include "mesh.h"

#define SHADER_IMPLEMENTATION
#include "shader.h"

#define TEXTURE_IMPLEMENTATION
#include "texture.h"

#define RQUEUE_IMPLEMENTATION
#include "rqueue.h"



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
	RenderContext_addRectQueue(ctx,arena, 256);

	//Mesh
	ctx->mesh = Mesh_createQuad(arena);

	//Texture
	ctx->font = Texture_createFromBitMapFile(arena,128,128, "assets/BanditFont.bf");
	

	// Shader
	ctx->rectShader = Shader_create(arena, rectVSource, rectFSource);
	//ctx->textShader = Shader_create(arena, textVSource, textFSource);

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
		RectRQueue_destroy(queue);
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
	//Shader_setProjection(ctx->textShader, (float*) projection);
}

RectRQueue* RenderContext_addRectQueue(RenderContext* ctx, MemArena* arena, uint32 capactiy)
{
	RectRQueue* queue = RectRQueue_create(arena, capactiy);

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

void RenderContext_beginDraw(RenderContext* ctx)
{
	RectRQueue* queue = ctx->rectQueues;
	while(queue)
	{
		RectRQueue_reset(queue);
		queue = queue->next;
	}
}

bool32 RenderContext_endDraw(RenderContext* ctx)
{
	glClear(GL_COLOR_BUFFER_BIT);
	RectRQueue* queue = ctx->rectQueues;
	while(queue)
	{
		RectRQueue_bind(queue);
		
		Shader_use(ctx->rectShader);
		
		Mesh_drawInstances(ctx->mesh,queue->size);
		

		queue = queue->next;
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

void RenderContext_drawRectEx(RenderContext* context, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roundness, Color color)
{
	RectRQueue_addRect(context->rectQueues,x,y,w,h,roundness,color);
}

