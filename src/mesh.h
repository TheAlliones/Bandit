#ifndef MESH_H
#define MESH_H

#include <glad/glad.h>

#include "base.h"
#include "arena.h"

float vertices[] = 
{
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	0.0f, 1.0f,
	1.0f, 0.0f,
	1.0f, 1.0f
};


typedef struct Mesh
{
	uint32 vao;
	uint32 vbo;
	uint32 mbo;
} Mesh;



Mesh* Mesh_createQuad(MemArena* arena, uint32 maxInstances)
{
	Mesh* mesh = MemArena_push(arena,sizeof(Mesh));
	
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
	glBufferData(GL_ARRAY_BUFFER,4*sizeof(float)*maxInstances,NULL,GL_DYNAMIC_DRAW);
	
	glVertexAttribPointer(1,4,GL_FLOAT,GL_FALSE,4*sizeof(float),(void*)0);
	glEnableVertexAttribArray(1);
	glVertexAttribDivisor(1,1);

	// Unbind VAO
	glBindVertexArray(0);
	
	return mesh;
}


void Mesh_bindInstances(Mesh* mesh, uint32 maxInstances, float* instances)
{
	glBindBuffer(GL_ARRAY_BUFFER,mesh->mbo);
	glBufferData(GL_ARRAY_BUFFER,sizeof(float)*4*maxInstances,NULL,GL_DYNAMIC_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER,0,sizeof(float)*4*maxInstances,instances);
}


void Mesh_drawInstances(Mesh* mesh, uint32 instances)
{	
	glBindVertexArray(mesh->vao);
	
	glDrawArraysInstanced(GL_TRIANGLES,0,6,instances);
}


#endif /* MESH_H */
