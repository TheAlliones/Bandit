#include "arena.h"
#include "base.h"
#include <stdlib.h>


memArena* memArena_create(int64 capacity)
{
	memArena* arena = malloc(capacity);

	arena->capacity = capacity;
	arena->pos = sizeof(memArena);

	return arena;
}

void memArena_destory(memArena* arena)
{
	free(arena);
}

void* memArena_push(memArena* arena, uint64 size)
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

void memArena_clear(memArena* arena)
{
	arena->pos = sizeof(memArena);
}


