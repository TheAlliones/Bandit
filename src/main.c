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

bool32 render(Window* window)
{
	uint32 textSize = 150;
	Color textColor = {0,0,0,255};

	RenderContext_beginDraw(window->renderContext);
	
	rogue_begin(window);

	rogue_VPanel_begin();
	
	rogue_label("TextSize:");

	textSize = (uint32)(textSize * rogue_Slider());
	rogue_Rect();
	textColor[0] = (uint8) (255*rogue_Slider());
	textColor[1] = (uint8) (255*rogue_Slider());
	textColor[2] = (uint8) (255*rogue_Slider());

	rogue_VPanel_end();

	rogue_VPanel_begin();

	rogue_Rect();
	rogue_Rect();
	rogue_Rect();

	rogue_VPanel_end();


	rogue_end();
	
	RenderContext_drawTextEx(window->renderContext, 50, 150, textSize, textColor, "Hello World!");

	if(Window_isKeyDown(window, KEY_E))
	{
		RenderContext_drawCircle(window->renderContext, window->width/2, window->height/2, window->height/4, gold);
	}

	return RenderContext_endDraw(window->renderContext);
}


int main(void)
{
	MemArena* permArena = MemArena_create(MiB(64));
	
	GLFW_init();
	
	Window* window = Window_create(permArena, 800, 600, "Bandit", true);

	Window_run(window, init, update, render);
	
	Window_destroy(window);
	
	GLFW_terminate();

	printf("Final Arena Size : %llu kb\n",permArena->pos >> 10);
	
	MemArena_destroy(permArena);
	
	return 0;
}


