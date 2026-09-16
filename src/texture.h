#ifndef TEXTURE_H
#define TEXTURE_H

#include "base.h"

typedef struct MemArena MemArena;

typedef struct Texture
{
	uint32 handel;
} Texture;

Texture* Texture_createFromBitMap(MemArena* arena, uint32 width, uint32 height, uint8* data);
Texture* Texture_createFromBitMapFile(MemArena* arena, uint32 width, uint32 height, const char* file);
void Texture_destroy(Texture* texture);

#define Texture_bind(texture, unit) do{\
	glActiveTexture(GL_TEXTURE0+(unit));\
	glBindTexture(GL_TEXTURE_2D, (texture)->handel);\
}while(0)


#endif /* TEXTURE_H */

//#define TEXTURE_IMPLEMENTATION
#ifdef TEXTURE_IMPLEMENTATION

#include "arena.h"

#include <glad/glad.h>

#include <stdio.h>
#include <stdlib.h>

Texture* Texture_createFromBitMap(MemArena* arena, uint32 width, uint32 height, uint8* data)
{
	Texture* texture = MemArena_pushZ(arena, sizeof(Texture), false);

	uint32 te;
	glGenTextures(1, &te);

	glBindTexture(GL_TEXTURE_2D, te);
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glGenerateMipmap(GL_TEXTURE_2D);

 	glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, data);
	

	glBindTexture(GL_TEXTURE_2D,0);
	
	texture->handel = te;
	return texture;
}

Texture* Texture_createFromBitMapFile(MemArena* arena, uint32 width, uint32 height, const char* filePath)
{

	Texture* texture = MemArena_pushZ(arena, sizeof(Texture), false);
	
	FILE* file = NULL;
	fopen_s(&file, filePath, "rb");
	
	if (file == NULL) {
        printf("Could not open file %s\n",filePath);
		exit(1);
    }

	fseek(file, 0, SEEK_END);
    uint32 size = ftell(file);
    rewind(file);

	size_t mark = arena->pos;
	uint8* buffer = MemArena_pushZ(arena, size, false);

	uint64 bytesRead = fread(buffer, 1, size, file);
	if(bytesRead != width*height)
	{
		printf("Specified Width %u And Height %u Did Not Match Data File %s \n",width,height, filePath);
		exit(1);
	}
    fclose(file);



	uint32 te;
	glGenTextures(1, &te);

	glBindTexture(GL_TEXTURE_2D, te);
	
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);

 	glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, width, height, 0, GL_RED, GL_UNSIGNED_BYTE, buffer);
	
	glBindTexture(GL_TEXTURE_2D,0);
	
	texture->handel = te;
	
	arena->pos = mark;
	return texture;
}

void Texture_destroy(Texture* texture)
{
	glDeleteTextures(1,&texture->handel);
}


#endif /* TEXTURE_IMPLEMENTATION */
