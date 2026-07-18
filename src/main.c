#include "base.h"
#include "arena.h"
#include "window.h"
#include "renderer.h"
#include "rogue/rogue.h"
#include "keys.h"

Color clear   = { 51,  51,  51};
Color purple  = {160,  90, 220};	
Color cyan    = { 50, 200, 220};
Color gold    = {240, 190,  50};
Color pink    = {230,  80, 160};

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

void render(Window* window)
{
	RenderContext_beginDraw(window->renderContext);

	RenderContext_drawRectEx(window->renderContext, 100, 60, 200, 400, 50, purple);
	RenderContext_drawCircle(window->renderContext, 530, 150, 300, cyan);
	RenderContext_drawRectEx(window->renderContext, 30, 480, 500, 120, 30, pink);
	
	if (Window_isKeyDown(window,KEY_E))
	{
		RenderContext_drawRectEx(window->renderContext, 100, 100, 600, 400, 0, gold);
	}


	RenderContext_endDraw(window->renderContext);
}

void renderRogue(Window* window)
{
	RenderContext_beginDraw(window->renderContext);

	rogue_begin();



	rogue_VPanel_begin();

	rogue_Rect();
	rogue_Rect();

	rogue_VPanel_end();

	rogue_VPanel_begin();

	rogue_Rect();
	rogue_Rect();
	rogue_Rect();

	rogue_VPanel_end();



	rogue_end(window->renderContext);
	
	//RenderContext_drawCircle(window->renderContext, window->width/2, window->height/2, window->height/4, gold);

	RenderContext_endDraw(window->renderContext);
}


int main(void)
{

	MemArena* permArena = MemArena_create(MiB(64));
	
	GLFW_init();
	
	Window* window = Window_create(permArena, 800, 600, "Bandit");

	Window_run(window, init, update, renderRogue);
	
	Window_destroy(window);
	
	GLFW_terminate();
	
	MemArena_destroy(permArena);
	
	return 0;
}


