#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

typedef struct Window Window;



#define ROGUE_SIZE_GROW						0
#define ROGUE_SIZE_PIXEL					1
#define ROGUE_SIZE_PERCENT_WINDOW			2
#define ROGUE_SIZE_RELATIVE					3

typedef struct rogue_Size
{
	uint32 value;
	uint16 type;
	bool16 wrap;
} rogue_Size;



#define ROGUE_STYLE_DIRECTION_HORIZONTAL	0
#define ROGUE_STYLE_DIRECTION_VERTICAL		1

#define ROGUE_STYLE_LAYOUT_FRONT			0
#define ROGUE_STYLE_LAYOUT_BACK				1
#define ROGUE_STYLE_LAYOUT_CENTER			2
#define ROGUE_STYLE_LAYOUT_SPACED			3
#define ROGUE_STYLE_LAYOUT_PADDED			4

#define ROGUE_STYLE_ARRANGEMENT_FRONT		0
#define ROGUE_STYLE_ARRANGEMENT_BACK		1
#define ROGUE_STYLE_ARRANGEMENT_CENTER		2

typedef struct rogue_Style
{
	rogue_Size width;
	rogue_Size height;
	uint32 grow;
	uint32 padding;
	uint32 direction;
	uint32 spacing;
	uint32 layout;
	uint32 arrangment;
} rogue_Style;



void rogue_begin(Window* window);
void rogue_end();



void rogue_Style_apply(rogue_Style* style);



void rogue_Panel_begin();
void rogue_Panel_end();


void rogue_HBox_begin();
void rogue_VBox_begin();
void rogue_Box_end();


void rogue_Rect(Color color);


void rogue_Label(char* text);


float rogue_Slider();


bool32 rogue_Button_begin();
void rogue_Button_end();

typedef void (*rogue_CanvasDrawFunc)(uint32 width, uint32 height);
void rogue_Canvas(rogue_CanvasDrawFunc drawFunc, Color clearColor);
void rogue_Canvas_drawRect(int32 x, int32 y, uint32 width, uint32 height, uint32 roundness, Color color);
void rogue_Canvas_drawCircle(int32 x, int32 y, uint32 size, Color color);

#endif /* ROGUE_H */
