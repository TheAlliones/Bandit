#include "window.h"

#include "arena.h"
#include "renderer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>


#define _Window_UpdateMousePosition(window) do{\
		double mouseX,mouseY;\
		glfwGetCursorPos((window->glfwWindow), &mouseX, &mouseY);\
		(window)->mouseX = mouseX;\
		(window)->mouseY = mouseY;\
	}while(0);\



void _framebufferSizeCallback(GLFWwindow* glfwWindow, int width, int height)
{
	Window* window = (Window*)glfwGetWindowUserPointer(glfwWindow);
	window->width = width;
	window->height = height;
	RenderContext_resize(window->renderContext,width,height);
}

bool32 GLFW_init()
{
	if(!glfwInit())
	{
		printf("GLFW Initialization Failed!");
		return false;
	}
	return true;
	
}

void GLFW_terminate()
{
	glfwTerminate();
}

Window* Window_create(MemArena* arena, uint32 width, uint32 height, const char* name, bool32 decorated)
{
	Window* window = MemArena_push(arena, sizeof(Window), false);
	window->width = width;
	window->height = height;
	
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
	glfwWindowHint(GLFW_DECORATED, decorated);

	window->glfwWindow = glfwCreateWindow(width, height,name,NULL,NULL);
	if(!window)
	{
		printf("Window Creation Failed!");
		glfwTerminate();
		return NULL;
	}
	glfwMakeContextCurrent(window->glfwWindow);

	if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		printf("Glad Initialization Failed!");
		glfwTerminate();
		return NULL;
	}
	
	glfwSetWindowUserPointer(window->glfwWindow,window);
	glfwSetFramebufferSizeCallback(window->glfwWindow,_framebufferSizeCallback);

	window->renderContext = RenderContext_create(arena,width,height);
	
	return window;
}

void Window_destroy(Window *window)
{
	RenderContext_destroy(window->renderContext);

	glfwDestroyWindow(window->glfwWindow);
}

void Window_close(Window* window)
{
	glfwSetWindowShouldClose(window->glfwWindow, GLFW_TRUE);
}


void Window_run(Window* window, InitPtr initFunc, UpdatePtr updateFunc, RenderPtr renderFunc)
{
	GLFWwindow* glfwWindow = window->glfwWindow;
	initFunc(window);
	while(!glfwWindowShouldClose(glfwWindow))
	{
		glfwPollEvents();
		_Window_UpdateMousePosition(window);
	
		updateFunc(window);
		if(renderFunc(window))
		{
			glfwSwapBuffers(glfwWindow);
		}

	}
}



bool32 Window_isKeyDown(Window* window, int32 key)
{
	return glfwGetKey(window->glfwWindow, key) == GLFW_PRESS;
}



bool32 Window_isMouseButtonDown(Window* window, int32 button)
{
	return glfwGetMouseButton(window->glfwWindow,button) == GLFW_PRESS;
}



