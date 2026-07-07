#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <cglm/cglm.h>

#include "base.h"
#include "arena.h"
#include "renderer.h"




void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	RenderContext* ctx = glfwGetWindowUserPointer(window);
	RenderContext_resize(ctx,width,height);
}

int main(void)
{
	if(!glfwInit())
	{
		printf("GLFW Initialization Failed!");
		return -1;
	}
	
	uint32 width = 800;
	uint32 height = 600;
	
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);


	GLFWwindow* window = glfwCreateWindow(width, height,"Bandit",NULL,NULL);
	if(!window)
	{
		printf("Window Creation Failed!");
		glfwTerminate();
		return -1;
	}
	glfwMakeContextCurrent(window);

	if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		printf("Glad Initialization Failed!");
		glfwTerminate();
		return -1;
	}

	MemArena* permArena = MemArena_create(MiB(64));
	
	vec4 clearColor = {0.2f,0.2f,0.2f,1.0f};
	
	RenderContext* renderContext = RenderContext_create(permArena, width, height);
	
	glfwSetWindowUserPointer(window, renderContext);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	while(!glfwWindowShouldClose(window))
	{
		if(glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS)
		{
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}
		glClearColor(clearColor[0],clearColor[1],clearColor[2],clearColor[3]);
		glClear(GL_COLOR_BUFFER_BIT);
		
		RenderContext_beginDraw(renderContext);

		RenderContext_drawRectEx(renderContext,(vec2){100, 100},(vec2) {200, 400},0.0f,(vec3){0.5f,0.4f,0.1f});
 		RenderContext_drawRectEx(renderContext,(vec2){530, 150},(vec2) {250, 250},0.0,(vec3){0.5f,0.2f,0.5f});
		RenderContext_drawRectEx(renderContext,(vec2){30, 540},(vec2){500, 60},0.0f,(vec3){0.0f,0.0f,1.0f});
		
		int state = glfwGetKey(window, GLFW_KEY_E);
		if (state == GLFW_PRESS)
		{
			RenderContext_drawRectEx(renderContext, (vec2){100, 100},(vec2){600, 400},PI/4,(vec4){0.2f,0.7f,0.32f});
		}


		RenderContext_endDraw(renderContext);

		glfwPollEvents();
		glfwSwapBuffers(window);
	}
	RenderContext_delete(renderContext);

	glfwDestroyWindow(window);
	glfwTerminate();

	MemArena_destroy(permArena);
	return 0;
}


