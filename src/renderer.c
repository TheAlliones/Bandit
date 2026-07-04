#include <glad/glad.h>
#include <cglm/cglm.h>
#include <stdio.h>

#include "renderer.h"
#include "arena.h"
#include "base.h"


const char *vertexShaderSource =
#include "shader/rect.vert"
;

const char *fragmentShaderSource =
#include "shader/rect.frag"
;

float vertices[] = 
{
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	0.0f, 1.0f,
	1.0f, 0.0f,
	1.0f, 1.0f
};

renderContext* renderContext_create(memArena* arena, uint32 width, uint32 height)
{
	renderContext* ctx = memArena_push(arena, sizeof(renderContext));
	
	uint32 VAO;
	uint32 VBO;

	glGenVertexArrays(1,&VAO);		
	glGenBuffers(1,&VBO);

	glBindVertexArray(VAO);
	
	glBindBuffer(GL_ARRAY_BUFFER,VBO);
	glBufferData(GL_ARRAY_BUFFER,sizeof(vertices),vertices,GL_STATIC_DRAW);
	glVertexAttribPointer(0,2,GL_FLOAT,GL_FALSE,2*sizeof(float),(void*)0);
	glEnableVertexAttribArray(0);

	glBindBuffer(GL_ARRAY_BUFFER,0);
	
	glBindVertexArray(0);

	ctx->vao = VAO;	
	
	int32 success;

	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader,1,&vertexShaderSource,NULL);
	glCompileShader(vertexShader);
	glGetShaderiv(vertexShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		printf("Failed To Compile Vertex Shader!\n");
	}

	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader,1,&fragmentShaderSource,NULL);
	glCompileShader(fragmentShader);	
	glGetShaderiv(fragmentShader,GL_COMPILE_STATUS,&success);
	if(!success)
	{
		printf("Failed To Compile Fragement Shader!\n");
	}

	uint32 shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram,vertexShader);
	glAttachShader(shaderProgram,fragmentShader);
	glLinkProgram(shaderProgram);
	glGetShaderiv(fragmentShader,GL_LINK_STATUS,&success);
	if(!success)
	{
		printf("Failed To Link Shader Program!\n");
	}	

	ctx->shader = shaderProgram;

	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
	
	renderContext_resize(ctx,width,height);


	return ctx;
}

void renderContext_resize(renderContext* context, uint32 width, uint32 height)
{
	glViewport(0,0,width,height);

	mat4 projection;
	glm_ortho(0.0f, (float) width, (float) height, 0.0f, -1.0f, 1.0f, projection);	

	glUseProgram(context->shader);
	int32 uProjectionLocation = glGetUniformLocation(context->shader,"u_projection");	
	glUniformMatrix4fv(uProjectionLocation, 1, GL_FALSE, (float*) projection);	
	glUseProgram(0);

}


void drawRect(renderContext* context, int16 x, int16 y, int16 w, int16 h)
{
	mat4 scale;
	mat4 translation;

	glm_mat4_identity(scale);
	glm_scale(scale, (vec3) {w, h, 1});

	glm_mat4_identity(translation);
	glm_translate(translation, (vec3) {x,y,0});

	mat4 model;
	glm_mul(translation,scale, model);

	glUseProgram(context->shader);
	
	int32 uModelLocation = glGetUniformLocation(context->shader,"u_model");	
	glUniformMatrix4fv(uModelLocation, 1, GL_FALSE, (float*) model);

	glBindVertexArray(context->vao);
	
	glDrawArrays(GL_TRIANGLES,0,6);
	
}

