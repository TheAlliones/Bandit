#include "rogue.h"
#include "node.h"
#include "render.h"

#include "../window.h"

Window* window = NULL;
rogue_Node* root = NULL;

#define ROGUE_WINDOW_WIDTH window->width

#define ROGUE_WINDOW_HEIGHT window->height

#define	ROGUE_MOUSE_PRESSED(button) Window_isMouseButtonPressed(window, button)

#define	ROGUE_MOUSE_DOWN(button) Window_isMouseButtonDown(window, button)

#define	ROGUE_MOUSE_UP(button) Window_isMouseButtonUp(window, button)

#define	ROGUE_MOUSE_X() Window_getMouseX(window)

#define	ROGUE_MOUSE_Y() Window_getMouseY(window)

#define ROGUE_NONE			__COUTNER__
#define ROGUE_PANEL			__COUNTER__
#define ROGUE_HBOX			__COUNTER__
#define ROGUE_VBOX			__COUNTER__
#define ROGUE_RECT	  		__COUNTER__
#define ROGUE_LABEL 		__COUNTER__
#define ROGUE_SLIDER		__COUNTER__
#define ROGUE_BUTTON		__COUNTER__
#define ROGUE_TESTER		__COUNTER__

#include "widget/panel.h"
#include "widget/hbox.h"
#include "widget/vbox.h"
#include "widget/rect.h"
#include "widget/label.h"
#include "widget/slider.h"
#include "widget/button.h"
#include "widget/tester.h"

LayoutFuncPtr layoutFuncs[] =
{
	NULL,
	Panel_layout,
	HBox_layout,
	VBox_layout,
	Rect_layout,
	Label_layout,
	Slider_layout,
	Button_layout,
	Tester_layout,
};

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
	Tester_draw,
};



void rogue_Style_begin(rogue_Style* style)
{
	currentStyle = style;
}

void rogue_Style_end()
{
	currentStyle = &defaultStyle;
}



void rogue_begin(Window* win)
{
	window = win;
	if(!root)
	{
		root = _Node_create();
		current = root;
		VBox_set();
	}

	currentParent = root;
	root->relation.childrenCount = 0;
	current = currentParent->relation.firstChild;
	
	currentStyle = &defaultStyle;
}

