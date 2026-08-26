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

#ifndef ROGUE_WINDOW_WIDTH
#define ROGUE_WINDOW_WIDTH 0
#endif /* ROGUE_WINDOW_WIDTH */

#ifndef ROGUE_WINDOW_HEIGHT
#define ROGUE_WINDOW_HEIGHT 0
#endif /* ROGUE_WINDOW_HEIGHT */

#ifndef ROGUE_DRAW_DEPTH
#define ROGUE_DRAW_DEPTH 0
#endif /* ROGUE_DRAW_DEPTH */

#ifndef ROGUE_DRAW_DEPTH_SKIP
#define ROGUE_DRAW_DEPTH_SKIP() do{}while(0)
#endif /* ROGUE_DRAW_DEPTH_SKIP */

#ifndef ROGUE_DRAW_INSTRUCTION
#define	ROGUE_DRAW_INSTRUCTION NULL
#endif /* ROGUE_DRAW_INSTRUCTION */

#ifndef ROGUE_DRAW_RECT
#define	ROGUE_DRAW_RECT(x, y, width, height, roundness, color){(void)(x);(void)(y);(void)(width),(void)(height);(void)(roundness);(void)(color);}
#endif /* ROGUE_DRAW_RECT */

#ifndef ROGUE_DRAW_RECT_D
#define	ROGUE_DRAW_RECT_D(d, x, y, width, height, roundness, color){(void)(d);(void)(x);(void)(y);(void)(width),(void)(height);(void)(roundness);(void)(color);}
#endif /* ROGUE_DRAW_RECT_D */

#ifndef ROGUE_DRAW_CIRCLE
#define	ROGUE_DRAW_CIRCLE(x, y, radius, color){(void)(x);(void)(y);(void)(radius);(void)(color);}
#endif /* ROGUE_DRAW_CIRCLE */

#ifndef ROGUE_DRAW_CIRCLE_D
#define	ROGUE_DRAW_CIRCLE_D(d, x, y, radius, color){(void)(d);(void)(x);(void)(y);(void)(radius);(void)(color);}
#endif /* ROGUE_DRAW_CIRCLE_D */

#ifndef ROGUE_DRAW_TEXT
#define	ROGUE_DRAW_TEXT(x, y, size, color, text){(void)(x);(void)(y);(void)(size);(void)(color);(void)(text);}
#endif /* ROGUE_DRAW_TEXT */

#ifndef ROGUE_DRAW_TEXT_D
#define	ROGUE_DRAW_TEXT_D(d,x, y, size, color, text){(void)(d);(void)(x);(void)(y);(void)(size);(void)(color);(void)(text);}
#endif /* ROGUE_DRAW_TEXT_D */

#ifndef ROGUE_DRAW_OFFSET
#define	ROGUE_DRAW_OFFSET(x, y){(void)(x);(void)(y);}
#endif /* ROGUE_DRAW_OFFSET */

#ifndef ROGUE_DRAW_OFFSET_P
#define	ROGUE_DRAW_OFFSET_P(p, x, y){(void)(p);(void)(x);(void)(y);}
#endif /* ROGUE_DRAW_OFFSET */

#ifndef ROGUE_MOUSE_PRESSED
#define	ROGUE_MOUSE_PRESSED(button)(button)
#endif /* ROGUE_MOUSE_PRESSED */

#ifndef ROGUE_MOUSE_DOWN
#define	ROGUE_MOUSE_DOWN(button)(button)
#endif /* ROGUE_MOUSE_DOWN */

#ifndef ROGUE_MOUSE_UP
#define	ROGUE_MOUSE_UP(button)(button)
#endif /* ROGUE_MOUSE_UP */

#ifndef ROGUE_MOUSE_X
#define	ROGUE_MOUSE_X() 0
#endif /* ROGUE_MOUSE_X */

#ifndef ROGUE_MOUSE_Y
#define	ROGUE_MOUSE_Y() 0
#endif /* ROGUE_MOUSE_Y */

#ifndef ROGUE_NODE_GOTO_CHILD
#define ROGUE_NODE_GOTO_CHILD() do{}while(0)
#endif /* ROGUE_NODE_GOTO_CHILD */

#ifndef ROGUE_NODE_GOTO_PARENT
#define ROGUE_NODE_GOTO_PARENT() do{}while(0)
#endif /* ROGUE_NODE_GOTO_PARENT */

#ifndef ROGUE_NODE_GOTO_NEXT
#define ROGUE_NODE_GOTO_NEXT() do{}while(0)
#endif /* ROGUE_NODE_GOTO_NEXT */

