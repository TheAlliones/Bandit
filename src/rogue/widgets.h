#ifndef ROGUE_WIDGETS_H
#define ROGUE_WIDGETS_H

#include "node.h"
#include "colors.h"
#include "render.h"
#include "../base.h"
#include "../window.h"

extern Window* window;

#define ROGUE_WINDOW_WIDTH window->width

#define ROGUE_WINDOW_HEIGHT window->height

#define	ROGUE_MOUSE_PRESSED(button) Window_isMouseButtonPressed(window, button)

#define	ROGUE_MOUSE_DOWN(button) Window_isMouseButtonDown(window, button)

#define	ROGUE_MOUSE_UP(button) Window_isMouseButtonUp(window, button)

#define	ROGUE_MOUSE_X() Window_getMouseX(window)

#define	ROGUE_MOUSE_Y() Window_getMouseY(window)



enum
{
	ROGUE_NONE		=		__COUNTER__,
	ROGUE_PANEL		=		__COUNTER__,
	ROGUE_BOX		=		__COUNTER__,
	ROGUE_RECT		=  		__COUNTER__,
	ROGUE_LABEL		= 		__COUNTER__,
	ROGUE_SLIDER	=		__COUNTER__,
	ROGUE_BUTTON	=		__COUNTER__,
};


#ifdef ROGUE_WIDGET_IMPLEMENTATION
#undef ROGUE_WIDGET_IMPLEMENTATION

#include "widget/panel.h"
#include "widget/box.h"
#include "widget/rect.h"
#include "widget/label.h"
#include "widget/slider.h"
#include "widget/button.h"


DrawFuncPtr drawFuncs[] =
{
	NULL,
	Panel_draw,
	NULL,
	Rect_draw,
	Label_draw,
	Slider_draw,
	Button_draw,
};

#endif /* ROGUE_WIDGET_IMPLEMENTATION */



#endif /* ROGUE_WIDGETS_H */
