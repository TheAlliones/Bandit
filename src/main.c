#include "base.h"
#include "arena.h"
#include "window.h"
#include "renderer.h"
#include "rogue/rogue.h"
#include "keys.h"

#include <stdio.h>



MemArena* permArena;

rogue_Context* rogue;



Color clear   = RGBA(51,  51,  51, 255);
Color purple  = RGBA(160,  90, 220, 255);	
Color cyan    = RGBA(50, 200, 220, 255);
Color gold    = RGBA(240, 190,  50, 255);
Color pink    = RGBA(230,  80, 160, 255);
Color white   = RGBA(231,231, 231, 255);

extern rogue_Style upperStyle;
extern rogue_Style lowerStyle;
extern rogue_Style labelStyle;

void* rogueMalloc(void* arena, uint64 size)
{
	return MemArena_push(arena, size);
}


void rogueUpdate(void* ctx, rogue_ContextUpdate* update)
{
	Window* window = (Window*) ctx;

	update->width = window->width;
	update->height = window->height;
	update->mouseX = Window_getMouseX(window);
	update->mouseY = Window_getMouseY(window);
	update->leftMouseDown = Window_isMouseButtonDown(window, MOUSE_BUTTON_LEFT);

}

void canvasDraw (uint32 width, uint32 height)
{
	rogue_Canvas_drawRect(20, 20, 30, 30, 2, pink);
	rogue_Canvas_drawRect(width-50, 20, 30, 30, 2, purple);
	rogue_Canvas_drawCircle(width/2, height/2, 50, gold);
}


void windowInit(Window* window)
{
	RenderContext_setClearColor(window->renderContext, clear);

	rogue = rogue_Context_create(permArena, rogueMalloc, window, rogueUpdate);
}

void windowUpdate(Window* window)
{
	if(Window_isKeyDown(window, KEY_ESCAPE))
	{
		Window_close(window);
	}
}

bool32 windowRender(Window* window)
{
	
	RenderContext_beginDraw(window->renderContext);
	//RenderContext_drawRectEx(window->renderContext,20,200,200,200,4,cyan);
	RenderContext_endDraw(window->renderContext);

	rogue_begin(rogue);	
	
	rogue_HBox_begin();

	rogue_VBox_begin();

	rogue_Style_apply(&upperStyle);
	rogue_Panel_begin();

	rogue_HBox_begin();
	rogue_Label("Count:");
	rogue_Slider();
	rogue_Box_end();
	
	rogue_HBox_begin();
	rogue_Label("r:    ");
	rogue_Slider();
	rogue_Box_end();
		
	rogue_HBox_begin();
	rogue_Label("g:    ");
	rogue_Slider();
	rogue_Box_end();

	rogue_HBox_begin();
	rogue_Label("b:    ");
	rogue_Slider();
	rogue_Box_end();

	if(rogue_Button_begin()) printf("Hello World!\n");
	
	rogue_Label("Click Me!");
	
	rogue_Button_end();

	rogue_Panel_end();

	rogue_Style_apply(&lowerStyle);
	rogue_Panel_begin();

	rogue_Style_apply(&labelStyle);
	rogue_Label("Hallo Das bricht ist ein Wirklich Guter Test!");	
	rogue_Style_apply(&labelStyle);
	rogue_Label("DRUGS");

	
	rogue_Panel_end();

	rogue_Box_end();

	rogue_Panel_begin();

	rogue_Canvas(canvasDraw, clear);
	
	rogue_Panel_end();
	
	rogue_Box_end();
	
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


