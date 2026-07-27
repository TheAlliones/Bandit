#include "rogue.h"
#include "node.h"

#define NODE_NONE		0
#define NODE_RECT		1
#define NODE_LABEL 		2
#define NODE_SLIDER		3
#define NODE_HPANEL		4
#define NODE_VPANEL		5

#include "widget/label.h"
#include "widget/rect.h"
#include "widget/slider.h"
#include "widget/hpanel.h"
#include "widget/vpanel.h"

DrawFuncPtr drawFuncs[] =
{
	NULL,
	Label_draw,
	Rect_draw,
	Slider_draw,
	HPanel_draw,
	VPanel_draw,
};



void rogue_begin(Window* win)
{
	window = win;
	if(!root) root = _Node_create();

	current = root;
	current->childrenCount = 0;
	currentChild = root->firstChild;
}

void rogue_end()
{
	if(!root) return;
	if(!current) return;
	if(!window) return;
	
	xPtr = 0;
	yPtr = 0;

	uint32 width = window->width;
	uint32 height = window->height;
	
	//DRAW_NODE(root, &width, &height, width, height);

	current = NULL;
	currentChild = NULL;
}



void rogue_Rect(Color color)
{
	if(!current) return;
	
	NODE_NEXT_CHILD();
	
	Rect_set(color);
}



void rogue_label(const char* text)
{
	if(!current) return;

	NODE_NEXT_CHILD();
	
	Label_set(text);
}



float rogue_Slider()
{
	if(!current) return 0;

	NODE_NEXT_CHILD();
	
	Slider_set();
	return 0;
}



void rogue_HPanel_begin()
{
	if(!current) return;

	NODE_NEXT_CHILD();
	
	HPanel_set();
		
	NODE_MAKE_CURRENT();
}

void rogue_HPanel_end()
{
	if(!current) return;

	if(current->type != ROGUE_HPANEL) return;
	if(!current->parent) return;
	
	MAKE_PARENT();
}



void rogue_VPanel_begin()
{
	if(!current) return;

	NODE_NEXT_CHILD();
	
	HPanel_set();
	
	NODE_MAKE_CURRENT();
}

void rogue_VPanel_end()
{
	if(!current) return;

	if(current->type != ROGUE_VPANEL) return;
	if(!current->parent) return;
	
	MAKE_PARENT();
}


