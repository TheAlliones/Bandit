#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>
#include <cglm/cglm.h>

#include "base.h"
#include "arena.h"
#include "renderer.h"

int main()
{
	if(!glfwInit())
	{
		printf("GLFW Initialization Failed!");
		return -1;
	}

	
	GLFWwindow* window = glfwCreateWindow(800,600,"Bandit",NULL,NULL);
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
	
	vec4 clearColor = {0.2f,0.5f,0.43f,1.0f};
	
	renderContext* renderContext = renderContext_create(permArena);

	while(!glfwWindowShouldClose(window))
	{	
		glClearColor(clearColor[0],clearColor[1],clearColor[2],clearColor[3]);
		glClear(GL_COLOR_BUFFER_BIT);


		drawRect(renderContext, 50, 70, 100, 200);
		
		glfwPollEvents();
		glfwSwapBuffers(window);
	}

	memArena_destory(permArena);
	
	glfwDestroyWindow(window);
	glfwTerminate();

	return 0;
}


