#ifndef ROGUE_WIDGET_H
#define ROGUE_WIDGET_H


#ifndef ROGUE_XPTR
#define ROGUE_XPTR 0
#endif /* ROGUE_XPTR */

#ifndef ROGUE_XPTR_SET
#define ROGUE_XPTR_SET(value) {(void) (value);}
#endif /* ROGUE_XPTR_SET */

#ifndef ROGUE_XPTR_ADD
#define ROGUE_XPTR_ADD(value) {(void) (value);}
#endif /* ROGUE_XPTR_ADD */

#ifndef ROGUE_YPTR
#define ROGUE_YPTR 0
#endif /* ROGUE_YPTR */

#ifndef ROGUE_YPTR_SET
#define ROGUE_YPTR_SET(value) {(void) (value);}
#endif /* ROGUE_YPTR_SET */

#ifndef ROGUE_YPTR_ADD
#define ROGUE_YPTR_ADD(value) {(void) (value);}
#endif /* ROGUE_YPTR_ADD */

#ifndef ROGUE_DRAW_RECT
#define	ROGUE_DRAW_RECT(x, y, width, height, roundness, color){(void)(x);(void)(y);(void)(width),(void)(height);(void)(roundness);(void)(color);}
#endif /* ROGUE_DRAW_TEXT */

#ifndef ROGUE_DRAW_CIRCLE
#define	ROGUE_DRAW_CIRCLE(x, y, radius, color){(void)(x);(void)(y);(void)(radius);(void)(color);}
#endif /* ROGUE_DRAW_CIRCLE */

#ifndef ROGUE_DRAW_TEXT
#define	ROGUE_DRAW_TEXT(x, y, size, color, text){(void)(x);(void)(y);(void)(size);(void)(color);(void)(text);}
#endif /* ROGUE_DRAW_TEXT */

#ifndef ROGUE_MOUSE_PRESSED
#define	ROGUE_MOUSE_PRESSED(button)(button)
#endif /* ROGUE_MOUSE_PRESSED */

#ifndef ROGUE_MOUSE_UP
#define	ROGUE_MOUSE_UP(button)(button)
#endif /* ROGUE_MOUSE_UP */

#ifndef ROGUE_MOUSE_X
#define	ROGUE_MOUSE_X() 0
#endif /* ROGUE_MOUSE_X */

#ifndef ROGUE_MOUSE_Y
#define	ROGUE_MOUSE_Y() 0
#endif /* ROGUE_MOUSE_Y */

#ifndef ROGUE_NODE_CURRENT_TYPE
#define ROGUE_NODE_CURRENT_TYPE 0
#endif /* ROGUE_NODE_CURRENT_TYPE */

#ifndef ROGUE_NODE_CURRENT_CHILDRENCOUNT
#define ROGUE_NODE_CURRENT_CHILDRENCOUNT 0
#endif /* ROGUE_NODE_CURRENT_CHILDRENCOUNT */

#ifndef ROGUE_NODE_CURRENT_DRAW_CHILD
#define ROGUE_NODE_CURRENT_DRAW_CHILD(w,h,pw,ph){(void)(w);(void)(h);(void)(pw);(void)(ph);}
#endif /* ROGUE_NODE_CURRENT_DRAW_CHILD */

#ifndef ROGUE_NODE_CURRENT_TYPE_SET
#define ROGUE_NODE_CURRENT_TYPE_SET(type) do{(void)(type);}while(0)
#endif /* ROGUE_NODE_CURRENT_TYPE_SET */

#ifndef ROGUE_NODE_CURRENT_DATA
#define ROGUE_NODE_CURRENT_DATA NULL
#endif /* ROGUE_NODE_CURRENT_DATA */

#ifndef ROGUE_NODE_CURRENT_DATA_OLD
#define ROGUE_NODE_CURRENT_DATA_OLD NULL
#endif /* ROGUE_NODE_CURRENT_DATA_OLD */

#ifndef ROGUE_NODE_CURRENT_DATA_NEW
#define ROGUE_NODE_CURRENT_DATA_NEW(data, size) do{(data) = NULL;(void)(size);}while(0);
#endif /* ROGUE_NODE_CURRENT_DATA_NEW */

#ifndef ROGUE_NODE_CURRENT_DATA_KEEP
#define ROGUE_NODE_CURRENT_DATA_KEEP() {};
#endif /* ROGUE_NODE_CURRENT_DATA_KEEP */


#endif /* ROGUE_WIDGET_H */
