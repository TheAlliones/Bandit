#ifndef WINDOW_H
#define WINDOW_H

#include "base.h"

typedef struct MemArena MemArena;
typedef struct GLFWwindow GLFWwindow;
typedef struct GLFWcursor GLFWcursor;
typedef struct RenderContext RenderContext;
typedef struct Window Window;



typedef uint8 ButtonState;

#define BUTTON_UP			0
#define BUTTON_PRESSED 		1
#define BUTTON_DOWN 		2
#define BUTTON_RELEASED 	3


typedef struct WindowInput
{
	int32 mouseX;
	int32 mouseY;
	ButtonState mouseButtons[3];
}WindowInput;

typedef enum WindowCursor
{
	CURSOR_NORMAL,
	CURSOR_RESIZE_EW,
	CURSOR_RESIZE_NS,
	CURSOR_RESIZE_NESW,
	CURSOR_RESIZE_NWSE,
} WindowCursor;
typedef struct Window
{
	uint32 width;
	uint32 height;
	GLFWwindow* glfwWindow;
	RenderContext* renderContext;
	WindowInput input;
	GLFWcursor* cursors[5];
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

void Window_setCursor(Window* window, WindowCursor cursor);

bool32 Window_isKeyDown(Window* window, int32 key);


#define Window_isMouseButtonUp(window, button) ((window)->input.mouseButtons[(button)] == BUTTON_UP || (window)->input.mouseButtons[(button)] == BUTTON_RELEASED)
#define Window_isMouseButtonPressed(window, button) ((window)->input.mouseButtons[(button)] == BUTTON_PRESSED)
#define Window_isMouseButtonDown(window, button) ((window)->input.mouseButtons[(button)] == BUTTON_DOWN || (window)->input.mouseButtons[(button)] == BUTTON_PRESSED)
#define Window_isMouseButtonReleased(window, button) ((window)->input.mouseButtons[(button)] == BUTTON_RELEASED)

#define Window_getMouseX(window) ((window)->input.mouseX)
#define Window_getMouseY(window) ((window)->input.mouseY)

#endif /* WINDOW_H */
