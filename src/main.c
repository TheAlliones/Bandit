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

rogue_Style testStyle =
{	
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,

	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,

	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 15,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};

rogue_Style boxStyle =
{	
	.width.value = 100,
	.width.type = ROGUE_SIZE_PIXEL,
	.width.wrap = false,

	.height.value = 100,
	.height.type = ROGUE_SIZE_PIXEL,
	.height.wrap = false,

	.grow = 50,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 15,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};


rogue_Style unusedStyle =
{	
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,

	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 15,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};


bool32 render(Window* window)
{
	RenderContext_beginDraw(window->renderContext);
	
	rogue_begin(window);	
	
	
	rogue_Style_begin(&testStyle);
	rogue_VBox_begin();	
	
	rogue_Style_begin(&boxStyle);
	rogue_Rect(cyan);
	rogue_Rect(cyan);
	rogue_Style_end();

	rogue_Style_begin(&unusedStyle);
	rogue_VBox_begin();
	
	rogue_Style_begin(&boxStyle);
	rogue_Rect(cyan);
	rogue_Style_end();
	

	rogue_Generic_end();
	rogue_Generic_end();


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


