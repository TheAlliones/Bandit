#ifndef WINDOW_H
#define WINDOW_H

#include "base.h"

typedef struct MemArena MemArena;
typedef struct GLFWwindow GLFWwindow;
typedef struct RenderContext RenderContext;

typedef struct Window
{
	uint32 width;
	uint32 height;
	GLFWwindow* glfwWindow;
	RenderContext* renderContext;
	int32 mouseX;
	int32 mouseY;
}Window;

typedef void (*InitPtr)(Window*);
typedef void (*UpdatePtr)(Window*);
typedef bool32 (*RenderPtr)(Window*);

bool32 GLFW_init();
void GLFW_terminate();

Window* Window_create(MemArena* arena, uint32 width, uint32 height, const char* name, bool32 decorated);
void Window_destroy(Window* window);

void Window_close(Window* window);
void Window_run(Window* window, InitPtr initFunc, UpdatePtr updateFunc, RenderPtr renderFunc);

bool32 Window_isKeyDown(Window* window, int32 key);

bool32 Window_isMouseButtonDown(Window* window, int32 button);
#endif /* WINDOW_H */
