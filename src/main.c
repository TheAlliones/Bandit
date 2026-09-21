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


void rogueUpdate(void* ctx, rogue_ContextUpdate* update)
{
	Window* window = (Window*) ctx;

	update->width = window->width;
	update->height = window->height;
	update->mouseX = Window_getMouseX(window);
	update->mouseY = Window_getMouseY(window);
	update->leftMouseDown = Window_isMouseButtonDown(window, MOUSE_BUTTON_LEFT);

}

void windowInit(Window* window)
{
	RenderContext_setClearColor(window->renderContext, clear);

	rogue = rogue_Context_create(permArena, rogueMalloc, window, rogueUpdate);
}

bool32 killSwitch = true;

void windowUpdate(Window* window)
{
	if(Window_isKeyDown(window, KEY_ESCAPE))
	{
		Window_close(window);
	}

	if(!killSwitch)
	{
		Window_close(window);
	}
}

bool32 windowRender(Window* window)
{
	
	RenderContext_beginDraw(window->renderContext);
	RenderContext_endDraw(window->renderContext);

	rogue_begin(rogue);	
	rogue_Style_root(&rootStyle);

	rogue_Style_apply(&panelStyle);
	rogue_Panel_begin();

	rogue_HBox_begin();
	
	rogue_Label("Render Scroll:");
	bool32 renderScroll = rogue_CheckBox();
	
	rogue_hSpace();

	rogue_Label("KillSwitch:");
	rogue_CheckBox_R(&killSwitch);
	
	rogue_Box_end();
	
	if(renderScroll)
	{
		rogue_HScroll_begin();
		for(int i = 0; i < 20; i++)
		{
			rogue_VScroll_begin();

			for(int i = 0; i < 10; i++)
			{
				rogue_Style_apply(&rectStyle);
				rogue_Rect(cyan);
				rogue_Style_apply(&rectStyle);
				rogue_Rect(gold);
			}

			rogue_Scroll_end();

		}
		rogue_Scroll_end();
	}
	rogue_Panel_end();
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


