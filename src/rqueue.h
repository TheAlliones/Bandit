#ifndef RQUEUE_H
#define RQUEUE_H

#include "base.h"


typedef struct MemArena MemArena;
typedef struct RectRQueue RectRQueue;


typedef struct RectInstance
{
	uint32 translation[2];
	uint32 scale[2];
	uint8 color[4];
	uint32 roundness;
} RectInstance;

typedef struct RectRQueue
{
	uint32 capacity;
	uint32 size;
	uint32 lastSize;
	bool32 changed;
	uint32 ssbo;
	RectRQueue* next;
} RectRQueue;


RectRQueue* RectRQueue_create(MemArena* arena, uint32 capactiy);
void RectRQueue_destroy(RectRQueue* queue);

void RectRQueue_reset(RectRQueue* queue);
void RectRQueue_addRect(RectRQueue* queue, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roundness, Color color);

void RectRQueue_bind(RectRQueue* queue);

#endif /* RQUEUE_H */

//#define RQUEUE_IMPLEMENTATION
#ifdef RQUEUE_IMPLEMENTATION

#include "arena.h"
#include "glad/glad.h"
#include <stdio.h>

RectRQueue* RectRQueue_create(MemArena* arena, uint32 capactiy)
{
	RectRQueue* queue = MemArena_push(arena, sizeof(RectRQueue) + sizeof(RectInstance) * capactiy, false);

	queue->capacity = capactiy;
	queue->size = 0;
	queue->lastSize = 0;
	queue->changed = true;
	queue->next = NULL;

	uint32 ssbo;
	glGenBuffers(1,&ssbo);
	glBindBuffer(GL_SHADER_STORAGE_BUFFER,ssbo);

	glBufferData(
    	GL_SHADER_STORAGE_BUFFER,
    	capactiy * sizeof(RectInstance),
		queue+1,
		GL_DYNAMIC_DRAW
    );

	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
	
	queue->ssbo = ssbo;

	return queue;
}

void RectRQueue_destroy(RectRQueue* queue)
{
	glDeleteBuffers(1,&queue->ssbo);
}


void RectRQueue_reset(RectRQueue* queue)
{
	queue->lastSize = queue->size;
	queue->changed = false;
	queue->size = 0;
}

void RectRQueue_addRect(RectRQueue* queue, uint16 x, uint16 y, uint16 w, uint16 h, uint16 roundness, Color color)
{
	if(queue->size >= queue->capacity) return;
	RectInstance* instance = &((RectInstance*) (queue+1))[queue->size];

	if(instance->translation[0] != x || instance->translation[1] != y)
	{
		instance->translation[0] = x;
		instance->translation[1] = y;
		queue->changed = true;
	}
	if(instance->scale[0] != w || instance->scale[1] != h)
	{
		instance->scale[0] = w;
		instance->scale[1] = h;
		queue->changed = true;
	}
	if(instance->roundness != roundness)
	{
		instance->roundness = roundness;
		queue->changed = true;
	}
	if(instance->color[0] != color[0] || instance->color[1] != color[1] || instance->color[2] != color[2] || instance->color[3] != color[3])
	{
		instance->color[0] = color[0];
		instance->color[1] = color[1];
		instance->color[2] = color[2];
		instance->color[3] = color[3];
		queue->changed = true;
	}
	queue->size++;
}


void RectRQueue_bind(RectRQueue* queue)
{
	if(queue->changed || queue->size != queue->lastSize)
	{
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, queue->ssbo);

		glBufferSubData(
    		GL_SHADER_STORAGE_BUFFER,
   			0,
  		 	queue->size * sizeof(RectInstance),
 		  	queue+1);

		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);
		printf("Rebind SSBO, size = %u\n",queue->size);
	}

	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, queue->ssbo);

}


#endif /* RQUEUE_IMPLEMENTATION */


