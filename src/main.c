#include "base.h"
#include "arena.h"
#include "window.h"
#include "renderer.h"
#include "rogue/rogue.h"
#include "keys.h"


#include <stdio.h>

Color clear   = { 51,  51,  51, 255};
Color purple  = {160,  90, 220, 255};	
Color cyan    = { 50, 200, 220, 255};
Color gold    = {240, 190,  50, 255};
Color pink    = {230,  80, 160, 255};
Color white    = {231,231, 231, 255};


void init(Window* window)
{
	RenderContext_setClearColor(window->renderContext, clear);
}

void update(Window* window)
{
	if(Window_isKeyDown(window, KEY_ESCAPE))
	{
		Window_close(window);
	}
}

extern rogue_Style upperStyle;
extern rogue_Style lowerStyle;
extern rogue_Style labelStyle;

void canvasDraw (uint32 width, uint32 height)
{
	rogue_Canvas_drawRect(20, 20, 30, 30, 2, pink);
	rogue_Canvas_drawRect(width-50, 20, 30, 30, 2, purple);
	rogue_Canvas_drawCircle(width/2, height/2, 50, gold);
}

bool32 render(Window* window)
{
	RenderContext_beginDraw(window->renderContext);
	
	rogue_begin(window);	

	rogue_HBox_begin();

	rogue_VBox_begin();

	rogue_Style_apply(&upperStyle);
	rogue_Panel_begin();

	rogue_HBox_begin();
	rogue_Label("Count:");
	rogue_Slider();
	rogue_Box_end();
	
	rogue_HBox_begin();
	rogue_Label("R:    ");
	rogue_Slider();
	rogue_Box_end();
		
	rogue_HBox_begin();
	rogue_Label("G:    ");
	rogue_Slider();
	rogue_Box_end();

	rogue_HBox_begin();
	rogue_Label("B:    ");
	rogue_Slider();
	rogue_Box_end();

	if(rogue_Button_begin()) printf("Hello World!\n");
	
	rogue_Label("Click Me!");
	
	rogue_Button_end();

	rogue_Panel_end();

	rogue_Style_apply(&lowerStyle);
	rogue_Panel_begin();

	rogue_Style_apply(&labelStyle);
	rogue_Label("Test");
	
	rogue_Panel_end();

	rogue_Box_end();

	rogue_Panel_begin();

	rogue_Canvas(canvasDraw, clear);
	
	rogue_Panel_end();
	
	rogue_Box_end();

	rogue_end();
	
	return RenderContext_endDraw(window->renderContext);
}

int main(void)
{
	MemArena* permArena = MemArena_create(MiB(16));
	
	GLFW_init();
	
	Window* window = Window_create(permArena, 800, 600, "Bandit", true);

	Window_run(window, init, update, render);
	
	Window_destroy(window);
	
	GLFW_terminate();

	printf("Final Arena Size : %llu kb\n",permArena->pos >> 10);
	
	MemArena_destroy(permArena);
	
	return 0;
}


