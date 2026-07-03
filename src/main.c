#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <cglm/cglm.h>

#include "base.h"
#include "arena.h"
#include "renderer.h"




void framebuffer_size_callback(GLFWwindow* window, int width, int height)
{
	renderContext* ctx = glfwGetWindowUserPointer(window);
	renderContext_resize(ctx,width,height);
}

int main()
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

	memArena* permArena = memArena_create(MiB(64));
	
	vec4 clearColor = {0.2f,0.2f,0.2f,1.0f};
	
	renderContext* renderContext = renderContext_create(permArena, width, height);
	
	glfwSetWindowUserPointer(window, renderContext);
	glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

	while(!glfwWindowShouldClose(window))
	{	
		glClearColor(clearColor[0],clearColor[1],clearColor[2],clearColor[3]);
		glClear(GL_COLOR_BUFFER_BIT);


		drawRect(renderContext, 100, 100, 200, 200);
		
		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	memArena_destory(permArena);
	
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}


