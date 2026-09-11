#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

typedef struct Window Window;


#define ROGUE_SIZE_GROW						0
#define ROGUE_SIZE_PIXEL					1
#define ROGUE_SIZE_PERCENT_WINDOW			2
#define ROGUE_SIZE_PERCENT_PARENT			3

typedef struct rogue_Size
{
	uint32 value;
	uint16 type;
	bool16 expand;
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

void rogue_Style_begin(rogue_Style* style);
void rogue_Style_end();

void rogue_begin(Window* window);
void rogue_end();

void rogue_Generic_end();

void rogue_Panel_begin();
void rogue_Panel_end();

void rogue_HBox_begin();
void rogue_HBox_end();

void rogue_VBox_begin();
void rogue_VBox_end();

void rogue_Rect(Color color);

void rogue_Label(char* text);

float rogue_Slider();

bool32 rogue_Button_begin();
void rogue_Button_end();
bool32 rogue_ButtonL(char* text);

void rogue_Tester(uint32 width, uint32 height);

#endif /* ROGUE_H */
