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

#ifndef ROGUE_NODE_DRAW
#define ROGUE_NODE_DRAW() do{}while(0)
#endif /* ROGUE_NODE_DRAW */

#ifndef ROGUE_NODE_TYPE
#define ROGUE_NODE_TYPE 0
#endif /* ROGUE_NODE_TYPE */

#ifndef ROGUE_NODE_TYPE_SET
#define ROGUE_NODE_TYPE_SET(type) do{(void)(type);}while(0)
#endif /* ROGUE_NODE_TYPE_SET */

#ifndef ROGUE_NODE_CHILDRENCOUNT
#define ROGUE_NODE_CHILDRENCOUNT 0
#endif /* ROGUE_NODE_CHILDRENCOUNT */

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

#ifndef ROGUE_NODE_LAYOUT_CHILDRENWIDTH
#define ROGUE_NODE_LAYOUT_CHILDRENWIDTH 0
#endif /* ROGUE_NODE_LAYOUT_CHILDRENWIDTH */

#ifndef ROGUE_NODE_LAYOUT_CHILDRENWIDTH_SET
#define ROGUE_NODE_LAYOUT_CHILDRENWIDTH_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_CHILDRENWIDTH_SET */

#ifndef ROGUE_NODE_LAYOUT_CHILDRENHEIGHT
#define ROGUE_NODE_LAYOUT_CHILDRENHEIGHT 0
#endif /* ROGUE_NODE_LAYOUT_CHILDRENHEIGHT */

#ifndef ROGUE_NODE_LAYOUT_CHILDRENHEIGHT_SET
#define ROGUE_NODE_LAYOUT_CHILDRENHEIGHT_SET(v) do{(void)(v);}while(0)
#endif /* ROGUE_NODE_LAYOUT_CHILDRENHEIGHT_SET */

#ifndef ROGUE_NODE_STYLE_HGROW
#define ROGUE_NODE_STYLE_HGROW 0
#endif /* ROGUE_NODE_STYLE_HGROW */

#ifndef ROGUE_NODE_STYLE_VGROW
#define ROGUE_NODE_STYLE_VGROW 0
#endif /* ROGUE_NODE_STYLE_VGROW */

#ifndef ROGUE_NODE_STYLE_PADDING
#define ROGUE_NODE_STYLE_PADDING 0
#endif /* ROGUE_NODE_STYLE_PADDING */

#ifndef ROGUE_NODE_STYLE_DIRECTION
#define ROGUE_NODE_STYLE_DIRECTION 0
#endif /* ROGUE_NODE_STYLE_DIRECTION */

#ifndef ROGUE_NODE_STYLE_SPACING
#define ROGUE_NODE_STYLE_SPACING 0
#endif /* ROGUE_NODE_STYLE_SPACING */

#ifndef ROGUE_NODE_STYLE_LAYOUT
#define ROGUE_NODE_STYLE_LAYOUT 0
#endif /* ROGUE_NODE_STYLE_LAYOUT */

#ifndef ROGUE_NODE_STYLE_ARRANGEMENT
#define ROGUE_NODE_STYLE_ARRANGEMENT 0
#endif /* ROGUE_NODE_STYLE_ARRANGEMENT */

#ifndef ROGUE_STYLE_DIRECTION_VERTICAL
#define ROGUE_STYLE_DIRECTION_VERTICAL 0
#endif /* ROGUE_STYLE_DIRECTION_VERTICAL */

#ifndef ROGUE_STYLE_DIRECTION_HORIZONTAL
#define ROGUE_STYLE_DIRECTION_HORIZONTAL 0
#endif /* ROGUE_STYLE_DIRECTION_HORIZONTAL */

#ifndef ROGUE_STYLE_LAYOUT_FRONT
#define ROGUE_STYLE_LAYOUT_FRONT 0
#endif /* ROGUE_STYLE_LAYOUT_FRONT */

#ifndef ROGUE_STYLE_LAYOUT_BACK
#define ROGUE_STYLE_LAYOUT_BACK 0
#endif /* ROGUE_STYLE_LAYOUT_BACK */

