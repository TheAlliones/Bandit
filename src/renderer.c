#include <glad/glad.h>
#include <stdio.h>
#include <math.h>

#include "renderer.h"
#include "arena.h"
#include "base.h"

#define MESH_IMPLEMENTATION
#include "mesh.h"


#define QUEUE_CHANGED(queue) ((queue).changed|| (queue).size != (queue).lastSize)

const char *vertexShaderSource =
#include "shader/rect.vert"
;

const char *fragmentShaderSource =
#include "shader/rect.frag"
;

void RenderQueue_init(MemArena* arena, RenderQueue* queue, uint32 capacity)
{
	queue->instances = MemArena_push(arena, sizeof(RenderInstance) * capacity,true);

	queue->capacity = capacity;
	queue->size = 0;
	queue->lastSize = 0;
	queue->changed = false;
	
}


RenderContext* RenderContext_create(MemArena* arena, uint32 width, uint32 height)
{
	RenderContext* ctx = MemArena_push(arena, sizeof(RenderContext),true);
	
	ctx->width = width;
	ctx->height = height;

	//Queue
	RenderQueue_init(arena, &ctx->queue, 256);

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
	glGetShaderiv(shaderProgram,GL_LINK_STATUS,&success);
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

void RenderContext_destroy(RenderContext* context)
{
	Mesh_delete(context->mesh);
	glDeleteProgram(context->shader);
}

void RenderContext_resize(RenderContext* context, uint32 width, uint32 height)
{
	context->width = width;
	context->height = height;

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

bool32 RenderContext_endDraw(RenderContext* context)
{
	if(!QUEUE_CHANGED(context->queue)) return false;
	
	glClear(GL_COLOR_BUFFER_BIT);
	
	Mesh_bindInstances(context->mesh,
						context->queue.capacity,
						context->queue.instances);


	glUseProgram(context->shader);
	Mesh_drawInstances(context->mesh, context->queue.size);

	context->queue.lastSize = context->queue.size;

	return true;
}

void RenderContext_setClearColor(RenderContext* context, Color color)
{
	(void) context;
	float clearColor[3];
	clearColor[0] = color[0] / 255.0f;
	clearColor[1] = color[1] / 255.0f;
	clearColor[2] = color[2] / 255.0f;

	glClearColor(clearColor[0],clearColor[1],clearColor[2], 1.0f);
}

void RenderContext_drawRectEx(RenderContext* context, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roundness, Color color)
{
	if(context->queue.size >= context->queue.capacity) return;

	RenderInstance* instance = &context->queue.instances[context->queue.size];
	
	if(instance->translation[0] != x || instance->translation[1] != y)
	{
		instance->translation[0] = x;	
		instance->translation[1] = y;
		context->queue.changed = true;
	}
	if(instance->scale[0] != w || instance->scale[1] != h)
	{
		instance->scale[0] = w;	
		instance->scale[1] = h;
		context->queue.changed = true;
	}


	if(instance->color[0] != color[0] || instance->color[1] != color[1] || instance->color[2] != color[2])
	{
		instance->color[0] = color[0];	
		instance->color[1] = color[1];
		instance->color[2] = color[2];	
		context->queue.changed = true;
	}
	if(instance->roundness != roundness)
	{
		instance->roundness = roundness;
		context->queue.changed = true;
	}
	context->queue.size++;
	
}

