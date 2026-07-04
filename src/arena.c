#include "arena.h"
#include "base.h"
#include <stdlib.h>


MemArena* MemArena_create(int64 capacity)
{
	MemArena* arena = malloc(capacity);

	arena->capacity = capacity;
	arena->pos = sizeof(MemArena);

	return arena;
}

void MemArena_destory(MemArena* arena)
{
	free(arena);
}

void* MemArena_push(MemArena* arena, uint64 size)
{
	uint64 newPos = arena->pos + size;
	
	if(newPos >= arena->capacity)
	{
		return NULL;
	}

	uint8* res = (uint8*)arena + arena->pos;
	arena->pos = newPos;	
	return res;
}

void memArena_clear(MemArena* arena)
{
	arena->pos = sizeof(MemArena);
}


