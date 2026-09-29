#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"



//CONTEXT
typedef struct rogue_Context rogue_Context;
typedef struct rogue_Update
{
	uint32 width;
	uint32 height;
	int32 mouseX;
	int32 mouseY;
	bool32 leftMouseDown;
} rogue_Update;

typedef enum rogue_Request
{
	ROGUE_REQUEST_CURSOR_NORMAL,
	ROGUE_REQUEST_CURSOR_RESIZE_EW,
	ROGUE_REQUEST_CURSOR_RESIZE_NS,
	ROGUE_REQUEST_CURSOR_RESIZE_NESW,
	ROGUE_REQUEST_CURSOR_RESIZE_NWSE,
} rogue_Request;

typedef void* (*rogue_mallocFunc)(void* mallocCtx, uint64 size);
typedef void (*rogue_updateFunc)(void* updateCtx, rogue_Update* update);
typedef void (*rogue_requestFunc)(void* requestCtx, rogue_Request request);
rogue_Context* rogue_Context_create(rogue_mallocFunc mallocFunc, void* mallocCtx, rogue_updateFunc updateFunc, void* updateCtx, rogue_requestFunc requestFunc, void* requestCtx);



//ROGUE
void rogue_begin(rogue_Context* context);
void rogue_end();



//WINDOW
void rogue_Window_begin(uint64 id);
void rogue_Window_end();


//WIDGETS
void rogue_Panel_begin();
void rogue_Panel_end();


void rogue_HBox_begin();
void rogue_VBox_begin();
void rogue_Box_end();


void rogue_Rect(Color color);


void rogue_Label(char* text);


float rogue_Slider();
float rogue_Slider_V();
float rogue_Slider_M(float min, float max);
float rogue_Slider_VM(float min, float max);
void  rogue_Slider_R(float* value, float min, float max);
void  rogue_Slider_VR(float* value, float min, float max);


bool32 rogue_Button_begin();
void rogue_Button_end();


typedef void (*rogue_CanvasDrawFunc)(uint32 width, uint32 height);
void rogue_Canvas(rogue_CanvasDrawFunc drawFunc, Color clearColor);
void rogue_Canvas_drawRect(int32 x, int32 y, uint32 width, uint32 height, uint32 roundness, Color color);
void rogue_Canvas_drawCircle(int32 x, int32 y, uint32 size, Color color);


void rogue_VScroll_begin(float scroll);
void rogue_HScroll_begin(float scroll);
void rogue_Scroll_end();


bool32 rogue_CheckBox();
void rogue_CheckBox_R(bool32* value);


bool32 rogue_Toggle();
void rogue_Toggle_R(bool32* value);


void rogue_hSpace();
void rogue_vSpace();



//CONSTANTS
#define ROGUE_WINDOW_BORDER_SIZE 3
#define ROGUE_WINDOW_BAR_SIZE 25
#define ROGUE_WINDOW_MIN_WIDTH 100
#define ROGUE_WINDOW_MIN_HEIGHT 100 + ROGUE_WINDOW_BAR_SIZE

//COLORS
#define ROGUE_COLOR_PRIMARY RGBA(22, 23, 33, 255)
#define ROGUE_COLOR_BORDER RGBA(107, 107, 122, 255)
#define ROGUE_COLOR_HIGHLIGHT RGBA(171, 168, 178, 255)
#define ROGUE_COLOR_TEXT RGBA(231, 220, 220, 255)



//STYLE
#define ROGUE_SIZE_GROW						0
#define ROGUE_SIZE_PIXEL					1
#define ROGUE_SIZE_PERCENT_WINDOW			2
#define ROGUE_SIZE_RELATIVE					3

typedef struct rogue_Size
{
	const uint32 value;
	const uint16 type;
	const bool16 wrap;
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
	const rogue_Size width;
	const rogue_Size height;
	const uint32 grow;
	const uint32 padding;
	const uint32 direction;
	const uint32 spacing;
	const uint32 layout;
	const uint32 arrangment;
} rogue_Style;

void rogue_Style_apply(rogue_Style* style);
void rogue_Style_root(rogue_Style* style);

#endif /* ROGUE_H */
