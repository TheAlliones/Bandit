#ifndef ARENA_H
#define ARENA_H

#include "base.h"


typedef struct memArena
{
	uint64 capacity;
	uint64 pos;
}memArena;


memArena* memArena_create(int64 capacity);
void memArena_destory(memArena* arena);

void* memArena_push(memArena* arena, uint64 size);
void memArena_clear(memArena* arena);


#endif/* ARENA_H */
