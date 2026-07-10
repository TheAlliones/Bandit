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

	uint8 purple[3]  = {160,  90, 220};	
	uint8 cyan[3]    = { 50, 200, 220};
	uint8 gold[3]    = {240, 190,  50};
	uint8 pink[3]    = {230,  80, 160};

	while(!glfwWindowShouldClose(window))
	{
		if(glfwGetKey(window,GLFW_KEY_ESCAPE) == GLFW_PRESS)
		{
			glfwSetWindowShouldClose(window, GLFW_TRUE);
		}
		glClearColor(clearColor[0],clearColor[1],clearColor[2],clearColor[3]);
		glClear(GL_COLOR_BUFFER_BIT);
		
		RenderContext_beginDraw(renderContext);

		RenderContext_drawRectEx(renderContext, 100, 60, 200, 400, 50, purple);
 		RenderContext_drawCircle(renderContext, 530, 150, 300, cyan);
		RenderContext_drawRectEx(renderContext, 30, 480, 500, 120, 30, pink);
		
		int state = glfwGetKey(window, GLFW_KEY_E);
		if (state == GLFW_PRESS)
		{
			RenderContext_drawRectEx(renderContext, 100, 100, 600, 400, 0, gold);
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


