#ifndef RQUEUE_H
#define RQUEUE_H

#include "base.h"
#include <string.h>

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


#define RectRQueue_addRect(queue, x, y, w, h, r, c) do{\
	if((queue)->size >= (queue)->capacity) return;\
	RectInstance* instance = &((RectInstance*) ((queue)+1))[(queue)->size];\
	if(instance->translation[0] != (x) || instance->translation[1] != (y))\
	{\
		instance->translation[0] = (x);\
		instance->translation[1] = (y);\
		(queue)->changed = true;\
	}\
	if(instance->scale[0] != (w) || instance->scale[1] != (h))\
	{\
		instance->scale[0] = (w);\
		instance->scale[1] = (h);\
		(queue)->changed = true;\
	}\
	if(instance->roundness!= (r))\
	{\
		instance->roundness = (r);\
		(queue)->changed = true;\
	}\
	if(instance->color[0] != (c)[0] || instance->color[1] != (c)[1] || instance->color[2] != (c)[2] || instance->color[3] != (c)[3])\
	{\
		instance->color[0] = (c)[0];\
		instance->color[1] = (c)[1];\
		instance->color[2] = (c)[2];\
		instance->color[3] = (c)[3];\
		(queue)->changed = true;\
	}\
	(queue)->size++;\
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

#define TextRQueue_addText(queue, x, y, s, c, t) do{\
	if((queue)->size >= (queue)->capacity) return;\
	TextInstance* instance = &((TextInstance*) ((queue)+1))[(queue)->size];\
	if(instance->translation[0] != (x) || instance->translation[1] != (y))\
	{\
		instance->translation[0] = (x);\
		instance->translation[1] = (y);\
		(queue)->changed = true;\
	}\
	if(instance->scale[0] != (s)*4 || instance->scale[1] != (s))\
	{\
		instance->scale[0] = (s)*4;\
		instance->scale[1] = (s);\
		(queue)->changed = true;\
	}\
	if(instance->color[0] != (c)[0] || instance->color[1] != (c)[1] || instance->color[2] != (c)[2] || instance->color[3] != (c)[3])\
	{\
		instance->color[0] = (c)[0];\
		instance->color[1] = (c)[1];\
		instance->color[2] = (c)[2];\
		instance->color[3] = (c)[3];\
		(queue)->changed = true;\
	}\
	if(instance->text[0] != (t)[0] || instance->text[1] != (t)[1] || instance->text[2] != (t)[2] || instance->text[3] != (t)[3])\
	{\
		instance->text[0] = (t)[0];\
		instance->text[1] = (t)[1];\
		instance->text[2] = (t)[2];\
		instance->text[3] = (t)[3];\
		(queue)->changed = true;\
	}\
	(queue)->size++;\
}while(0)

#define TextRQueue_addTextFull(queue, x, y, s, c, t) do{\
	uint32 length  = strlen(t);\
	uint32 pices = (length+3)/4;\
	uint32 letterIndex = 0;\
	for(uint32 i=0; i < pices; ++i)\
	{\
		int32 xPos = (x) +(i*4*(s));\
		uint32 width = (s)*4;\
    	if ((queue)->size >= (queue)->capacity) return;\
        TextInstance *instance = &((TextInstance *)((queue) +1))[(queue)->size];\
		if (instance->translation[0] != xPos || instance->translation[1] != (y)) \
		{\
			instance->translation[0] = (xPos);\
			instance->translation[1] = (y);\
			(queue)->changed = 1;\
		}\
		if (instance->scale[0] != width || instance->scale[1] != (s)) \
		{\
			instance->scale[0] = width;\
			instance->scale[1] = (s);\
			(queue)->changed = 1;\
		}\
		if (instance->color[0] != (c)[0] || instance->color[1] != (c)[1] || instance->color[2] != (c)[2] || instance->color[3] != (c)[3]) \
		{\
			instance->color[0] = (c)[0];\
			instance->color[1] = (c)[1];\
			instance->color[2] = (c)[2];\
			instance->color[3] = (c)[3];\
			(queue)->changed = 1;\
		}\
		for(int j = 0; j < 4; ++j)\
		{\
			char letter = (letterIndex < length) ? (t)[letterIndex++] : ' ';\
			if (instance->text[j] != letter) instance->text[j] = letter;\
		}\
		(queue)->size++;\
    }\
}while(0)

#endif /* RQUEUE_H */
