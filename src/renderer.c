#include <glad/glad.h>
#include <stdio.h>
#include <math.h>

#include "renderer.h"
#include "arena.h"
#include "base.h"
#include "mesh.h"


const char *vertexShaderSource =
#include "shader/rect.vert"
;

const char *fragmentShaderSource =
#include "shader/rect.frag"
;

void RenderQueue_init(MemArena* arena, RenderQueue* queue, uint32 capacity)
{
	queue->instances = MemArena_push(arena, sizeof(RenderInstance) * capacity);

	queue->capacity = capacity;
	queue->size = 0;
	queue->lastSize = 0;
	queue->changed = false;
	
}


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height)
{
	RenderContext* ctx = MemArena_push(arena, sizeof(RenderContext));
	
	//Queue
	RenderQueue_init(arena, &ctx->queue, 64);

	//Mesh
	ctx->mesh = Mesh_createQuad(arena, ctx->queue.capacity);

	// Shader 
	int32 success;

	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader,1,&vertexShaderSource,NULL);
	glCompileShader(vertexShader);
	glGetShaderiv(vertexShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		char message[1024];
		glGetShaderInfoLog(vertexShader,1024,NULL,message);
		printf("Failed To Compile Vertex Shader!\n");
		printf("%s\n",message);

	}

	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader,1,&fragmentShaderSource,NULL);
	glCompileShader(fragmentShader);	
	glGetShaderiv(fragmentShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		char message[1024];
		glGetShaderInfoLog(fragmentShader,1024,NULL,message);
		printf("Failed To Compile Fragement Shader!\n");
		printf("%s\n",message);
	}

	uint32 shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram,vertexShader);
	glAttachShader(shaderProgram,fragmentShader);
	glLinkProgram(shaderProgram);
	glGetShaderiv(fragmentShader,GL_LINK_STATUS,&success);
	if(!success)
	{
		printf("Failed To Link Shader Program!\n");
	}	

	ctx->shader = shaderProgram;

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	
	RenderContext_resize(ctx,width,height);

	return ctx;
}

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height)
{
	glViewport(0,0,width,height);

	mat4 projection;
	glm_ortho(0.0f, (float) width, (float) height, 0.0f, -1.0f, 1.0f, projection);	

	glUseProgram(context->shader);
	int32 uProjectionLocation = glGetUniformLocation(context->shader,"u_projection");	
	glUniformMatrix4fv(uProjectionLocation, 1, GL_FALSE, (float*) projection);	
	glUseProgram(0);

}

void RenderContext_beginDraw(RenderContext* context)
{
	context->queue.size = 0;
	context->queue.changed = false;
}

void RenderContext_endDraw(RenderContext* context)
{
	if(context->queue.changed
	|| context->queue.size != context->queue.lastSize)
	{
		Mesh_bindInstances(context->mesh,
							context->queue.capacity,
							(float*) context->queue.instances);
	}

	glUseProgram(context->shader);
	Mesh_drawInstances(context->mesh, context->queue.size);
	
	context->queue.lastSize = context->queue.size;

}

void RenderContext_drawRect(RenderContext* context, vec2 pos, vec2 scale)
{
	if(context->queue.size >= context->queue.capacity) return;

	RenderInstance* instance = &context->queue.instances[context->queue.size];

	if(!glm_vec2_eqv_eps(pos, instance->translation))
	{
		glm_vec2_copy(pos, instance->translation);
		context->queue.changed = true;
	}

	if(!glm_vec2_eqv_eps(scale, instance->scale))
	{
		glm_vec2_copy(scale, instance->scale);
		context->queue.changed = true;
	}
	context->queue.size++;
	
}

