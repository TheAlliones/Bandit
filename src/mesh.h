#ifndef MESH_H
#define MESH_H

#include "base.h"

typedef struct RenderInstance RenderInstance;
typedef struct MemArena MemArena;

typedef struct Mesh
{
	uint32 vao;
	uint32 vbo;
	uint32 mbo;
} Mesh;

Mesh* Mesh_createQuad(MemArena* arena, uint32 maxInstances);
void Mesh_delete(Mesh* mesh);

void Mesh_bindInstances(Mesh* mesh, uint32 maxInstances, RenderInstance* instances);
void Mesh_drawInstances(Mesh* mesh, uint32 instances);


#endif /* MESH_H */

//#define MESH_IMPLEMENTATION
#ifdef MESH_IMPLEMENTATION

#include <glad/glad.h>

#include "renderer.h"
#include "arena.h"

static const float vertices[] = 
{
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	0.0f, 1.0f,
	1.0f, 0.0f,
	1.0f, 1.0f
};


Mesh* Mesh_createQuad(MemArena* arena, uint32 maxInstances)
{
	Mesh* mesh = MemArena_push(arena,sizeof(Mesh),false);
	
	glGenVertexArrays(1,&mesh->vao);		
	glGenBuffers(1,&mesh->vbo);
	glGenBuffers(1,&mesh->mbo);
	
	// Bind VAO
	glBindVertexArray(mesh->vao);
	
	// Bind VBO
	glBindBuffer(GL_ARRAY_BUFFER,mesh->vbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
	glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
	glEnableVertexAttribArray(0);
	
	//Bind MBO
	glBindBuffer(GL_ARRAY_BUFFER,mesh->mbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(RenderInstance)*maxInstances,NULL,GL_DYNAMIC_DRAW);
	
	//translation
	glVertexAttribPointer(1,2,GL_UNSIGNED_SHORT,GL_FALSE,sizeof(RenderInstance),(void*)(offsetof(RenderInstance,translation)));
	glEnableVertexAttribArray(1);
	glVertexAttribDivisor(1,1);
	//scale
	glVertexAttribPointer(2,2,GL_UNSIGNED_SHORT,GL_FALSE,sizeof(RenderInstance),(void*)(offsetof(RenderInstance,scale)));
	glEnableVertexAttribArray(2);
	glVertexAttribDivisor(2,1);
	//color
	glVertexAttribPointer(3,3,GL_UNSIGNED_BYTE,GL_TRUE,sizeof(RenderInstance),(void*)(offsetof(RenderInstance,color)));
	glEnableVertexAttribArray(3);
	glVertexAttribDivisor(3,1);
	//roundness
	glVertexAttribPointer(4,1,GL_UNSIGNED_SHORT,GL_FALSE,sizeof(RenderInstance),(void*)(offsetof(RenderInstance,roundness)));
	glEnableVertexAttribArray(4);
	glVertexAttribDivisor(4,1);


	// Unbind VAO
	glBindVertexArray(0);
	
	return mesh;
}

void Mesh_delete(Mesh* mesh)
{
	glDeleteBuffers(1,&mesh->vbo);
	glDeleteBuffers(1,&mesh->mbo);
	glDeleteVertexArrays(1,&mesh->vao);
}


void Mesh_bindInstances(Mesh* mesh, uint32 maxInstances, RenderInstance* instances)
{
	glBindBuffer(GL_ARRAY_BUFFER,mesh->mbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(RenderInstance)*maxInstances,NULL,GL_DYNAMIC_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER,0,sizeof(RenderInstance)*maxInstances,instances);
}


void Mesh_drawInstances(Mesh* mesh, uint32 instances)
{	
	glBindVertexArray(mesh->vao);
	
	glDrawArraysInstanced(GL_TRIANGLES,0,6,instances);
}


#endif /* MESH_IMPLEMENTATION */