#ifndef ROGUE_NODE_LAYOUT
#define ROGUE_NODE_LAYOUT(cw,ch) do{(void)cw;(void)ch;}while(0)
#endif /* ROGUE_NODE_LAYOUT */

#ifndef ROGUE_NODE_UPDATE
#define ROGUE_NODE_UPDATE() do{}while(0)
#endif /* ROGUE_NODE_UPDATE */

#ifndef ROGUE_NODE_DRAW
#define ROGUE_NODE_DRAW() do{}while(0)
#endif /* ROGUE_NODE_DRAW */

#ifndef ROGUE_NODE_TYPE
#define ROGUE_NODE_TYPE 0
#endif /* ROGUE_NODE_TYPE */

#ifndef ROGUE_NODE_TYPE_SET
#define ROGUE_NODE_TYPE_SET(type) do{(void)(type);}while(0)
#endif /* ROGUE_NODE_TYPE_SET */

#ifndef ROGUE_NODE_LAYOUT_X
#define ROGUE_NODE_LAYOUT_X 0
#endif /* ROGUE_NODE_LAYOUT_X */

#ifndef ROGUE_NODE_LAYOUT_X_SET
#define ROGUE_NODE_LAYOUT_X_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_X_SET */

#ifndef ROGUE_NODE_LAYOUT_Y
#define ROGUE_NODE_LAYOUT_Y 0
#endif /* ROGUE_NODE_LAYOUT_Y */

#ifndef ROGUE_NODE_LAYOUT_Y_SET
#define ROGUE_NODE_LAYOUT_Y_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_Y_SET */

#ifndef ROGUE_NODE_LAYOUT_WIDTH
#define ROGUE_NODE_LAYOUT_WIDTH 0
#endif /* ROGUE_NODE_LAYOUT_WIDTH */

#ifndef ROGUE_NODE_LAYOUT_WIDTH_SET
#define ROGUE_NODE_LAYOUT_WIDTH_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_WIDTH_SET */

#ifndef ROGUE_NODE_LAYOUT_HEIGHT
#define ROGUE_NODE_LAYOUT_HEIGHT 0
#endif /* ROGUE_NODE_LAYOUT_HEIGHT */

#ifndef ROGUE_NODE_LAYOUT_HEIGHT_SET
#define ROGUE_NODE_LAYOUT_HEIGHT_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_HEIGHT_SET */

#ifndef ROGUE_NODE_CHILDRENCOUNT
#define ROGUE_NODE_CHILDRENCOUNT 0
#endif /* ROGUE_NODE_CHILDRENCOUNT */

#ifndef ROGUE_NODE_DATA_POINTER
#define ROGUE_NODE_DATA_POINTER NULL
#endif /* ROGUE_NODE_DATA_POINTER */

#ifndef ROGUE_NODE_DATA_POINTER_SET
#define ROGUE_NODE_DATA_POINTER_SET(data) do{(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#ifndef ROGUE_NODE_DATA_COLOR
#define ROGUE_NODE_DATA_COLOR(i) {0}
#endif /* ROGUE_NODE_DATA_COLOR */

#ifndef ROGUE_NODE_DATA_COLOR_SET
#define ROGUE_NODE_DATA_COLOR_SET(i,data) do{(void)i;(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#ifndef ROGUE_NODE_DATA_BOOL
#define ROGUE_NODE_DATA_BOOL(i) 0
#endif /* ROGUE_NODE_DATA_BOOL */

#ifndef ROGUE_NODE_DATA_BOOL_SET
#define ROGUE_NODE_DATA_BOOL_SET(i,data) do{(void)i;(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#ifndef ROGUE_NODE_DATA_FLOAT
#define ROGUE_NODE_DATA_FLOAT(i) 0
#endif /* ROGUE_NODE_DATA_FLOAT */

#ifndef ROGUE_NODE_DATA_FLOAT_SET
#define ROGUE_NODE_DATA_FLOAT_SET(i,data) do{(void)i;(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#ifndef ROGUE_NODE_DATA_INT
#define ROGUE_NODE_DATA_INT(i) 0
#endif /* ROGUE_NODE_DATA_INT */

#ifndef ROGUE_NODE_DATA_INT_SET
#define ROGUE_NODE_DATA_INT_SET(i,data) do{(void)i;(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#ifndef ROGUE_NODE_DATA_UINT
#define ROGUE_NODE_DATA_UINT(i) 0
#endif /* ROGUE_NODE_DATA_UINT */

#ifndef ROGUE_NODE_DATA_UINT_SET
#define ROGUE_NODE_DATA_UINT_SET(i,data) do{(void)i;(void)data;}while(0)
#endif /* ROGUE_NODE_DATA_SET */

#endif /* ROGUE_WIDGET_H */