void rogue_end()
{
	if(!root) return;
	if(!window) return;

	xPtr = 0;
	yPtr = 0;

	current = root;
	currentParent = NULL;
	
	rogue_Node* iChild;

	uint32 availableWidth;
	uint32 availableHeight;
	
	uint32 totalWidthSpacing; 
	uint32 totalHeightSpacing;
	
	int32 emptySpace;
	int32 frontSpace;
	int32 minorFrontDifference;
	int32 minorFrontSpace;
	
	current->layout.width = window->width;
	current->layout.height = window->height;

	goto layout_node_fromroot;

layout_node:
	availableWidth = 
		currentParent->layout.width - 
			((2 * currentParent->layout.padding) + 
			 	((currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
					(currentParent->layout.childrenWidth):
				(0)));
	
	availableHeight = 
		currentParent->layout.height - 
			((2 * currentParent->layout.padding) + 
			 	((currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
					(currentParent->layout.childrenHeight):
				(0)));
	
	current->layout.width = 
			(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
				((availableWidth * current->style->grow) / currentParent->layout.totalGrow) : 
			(availableWidth);
		
	current->layout.height = 
			(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? 
				((availableHeight * current->style->grow) / currentParent->layout.totalGrow) : 
			(availableHeight);

	currentParent->layout.childrenWidth = 
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(currentParent->layout.childrenWidth + current->layout.width) :
		MAX(currentParent->layout.childrenWidth , current->layout.height);	

	currentParent->layout.childrenHeight = 
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? 
			(currentParent->layout.childrenHeight + current->layout.height) :
		MAX(currentParent->layout.childrenHeight , current->layout.height);

	currentParent->layout.totalGrow -= current->style->grow;

layout_node_fromroot:
	current->layout.padding = MIN(ROGUE_WINDOW_WIDTH, ROGUE_WINDOW_HEIGHT) * (current->style->padding / 1000.0f);
	current->layout.spacing = MIN(ROGUE_WINDOW_WIDTH, ROGUE_WINDOW_HEIGHT) * (current->style->spacing / 1000.0f);

	totalWidthSpacing  = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		(0);
	totalHeightSpacing = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL ?
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		0);

	current->layout.childrenWidth = totalWidthSpacing;
	current->layout.childrenHeight = totalHeightSpacing;

	iChild = current->relation.firstChild;
	current->layout.totalGrow = 0;
	while(iChild)
	{
		current->layout.totalGrow += iChild->style->grow;
		iChild = iChild->relation.next;
	}
	
	if(current->relation.childrenCount > 0) goto layout_next_firstchild;
	if(current->relation.next) 				goto layout_next_nextchild;
	if(current->relation.parent)			goto layout_current_finished;

	goto layout_finished;

layout_next_firstchild:
	currentParent = current;
	current = current->relation.firstChild;
	goto layout_node;

layout_next_nextchild:
	current = current->relation.next;
	goto layout_node;

layout_current_finished:	
	current = currentParent;
	currentParent = current->relation.parent;

	emptySpace =
		(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
			(current->layout.width - (current->layout.childrenWidth + 2 * current->layout.padding)) :
		(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
			(current->layout.height - (current->layout.childrenHeight + 2 * current->layout.padding)) :
		(0);


	frontSpace =
		(current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
			(0) :
		(current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
			(emptySpace) :
		(current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
			(emptySpace / 2) :
		(current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
			((current->relation.childrenCount != 1 ? 
				(0) : 
			(emptySpace / 2))):
		(current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
			(emptySpace / (current->relation.childrenCount + 1)) :
		(0);

	current->relation.firstChild->layout.x = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
			(frontSpace):
		(0);

	current->relation.firstChild->layout.y = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
			(frontSpace):
		(0);

	current->layout.spacing =
		(current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
			(current->layout.spacing):
		(current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
			(current->layout.spacing):
		(current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
			(current->layout.spacing):
		(current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
			(current->layout.spacing + emptySpace / (((1) > (current->relation.childrenCount - 1)) ? (1) : (current->relation.childrenCount - 1))) :
		(current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
			(current->layout.spacing + emptySpace / (current->relation.childrenCount + 1))
		: (0);

	if(current->relation.next) 				goto layout_next_nextchild;
	if(current->relation.parent)			goto layout_current_finished;

	goto layout_finished;

layout_finished:
	renderBegin(window->renderContext);
	
	current = root;
	currentParent = NULL;
	
	current->layout.x = 0;
	current->layout.y = 0;
	
	goto render_node_fromroot;

render_node:

	if(current->relation.next)
	{
		current->relation.next->layout.x = current->layout.x;
		if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) current->relation.next->layout.x += current->layout.width + currentParent->layout.spacing;
		
		current->relation.next->layout.y = current->layout.y;
		if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) current->relation.next->layout.y += current->layout.height + currentParent->layout.spacing;
	}

	minorFrontDifference =
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
			(currentParent->layout.height - (current->layout.height + 2 * currentParent->layout.padding)):
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
			(currentParent->layout.width - (current->layout.width + 2 * currentParent->layout.padding)):
		(0);

	minorFrontSpace = 
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_FRONT) ?
			(0):
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_BACK) ?
			(minorFrontDifference):
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_CENTER) ?
			(minorFrontDifference / 2):
		(0);
	
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) current->layout.y += minorFrontSpace;
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) current->layout.x += minorFrontSpace;

render_node_fromroot:
	ROGUE_DRAW_RECT(current->layout.x, current->layout.y, current->layout.width, current->layout.height, 5, ROGUE_COLOR_BORDER);
	ROGUE_DRAW_RECT(current->layout.x+5, current->layout.y+5, current->layout.width-10, current->layout.height-10, 5, ROGUE_COLOR_PRIMARY);

	if(current->relation.childrenCount > 0) goto render_next_firstchild;
	if(current->relation.next) 				goto render_next_nextchild;
	if(current->relation.parent)			goto render_current_finished;

	goto render_finished;

render_next_firstchild:
	currentParent = current;
	current = current->relation.firstChild;

	current->layout.x += currentParent->layout.x;
	current->layout.y += currentParent->layout.y;

	current->layout.x += currentParent->layout.padding;
	current->layout.y += currentParent->layout.padding;
	
	goto render_node;

render_next_nextchild:
	current = current->relation.next;	

	goto render_node;

render_current_finished:
	current = currentParent;
	currentParent = current->relation.parent;
	
	if(current->relation.next) 				goto render_next_nextchild;
	if(current->relation.parent)			goto render_current_finished;

	goto render_finished;

render_finished:
	renderEnd(window->renderContext);

}


void rogue_Generic_end()
{
	if(!currentParent) return;

	if(!currentParent->relation.parent) return;
	ROGUE_NODE_GOTO_PARENT();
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
	if(!currentParent->relation.parent) return;
	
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
	if(!currentParent->relation.parent) return;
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
	if(!currentParent->relation.parent) return;
	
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
	if(!currentParent->relation.parent) return;
	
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

void rogue_Tester(uint32 width, uint32 height)
{
	if(!currentParent) return;
	
	ROGUE_NODE_MAKE_NEXT();

	Tester_set(width,height);
}


