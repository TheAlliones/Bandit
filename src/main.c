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

Color color = {0,0,0,255};

bool32 render(Window* window)
{
	uint32 count = 0;

	RenderContext_beginDraw(window->renderContext);
	
	rogue_begin(window);

	rogue_HBox_begin();
	
	rogue_CBox_begin(true, true);
	rogue_Panel_begin();
	rogue_VBox_begin();
	{
		rogue_HBox_begin();
		rogue_Label("c:");
		count = (uint32)(25 * rogue_Slider());
		rogue_HBox_end();
		
		rogue_HBox_begin();
		rogue_Label("r:");
		color[0] = (uint8) (255*rogue_Slider());
		rogue_HBox_end();

		rogue_HBox_begin();
		rogue_Label("g:");
		color[1] = (uint8) (255*rogue_Slider());
		rogue_HBox_end();

		rogue_HBox_begin();
		rogue_Label("b:");
		color[2] = (uint8) (255*rogue_Slider());
		rogue_HBox_end();
	
		if(rogue_Button_begin()) printf("cool Input!\n");
		rogue_CBox_begin(true,false);
		rogue_Label("Cool Button");
		rogue_CBox_end();
		rogue_Button_end();

		rogue_CBox_begin(true, false);
		if(rogue_ButtonL("click me !")) printf("Never Gonne Give You Up!\n");
		rogue_CBox_end();
	}
	rogue_VBox_end();
	rogue_Panel_end();
	rogue_CBox_end();

	rogue_VBox_begin();

	for(uint32 i = 0; i < count; i++)
	{
		rogue_Rect(color);
	}
	
	rogue_VBox_end();

	rogue_HBox_end();

	rogue_end();

	if(Window_isKeyDown(window, KEY_E))
	{
		RenderContext_drawCircle(window->renderContext, window->width/2, window->height/2, window->height/2, gold);
	}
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


