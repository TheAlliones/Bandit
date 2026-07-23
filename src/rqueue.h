#ifndef RQUEUE_H
#define RQUEUE_H

#include "base.h"


typedef struct RectRQueue RectRQueue;
typedef struct TextRQueue TextRQueue;

#define RQueue_create(arena, queue, queueType,instanceType, capactiy)do{\
	queue = MemArena_push(arena, sizeof(queueType) + sizeof(instanceType) * capactiy, false);\
	queue->capacity = capactiy;\
	queue->size = 0;\
	queue->lastSize = 0;\
	queue->changed = true;\
	queue->next = NULL;\
	uint32 ssbo;\
	glGenBuffers(1,&ssbo);\
	glBindBuffer(GL_SHADER_STORAGE_BUFFER,ssbo);\
	glBufferData(\
    	GL_SHADER_STORAGE_BUFFER,\
    	capactiy * sizeof(instanceType),\
		queue+1,\
		GL_DYNAMIC_DRAW\
    );\
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);\
	queue->ssbo = ssbo;\
}while(0)


#define RQueue_destroy(queue) do{\
	glDeleteBuffers(1,&(queue)->ssbo);\
}while(0)

#define RQueue_reset(queue) do{\
	(queue)->lastSize = (queue)->size;\
	(queue)->changed = false;\
	(queue)->size = 0;\
}while(0)\

#define RQueue_bind(queue, instanceType) do{\
	if(RQueue_changed(queue))\
	{\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, (queue)->ssbo);\
		glBufferSubData(\
    		GL_SHADER_STORAGE_BUFFER,\
   			0,\
  		 	(queue)->size * sizeof(instanceType),\
 		  	(queue)+1);\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);\
	}\
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, (queue)->ssbo);\
}while(0)


#define RQueue_changed(queue) ((queue)->changed || (queue)->size != (queue)->lastSize)

typedef struct RectInstance
{
	int32 translation[2];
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


#define RectRQueue_addRect(queue, x, y, w, h, roundness, color) do{\
	if(queue->size >= queue->capacity) return;\
	RectInstance* instance = &((RectInstance*) (queue+1))[queue->size];\
	if(instance->translation[0] != x || instance->translation[1] != y)\
	{\
		instance->translation[0] = x;\
		instance->translation[1] = y;\
		queue->changed = true;\
	}\
	if(instance->scale[0] != w || instance->scale[1] != h)\
	{\
		instance->scale[0] = w;\
		instance->scale[1] = h;\
		queue->changed = true;\
	}\
	if(instance->roundness != roundness)\
	{\
		instance->roundness = roundness;\
		queue->changed = true;\
	}\
	if(instance->color[0] != color[0] || instance->color[1] != color[1] || instance->color[2] != color[2] || instance->color[3] != color[3])\
	{\
		instance->color[0] = color[0];\
		instance->color[1] = color[1];\
		instance->color[2] = color[2];\
		instance->color[3] = color[3];\
		queue->changed = true;\
	}\
	queue->size++;\
}while(0)

typedef struct TextInstance
{
	int32 translation[2];
	uint32 scale[2];
	uint8 color[4];
	uint8 text[4];
} TextInstance;

typedef struct TextRQueue
{
	uint32 capacity;
	uint32 size;
	uint32 lastSize;
	bool32 changed;
	uint32 ssbo;
	TextRQueue* next;
} TextRQueue;

#define TextRQueue_addText(queue, x, y, size, color, text) do{\
	if(queue->size >= queue->capacity) return;\
	TextInstance* instance = &((TextInstance*) (queue+1))[queue->size];\
	if(instance->translation[0] != x || instance->translation[1] != y)\
	{\
		instance->translation[0] = x;\
		instance->translation[1] = y;\
		queue->changed = true;\
	}\
	if(instance->scale[0] != size*4 || instance->scale[1] != size)\
	{\
		instance->scale[0] = size*4;\
		instance->scale[1] = size;\
		queue->changed = true;\
	}\
	if(instance->color[0] != color[0] || instance->color[1] != color[1] || instance->color[2] != color[2] || instance->color[3] != color[3])\
	{\
		instance->color[0] = color[0];\
		instance->color[1] = color[1];\
		instance->color[2] = color[2];\
		instance->color[3] = color[3];\
		queue->changed = true;\
	}\
	if(instance->text[0] != text[0] || instance->text[1] != text[1] || instance->text[2] != text[2] || instance->text[3] != text[3])\
	{\
		instance->text[0] = text[0];\
		instance->text[1] = text[1];\
		instance->text[2] = text[2];\
		instance->text[3] = text[3];\
		queue->changed = true;\
	}\
	queue->size++;\
}while(0)


#endif /* RQUEUE_H */