#ifndef ROGUE_STYLE_LAYOUT_CENTER
#define ROGUE_STYLE_LAYOUT_CENTER 0
#endif /* ROGUE_STYLE_LAYOUT_CENTER */

#ifndef ROGUE_STYLE_LAYOUT_SPACED
#define ROGUE_STYLE_LAYOUT_SPACED 0
#endif /* ROGUE_STYLE_LAYOUT_SPACED */

#ifndef ROGUE_STYLE_LAYOUT_PADDED
#define ROGUE_STYLE_LAYOUT_PADDED 0
#endif /* ROGUE_STYLE_LAYOUT_PADDED */

#ifndef ROGUE_STYLE_ARRANGEMENT_FRONT
#define ROGUE_STYLE_ARRANGEMENT_FRONT 0
#endif /* ROGUE_STYLE_ARRANGEMENT_FRONT */

#ifndef ROGUE_STYLE_ARRANGEMENT_BACK
#define ROGUE_STYLE_ARRANGEMENT_BACK 0
#endif /* ROGUE_STYLE_ARRANGEMENT_BACK */

#ifndef ROGUE_STYLE_ARRANGEMENT_CENTER
#define ROGUE_STYLE_ARRANGEMENT_CENTER 0
#endif /* ROGUE_STYLE_ARRANGEMENT_CENTER */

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

#define ROGUE_WIDGET_CALC_PADDING MIN(ROGUE_WINDOW_WIDTH, ROGUE_WINDOW_HEIGHT) * (ROGUE_NODE_STYLE_PADDING / 1000.0f)
#define ROGUE_WIDGET_CALC_SPACING MIN(ROGUE_WINDOW_WIDTH, ROGUE_WINDOW_HEIGHT) * (ROGUE_NODE_STYLE_SPACING / 1000.0f)

#define ROGUE_WIDGET_CALC_MINOR_SIZE() \
			(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? \
				(ROGUE_NODE_LAYOUT_HEIGHT) : \
			(direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? \
				(ROGUE_NODE_LAYOUT_WIDTH) : \
			(0)	

#define ROGUE_WIDGET_CALC_EMPTY_SPACE(padding)\
			(direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? \
				(ROGUE_NODE_LAYOUT_WIDTH - (ROGUE_NODE_LAYOUT_CHILDRENWIDTH   + 2 * padding)) : \
			(direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? \
				(ROGUE_NODE_LAYOUT_HEIGHT - (ROGUE_NODE_LAYOUT_CHILDRENHEIGHT + 2 * padding)) : \
			(0)

#define ROGUE_WIDGET_CALC_FRONT_SPACE(emptySpace, childrenCount) \
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_FRONT)  ?\
				(0) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_BACK)   ?\
				(emptySpace) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_CENTER) ?\
				(emptySpace / 2) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_SPACED) ?\
				((childrenCount != 1 ? (0) : (emptySpace/2))) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_PADDED) ?\
				(emptySpace / (childrenCount + 1)) :\
			(0)

#define ROGUE_WIDGET_CALC_BETWEEN_SPACE(emptySpace, spacing, childrenCount)	\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_FRONT)  ?\
				(spacing) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_BACK)   ?\
				(spacing) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_CENTER) ?\
				(spacing) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_SPACED) ?\
				(spacing + emptySpace / MAX(1, childrenCount - 1)) :\
			(ROGUE_NODE_STYLE_LAYOUT == ROGUE_STYLE_LAYOUT_PADDED) ?\
				(spacing + emptySpace / (childrenCount + 1)) :\
			(0)

#define ROGUE_WIDGET_CALC_CHILD_FRONT_SPACE(arrangement, minorSize, childMinorSize, padding) \
			(arrangement == ROGUE_STYLE_ARRANGEMENT_FRONT) ?\
				(0):\
			(arrangement == ROGUE_STYLE_ARRANGEMENT_BACK) ?\
				(minorSize - (childMinorSize + 2* padding)) :\
			(arrangement == ROGUE_STYLE_ARRANGEMENT_CENTER) ?\
				((minorSize - (childMinorSize + 2 * padding))/2) :\
			(0)
#endif /* ROGUE_WIDGET_H */
