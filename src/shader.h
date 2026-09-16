#ifndef SHADER_H
#define SHADER_H

#include "base.h"

typedef struct MemArena MemArena;

typedef struct Shader
{
	uint32 program;
	int32 uProjectionLocation;
} Shader;

Shader* Shader_create(MemArena* arena, const char* vertSrc, const char* fragSrc);
void Shader_destroy(Shader* shader);

#define Shader_use(shader) do{glUseProgram((shader)->program);}while(0)
void Shader_setProjection(Shader* shader, float* projection);


#endif /* SHADER_H */

//#define SHADER_IMPLEMENTATION
#ifdef SHADER_IMPLEMENTATION

#include "renderer.h"
#include "arena.h"

#include <glad/glad.h>

Shader* Shader_create(MemArena* arena, const char* vertSrc, const char* fragSrc)
{
	Shader* shader = MemArena_pushZ(arena,sizeof(Shader),false);

	int32 success;

	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader,1,&vertSrc,NULL);
	glCompileShader(vertexShader);
	glGetShaderiv(vertexShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		char message[1024];
		glGetShaderInfoLog(vertexShader,1024,NULL,message);
		printf("Failed To Compile Vertex Shader!\n");
		printf("%s\n",message);

	}

	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader,1,&fragSrc,NULL);
	glCompileShader(fragmentShader);	
	glGetShaderiv(fragmentShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		char message[1024];
		glGetShaderInfoLog(fragmentShader,1024,NULL,message);
		printf("Failed To Compile Fragement Shader!\n");
		printf("%s\n",message);
	}

	uint32 shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram,vertexShader);
	glAttachShader(shaderProgram,fragmentShader);
	glLinkProgram(shaderProgram);
	glGetShaderiv(shaderProgram,GL_LINK_STATUS,&success);
	if(!success)
	{
		printf("Failed To Link Shader Program!\n");
	}	
	
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	
	shader->program = shaderProgram;

	shader->uProjectionLocation = glGetUniformLocation(shaderProgram,"u_projection");	

	return shader;
}

void Shader_destroy(Shader* shader)
{

	glDeleteProgram(shader->program);
}

void Shader_setProjection(Shader* shader, float* projection)
{
	Shader_use(shader);
	glUniformMatrix4fv(shader->uProjectionLocation, 1, GL_FALSE, (float*) projection);	
	glUseProgram(0);
}

#endif /* SHADER_IMPLEMENTATION */
