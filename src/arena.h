#ifndef ARENA_H
#define ARENA_H

#include "base.h"


typedef struct MemArena
{
	uint64 capacity;
	uint64 pos;
}MemArena;


MemArena* MemArena_create(int64 capacity);
void MemArena_destory(MemArena* arena);

void* MemArena_push(MemArena* arena, uint64 size);
void MemArena_clear(MemArena* arena);


#endif/* ARENA_H */
