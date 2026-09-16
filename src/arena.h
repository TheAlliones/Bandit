#ifndef ARENA_H
#define ARENA_H

#include "base.h"


typedef struct MemArena
{
	size_t capacity;
	size_t pos;
}MemArena;


MemArena* MemArena_create(size_t capacity);
void MemArena_destroy(MemArena* arena);

void* MemArena_pushZ(MemArena* arena, size_t size, bool32 zeroOut);
void* MemArena_push(MemArena* arena, size_t size);
void MemArena_clear(MemArena* arena);


#endif/* ARENA_H */
