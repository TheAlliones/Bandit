#include <glad/glad.h>

#include "renderer.h"
#include "arena.h"
#include "base.h"


const char *vertexShaderSource = "#version 330 core\n"
    "layout (location = 0) in vec2 aPos;\n"
    "void main()\n"
    "{\n"
    "   gl_Position = vec4(aPos.x, aPos.y, 0.0, 1.0);\n"
    "}\0";
const char *fragmentShaderSource = "#version 330 core\n"
    "out vec4 FragColor;\n"
    "void main()\n"
    "{\n"
    "   FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n"
    "}\n\0";

float vertices[] = 
{
	0.0f, 0.0f,
	1.0f, 0.0f,
	0.0f, 1.0f,
	0.0f, 1.0f,
	1.0f, 0.0f,
	1.0f, 1.0f
};


renderContext* renderContext_create(memArena* arena)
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

	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader,1,&vertexShaderSource,NULL);
	glCompileShader(vertexShader);

	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader,1,&fragmentShaderSource,NULL);
	glCompileShader(fragmentShader);
	
	uint32 shaderProgram = glCreateProgram();
	glad_glAttachShader(shaderProgram,vertexShader);
	glad_glAttachShader(shaderProgram,fragmentShader);
	glad_glLinkProgram(shaderProgram);

	ctx->shader = shaderProgram;

	glad_glDeleteShader(vertexShader);
	glad_glDeleteShader(fragmentShader);

	return ctx;
}



void drawRect(renderContext* context, int16 x, int16 y, int16 w, int16 h)
{
	glUseProgram(context->shader);
	glBindVertexArray(context->vao);
	
	glDrawArrays(GL_TRIANGLES,0,6);
	
}

