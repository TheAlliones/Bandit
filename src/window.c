#include "window.h"

#include "arena.h"
#include "renderer.h"

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <stdio.h>


void _WindowInput_Update(GLFWwindow* glfwWindow, WindowInput* input)
{
	double mouseX,mouseY;
	glfwGetCursorPos((glfwWindow), &mouseX, &mouseY);
	input->mouseX = mouseX;
	input->mouseY = mouseY;

	for(int32 mb = 0; mb < 3; mb++)
	{
		bool32 pressed = glfwGetMouseButton(glfwWindow, mb) == GLFW_PRESS;
		ButtonState* state = &input->mouseButtons[mb]; 
		switch(*state)
		{
			case BUTTON_UP: *state = pressed ? BUTTON_PRESSED : BUTTON_UP; break; 
			case BUTTON_PRESSED: *state = pressed ? BUTTON_DOWN : BUTTON_RELEASED; break; 
			case BUTTON_DOWN: *state = pressed ? BUTTON_DOWN : BUTTON_RELEASED; break; 
			case BUTTON_RELEASED: *state = pressed ? BUTTON_PRESSED : BUTTON_UP; break; 
		}
	}
}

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
	Window* window = MemArena_pushZ(arena, sizeof(Window), false);
	window->width = width;
	window->height = height;
	window->input = (WindowInput) {0};
	
	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
	glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 6);
	glfwWindowHint(GLFW_DECORATED, decorated);
	glfwWindowHint(GLFW_DEPTH_BITS, 16);

	window->glfwWindow = glfwCreateWindow(width, height,name,NULL,NULL);
	if(!window)
	{
		printf("Window Creation Failed!");
		glfwTerminate();
		return NULL;
	}
	glfwMakeContextCurrent(window->glfwWindow);
	glfwSwapInterval(0);

	if(!gladLoadGLLoader((GLADloadproc) glfwGetProcAddress))
	{
		printf("Glad Initialization Failed!");
		glfwTerminate();
		return NULL;
	}
	
	glfwSetWindowUserPointer(window->glfwWindow,window);
	glfwSetFramebufferSizeCallback(window->glfwWindow,_framebufferSizeCallback);

	window->renderContext = RenderContext_create(arena,width,height);

	window->cursors[CURSOR_NORMAL] =  glfwCreateStandardCursor(GLFW_ARROW_CURSOR);
	window->cursors[CURSOR_RESIZE_EW] =  glfwCreateStandardCursor(GLFW_RESIZE_EW_CURSOR);
	window->cursors[CURSOR_RESIZE_NS] =  glfwCreateStandardCursor(GLFW_RESIZE_NS_CURSOR);
	window->cursors[CURSOR_RESIZE_NESW] =  glfwCreateStandardCursor(GLFW_RESIZE_NESW_CURSOR);
	window->cursors[CURSOR_RESIZE_NWSE] =  glfwCreateStandardCursor(GLFW_RESIZE_NWSE_CURSOR);

	glfwSetCursor(window->glfwWindow, window->cursors[CURSOR_NORMAL]);
	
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
	WindowInput* windowInput = &window->input;
	initFunc(window);
	const uint64 targetFPS = 60;
	const double targetFrametime = 1.0/targetFPS;

	while(!glfwWindowShouldClose(glfwWindow))
	{
		double time_frameBegin = glfwGetTime();
	
		glfwPollEvents();
		_WindowInput_Update(glfwWindow, windowInput);	
		
		updateFunc(window);
		renderFunc(window);

		glfwSwapBuffers(glfwWindow);

		double time_frameEnd = glfwGetTime();

		double time_frameDelta = time_frameEnd - time_frameBegin;

		double time_frameRemaining = (targetFrametime - time_frameDelta);
		
		if(time_frameRemaining > 0)
		{
			glfwWaitEventsTimeout(time_frameRemaining);
		}
	}
}


void Window_setCursor(Window* window, WindowCursor cursor)
{
	glfwSetCursor(window->glfwWindow, window->cursors[cursor]);
}

bool32 Window_isKeyDown(Window* window, int32 key)
{
	return glfwGetKey(window->glfwWindow, key) == GLFW_PRESS;
}
