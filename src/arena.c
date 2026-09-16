#include "arena.h"

#include <stdlib.h>
#include <string.h>

#define ALIGN(n) (((n) + sizeof(void*) - 1) & ~(sizeof(void*) - 1))

MemArena* MemArena_create(size_t capacity)
{
	MemArena* arena = malloc(capacity);

	arena->capacity = capacity;
	arena->pos = ALIGN(sizeof(MemArena));

	return arena;
}

void MemArena_destroy(MemArena* arena)
{
	free(arena);
}

void* MemArena_pushZ(MemArena* arena, size_t size, bool32 zeroOut)
{
	size_t alignedSize = ALIGN(size); 
	size_t newPos = arena->pos + alignedSize;
	
	if(newPos >= arena->capacity)
	{
		return NULL;
	}

	void* result = ((uint8*) arena) + arena->pos;
	
	if(zeroOut)
	{
		memset(result, 0, size);
	}

	arena->pos = newPos;

	return result;
}

void* MemArena_push(MemArena* arena, size_t size)
{
	size_t alignedSize = ALIGN(size); 
	size_t newPos = arena->pos + alignedSize;
	
	if(newPos >= arena->capacity)
	{
		return NULL;
	}

	void* result = ((uint8*) arena) + arena->pos;
	
	arena->pos = newPos;

	return result;
}

void memArena_clear(MemArena* arena)
{
	arena->pos = ALIGN(sizeof(MemArena));
}


