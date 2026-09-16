#ifndef MESH_H
#define MESH_H

#include "base.h"

typedef struct MemArena MemArena;

typedef struct Mesh
{
	uint32 vao;
	uint32 vbo;
} Mesh;

Mesh* Mesh_createQuad(MemArena* arena);
void Mesh_destroy(Mesh* mesh);

void Mesh_drawInstances(Mesh* mesh, uint32 instances);
void Mesh_draw(Mesh* mesh);


#endif /* MESH_H */

//#define MESH_IMPLEMENTATION
#ifdef MESH_IMPLEMENTATION

#include "renderer.h"
#include "arena.h"

#include <glad/glad.h>

static const float vertices[] = 
{
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	0.0f, 1.0f,
	1.0f, 0.0f,
	1.0f, 1.0f
};


Mesh* Mesh_createQuad(MemArena* arena)
{
	Mesh* mesh = MemArena_pushZ(arena,sizeof(Mesh),false);
	
	glGenVertexArrays(1,&mesh->vao);		
	glGenBuffers(1,&mesh->vbo);
	
	// Bind VAO
	glBindVertexArray(mesh->vao);
	
	// Bind VBO
	glBindBuffer(GL_ARRAY_BUFFER,mesh->vbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
	glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
	glEnableVertexAttribArray(0);
	
	// Unbind VAO
	glBindVertexArray(0);
	
	return mesh;
}

void Mesh_destroy(Mesh* mesh)
{
	glDeleteBuffers(1,&mesh->vbo);
	glDeleteVertexArrays(1,&mesh->vao);
}

void Mesh_drawInstances(Mesh* mesh, uint32 instances)
{	
	glBindVertexArray(mesh->vao);
	
	glDrawArraysInstanced(GL_TRIANGLES,0,6,instances);
}

void Mesh_draw(Mesh* mesh)
{	
	glBindVertexArray(mesh->vao);
	
	glDrawArrays(GL_TRIANGLES,0,6);
}


#endif /* MESH_IMPLEMENTATION */
