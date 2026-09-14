#ifndef ROGUE_WIDGETS_H
#define ROGUE_WIDGETS_H

#include "node.h"
#include "colors.h"
#include "../base.h"
#include "../window.h"
#include "../renderer.h"

extern Window* window;

extern rogue_Node* current;
extern rogue_Node* currentParent;

extern rogue_Style* userStyle;


#define ROGUE_STYLE_APPLY(defaultStyle) do{\
	current->style = (userStyle) ? (userStyle) : defaultStyle;\
	userStyle = NULL;\
}while(0)

enum
{
	ROGUE_NONE		=		__COUNTER__,
	ROGUE_PANEL		=		__COUNTER__,
	ROGUE_BOX		=		__COUNTER__,
	ROGUE_RECT		=  		__COUNTER__,
	ROGUE_LABEL		= 		__COUNTER__,
	ROGUE_SLIDER	=		__COUNTER__,
	ROGUE_BUTTON	=		__COUNTER__,
	ROGUE_CANVAS	= 		__COUNTER__,
};


#ifdef ROGUE_WIDGET_IMPLEMENTATION
#undef ROGUE_WIDGET_IMPLEMENTATION

#include "widget/panel.h"
#include "widget/box.h"
#include "widget/rect.h"
#include "widget/label.h"
#include "widget/slider.h"
#include "widget/button.h"
#include "widget/canvas.h"

DrawFuncPtr drawFuncs[] =
{
	NULL,
	Panel_draw,
	NULL,
	Rect_draw,
	Label_draw,
	Slider_draw,
	Button_draw,
	Canvas_draw,
};

#endif /* ROGUE_WIDGET_IMPLEMENTATION */



#endif /* ROGUE_WIDGETS_H */
