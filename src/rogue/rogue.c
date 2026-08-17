#include "rogue.h"
#include "node.h"
#include "../window.h"
#include "../renderer.h"

Window* window = NULL;
int32 xPtr = 0;
int32 yPtr = 0;

rogue_Node* root = NULL;


#define ROGUE_XPTR xPtr

#define ROGUE_XPTR_SET(value) do{xPtr = value;}while(0)

#define ROGUE_XPTR_ADD(value) do{xPtr += value;}while(0)

#define ROGUE_YPTR yPtr

#define ROGUE_YPTR_SET(value) do{yPtr = value;}while(0)

#define ROGUE_WINDOW_WIDTH window->width

#define ROGUE_WINDOW_HEIGHT window->height

#define ROGUE_YPTR_ADD(value) do{yPtr += value;}while(0)

#define ROGUE_DRAW_DEPTH RenderContext_getDepth(window->renderContext)

#define ROGUE_DRAW_DEPTH_SKIP() do{RenderContext_skipDepth(window->renderContext, 1);}while(0)

#define	ROGUE_DRAW_RECT(x, y, width, height, roundness, color)do{RenderContext_drawRectEx(window->renderContext, (x), (y), (width), (height), (roundness), (color));}while(0)
#define	ROGUE_DRAW_RECT_D(d, x, y, width, height, roundness, color)do{RenderContext_drawRectExD(window->renderContext,(d), (x), (y), (width), (height), (roundness), (color));}while(0)

#define	ROGUE_DRAW_CIRCLE(x, y, radius, color)do{RenderContext_drawRectEx(window->renderContext,((x)-(radius)),((y)-(radius)),(radius)*2,(radius)*2,(radius),color);}while(0)
#define	ROGUE_DRAW_CIRCLE_D(d, x, y, radius, color)do{RenderContext_drawRectExD(window->renderContext,(d),((x)-(radius)),((y)-(radius)),(radius)*2,(radius)*2,(radius),color);}while(0)

#define	ROGUE_DRAW_TEXT(x, y, size, color, text)do{RenderContext_drawTextEx(window->renderContext, (x), (y), (size), (color), (text));}while(0)
#define	ROGUE_DRAW_TEXT_D(d, x, y, size, color, text)do{RenderContext_drawTextEx(window->renderContext, (d), (x), (y), (size), (color), (text));}while(0)

#define	ROGUE_MOUSE_PRESSED(button) Window_isMouseButtonPressed(window, button)

#define	ROGUE_MOUSE_DOWN(button) Window_isMouseButtonDown(window, button)

#define	ROGUE_MOUSE_UP(button) Window_isMouseButtonUp(window, button)

#define	ROGUE_MOUSE_X() Window_getMouseX(window)

#define	ROGUE_MOUSE_Y() Window_getMouseY(window)


#define ROGUE_NONE			0
#define ROGUE_PANEL			1
#define ROGUE_HBOX			2
#define ROGUE_VBOX			3
#define ROGUE_RECT	  		4
#define ROGUE_LABEL 		5
#define ROGUE_SLIDER		6
#define ROGUE_BUTTON		7

#include "widget/panel.h"
#include "widget/hbox.h"
#include "widget/vbox.h"
#include "widget/rect.h"
#include "widget/label.h"
#include "widget/slider.h"
#include "widget/button.h"

DrawFuncPtr drawFuncs[] =
{
	NULL,
	Panel_draw,
	HBox_draw,
	VBox_draw,
	Rect_draw,
	Label_draw,
	Slider_draw,
	Button_draw,
};


void rogue_begin(Window* win)
{
	window = win;
	if(!root)
	{
		root = _Node_create();
		root->type = ROGUE_VBOX;
	}

	currentParent = root;
	root->childrenCount = 0;
	current = currentParent->firstChild;
}

void rogue_end()
{
	if(!root) return;
	if(!window) return;
	
	xPtr = 0;
	yPtr = 0;

	uint32 width = window->width;
	uint32 height = window->height;
	
	current = root;
	currentParent = NULL;

	ROGUE_NODE_DRAW(&width, &height);
}



void rogue_Panel_begin()
{	
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();

	Panel_set();

	ROGUE_NODE_CHILDRENCOUNT_RESET();
	ROGUE_NODE_GOTO_CHILD();
}

void rogue_Panel_end()
{
	if(!currentParent) return;

	if(currentParent->type != ROGUE_PANEL) return;
	if(!currentParent->parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}



void rogue_HBox_begin()
{
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();

	HBox_set();

	ROGUE_NODE_CHILDRENCOUNT_RESET();
	ROGUE_NODE_GOTO_CHILD();
}

void rogue_HBox_end()
{
	if(!currentParent) return;

	if(currentParent->type != ROGUE_HBOX) return;
	if(!currentParent->parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}



void rogue_VBox_begin()
{
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();
	
	VBox_set();
	ROGUE_NODE_CHILDRENCOUNT_RESET();
	ROGUE_NODE_GOTO_CHILD();
}

void rogue_VBox_end()
{
	if(!currentParent) return;

	if(currentParent->type != ROGUE_VBOX) return;
	if(!currentParent->parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}



void rogue_Rect(Color color)
{
	if(!currentParent) return;
	
	ROGUE_NODE_MAKE_NEXT();

	Rect_set(color);
}



void rogue_Label(char* text)
{
	if(!currentParent) return;

	ROGUE_NODE_MAKE_NEXT();

	Label_set(text);
}



float rogue_Slider()
{
	if(!currentParent) return 0;

	ROGUE_NODE_MAKE_NEXT();

	return Slider_set();
}



bool32 rogue_Button_begin()
{
	if(!currentParent) return false;

	ROGUE_NODE_MAKE_NEXT();

	bool32 value = Button_set();	
	
	ROGUE_NODE_CHILDRENCOUNT_RESET();
	ROGUE_NODE_GOTO_CHILD();
	
	return value;
}

void rogue_Button_end()
{	
	if(!currentParent) return;

	if(currentParent->type != ROGUE_BUTTON) return;
	if(!currentParent->parent) return;
	
	ROGUE_NODE_GOTO_PARENT();
}

bool32 rogue_ButtonL(char* text)
{
	if(!currentParent) return false;

	ROGUE_NODE_MAKE_NEXT();

	bool32 value = Button_set();	
	
	ROGUE_NODE_CHILDRENCOUNT_RESET();
	ROGUE_NODE_GOTO_CHILD();
	
	rogue_Label(text);

	ROGUE_NODE_GOTO_PARENT();

	return value;
}
