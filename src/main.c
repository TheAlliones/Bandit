#include "base.h"
#include "arena.h"
#include "window.h"
#include "renderer.h"
#include "rogue/rogue.h"
#include "keys.h"

#include <stdio.h>



MemArena* permArena;

rogue_Context* rogue;

extern rogue_Style rootStyle;
extern rogue_Style panelStyle;
extern rogue_Style rectStyle;

Color clear   = RGBA(51,  51,  51, 255);
Color purple  = RGBA(160,  90, 220, 255);	
Color cyan    = RGBA(50, 200, 220, 255);
Color gold    = RGBA(240, 190,  50, 255);
Color pink    = RGBA(230,  80, 160, 255);
Color white   = RGBA(231,231, 231, 255);


void* rogueMalloc(void* arena, uint64 size)
{
	return MemArena_push(arena, size);
}


void rogueUpdate(void* ctx, rogue_Update* update)
{
	Window* window = (Window*) ctx;

	update->width = window->width;
	update->height = window->height;
	update->mouseX = Window_getMouseX(window);
	update->mouseY = Window_getMouseY(window);
	update->leftMouseDown = Window_isMouseButtonDown(window, MOUSE_BUTTON_LEFT);

}

void rogueRequest(void* ctx, rogue_Request request)
{
	Window* window = (Window*) ctx;

	if(request >= ROGUE_REQUEST_CURSOR_NORMAL && request <= ROGUE_REQUEST_CURSOR_RESIZE_NWSE)
	{
		Window_setCursor(window, request-ROGUE_REQUEST_CURSOR_NORMAL);
	}
}



void windowInit(Window* window)
{
	RenderContext_setClearColor(window->renderContext, clear);

	rogue = rogue_Context_create(rogueMalloc, permArena, rogueUpdate, window, rogueRequest, window);
}

bool32 killSwitch = true;

void windowUpdate(Window* window)
{
	if(Window_isKeyDown(window, KEY_ESCAPE))
	{
		Window_close(window);
	}
}

bool32 testWindowOpen = false;

bool32 windowRender(Window* window)
{
	RenderContext_beginDraw(window->renderContext);

	RenderContext_drawCircle(window->renderContext, 200, 300, 70, purple);
	RenderContext_drawCircle(window->renderContext, 600, 500, 30, cyan);
	RenderContext_drawRectEx(window->renderContext, 400, 50, 200, 200, 30, gold);
	
	RenderContext_endDraw(window->renderContext);

	rogue_begin(rogue);

	if(testWindowOpen)
	{
		rogue_Window_begin(16);

		rogue_Rect(purple);

		rogue_Window_end();
	}

	rogue_Window_begin(32);
	
	float v = rogue_Slider_M(0,1);

	rogue_HScroll_begin(v);

	rogue_Label("Das ist ein richtig lange Text, der Niemals in das Fenster reingeht. Vorallem nicht, weil er 10x wiederholt wird!");	
	
	rogue_Scroll_end();

	rogue_HBox_begin();
	
	rogue_VBox_begin();
	rogue_Rect(pink);
	rogue_Rect(cyan);
	rogue_Rect(gold);
	rogue_Box_end();

	rogue_Panel_begin();
	rogue_Label("{'John', 'Demon'}");

	rogue_HBox_begin();
	rogue_Label("Test Window : ");
	rogue_Toggle_R(&testWindowOpen);
	rogue_Box_end();

	rogue_vSpace();
	rogue_Slider();
	rogue_Panel_end();
	
	rogue_Box_end();


	rogue_Window_end();

	rogue_end();

	return true;
}

int main(void)
{
	permArena = MemArena_create(MiB(16));
	
	GLFW_init();
	
	Window* window = Window_create(permArena, 800, 600, "Bandit", true);

	Window_run(window, windowInit, windowUpdate, windowRender);
	
	Window_destroy(window);
	
	GLFW_terminate();

	printf("Final Arena Size : %llu kb\n",permArena->pos >> 10);
	
	MemArena_destroy(permArena);
	
	return 0;
}


