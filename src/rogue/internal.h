#ifndef ROGUE_INTERNAL_H
#define ROGUE_INTERNAL_H

#include "rogue.h"



//WIDGET REGISTRY
enum
{
	ROGUE_ROOT,
	ROGUE_PANEL,
	ROGUE_BOX,
	ROGUE_RECT,
	ROGUE_LABEL,
	ROGUE_SLIDER,
	ROGUE_BUTTON,
	ROGUE_CANVAS,
	ROGUE_SCROLL,
	ROGUE_CHECKBOX,
	ROGUE_TOGGLE,
	ROGUE_SPACE,
	ROGUE_WIDGET_COUNT,
};

#define ROGUE_DRAW_NODE_FUNCS {\
	NULL,\
	Panel_draw,\
	NULL,\
	Rect_draw,\
	Label_draw,\
	Slider_draw,\
	Button_draw,\
	Canvas_draw,\
	NULL,\
	CheckBox_draw,\
	Toggle_draw,\
	NULL,\
}

#define ROGUE_PREDRAW_NODE_FUNCS {\
	NULL,\
	NULL,\
	NULL,\
	NULL,\
	NULL,\
	NULL,\
	NULL,\
	NULL,\
	Scroll_preDraw,\
	NULL,\
	NULL,\
	NULL,\
}



//Context - Node
typedef struct rogue_Node rogue_Node;
typedef uint8 rogue_NodeType;

typedef struct rogue_NodeRelation
{
	rogue_Node* parent;
	rogue_Node* firstChild;
	rogue_Node* lastChild;
	rogue_Node* next;
	uint32 childrenCount;
	uint32 childIndex;
} rogue_NodeRelation;

rogue_Style rogue_defaultStyle = 
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

typedef struct rogue_NodeStyleData
{
	uint32 relativeFactor;
} rogue_NodeStyleData;

typedef struct rogue_NodeLayout
{
	int32 x;
	int32 y;
	int32 width;
	int32 height;
	int32 childrenWidth;
	int32 childrenHeight;
	uint32 padding;
	uint32 spacing;
	uint32 totalGrow;
	bool16 hgrows;
	bool16 vgrows;
	int32 cashedMaskX;
	int32 cashedMaskY;
	int32 cashedMaskZ;
	int32 cashedMaskW;
} rogue_NodeLayout;

typedef union rogue_NodeData
{
	void*   p[3];
	float   f[6];
	bool16  b[12];
	int32   i[6];
	uint32  u[6];
	Color   c[6];
} rogue_NodeData;

typedef struct rogue_Node
{
	rogue_NodeRelation relation;
	rogue_Style* style;
	rogue_NodeStyleData styleData;
	rogue_NodeLayout layout;
	rogue_NodeData data;
	rogue_NodeType type;
} rogue_Node;

void rogue_Node_reset(rogue_Node* node);

void rogue_NodeTree_grow();
void rogue_NodeTree_layout();
void rogue_NodeTree_draw();

//Context - NodePool
typedef struct rogue_NodePool
{
	rogue_Node* next;
	uint32 size;
	uint32 capacity;
} rogue_NodePool;

void rogue_NodePool_increase();

//Context - Window
typedef struct rogue_Window rogue_Window;

typedef enum rogue_WindowState
{
	ROGUE_WINDOWSTATE_NONE,
	ROGUE_WINDOWSTATE_DRAGGED,
	ROGUE_WINDOWSTATE_RESIZE_NORTH,
	ROGUE_WINDOWSTATE_RESIZE_SOUTH,
	ROGUE_WINDOWSTATE_RESIZE_EAST,
	ROGUE_WINDOWSTATE_RESIZE_WEST,
	ROGUE_WINDOWSTATE_RESIZE_NORTHEAST,
	ROGUE_WINDOWSTATE_RESIZE_NORTHWEST,
	ROGUE_WINDOWSTATE_RESIZE_SOUTHEAST,
	ROGUE_WINDOWSTATE_RESIZE_SOUTHWEST,
} rogue_WindowState;

typedef enum rogue_WindowZone
{
	ROGUE_WINDOWZONE_NONE,
	ROGUE_WINDOWZONE_BAR,
	ROGUE_WINDOWZONE_CONTENT,
	ROGUE_WINDOWZONE_NORTH,
	ROGUE_WINDOWZONE_SOUTH,
	ROGUE_WINDOWZONE_EAST,
	ROGUE_WINDOWZONE_WEST,
	ROGUE_WINDOWZONE_NORTHEAST,
	ROGUE_WINDOWZONE_NORTHWEST,
	ROGUE_WINDOWZONE_SOUTHEAST,
	ROGUE_WINDOWZONE_SOUTHWEST,
} rogue_WindowZone;


typedef struct rogue_Window
{
	//layout
	int32 x;
	int32 y;
	int32 width;
	int32 height;
	//system
	uint64 id;
	bool32 alive;
	rogue_WindowZone hoveredZone;
	rogue_WindowState state;
	//relation
	rogue_Window* next;
	rogue_Window* prev;
	rogue_Window* drawNext;
	rogue_Window* drawPrev;
	//node
	rogue_Node* root;
	rogue_Node* current;
	rogue_Node* parent;

} rogue_Window;

void rogue_Window_reset(rogue_Window* window);
void rogue_Window_init(uint64 id);
void rogue_Window_draw();
void rogue_Window_update();

//Context - WindowPool
typedef struct rogue_WindowPool
{
	rogue_Window* next;
	uint32 size;
	uint32 capacity;
} rogue_WindowPool;

void rogue_WindowPool_increase();


//Context - Input
#define ROGUE_BUTTON_UP 0
#define ROGUE_BUTTON_PRESSED 1
#define ROGUE_BUTTON_DOWN 2
#define ROGUE_BUTTON_RELEASED 3

typedef struct rogue_Input
{
	//WINDOW
	uint32 width;
	uint32 height;
	//MOUSE
	int32 mouseX;
	int32 mouseY;
	uint32 leftMouseButton;
	//INTERNAL
	uint64 hoveredWindow;
}rogue_Input;

//Context - Rendering
typedef struct rogue_RenderInstance_Rect
{
	int16	x;
	int16	y;
	int16	z;
	int16	w;

	int16	mx;
	int16	my;
	int16	mz;
	int16	mw;

	uint16 rtl;
	uint16 rtr;
	uint16 rbl;
	uint16 rbr;

	uint32 depth;
	Color	color;
} rogue_RenderInstance_Rect;

typedef struct rogue_RenderInstance_Text
{
	int16	x;
	int16	y;
	int16	z;
	int16	w;

	int16	mx;
	int16	my;
	int16	mz;
	int16	mw;
	
	uint64 text;

	uint32 depth;
	Color	color;
} rogue_RenderInstance_Text;


typedef union rogue_RenderInstance
{
	rogue_RenderInstance_Rect rect;
	rogue_RenderInstance_Text text;
} rogue_RenderInstance;

typedef struct rogue_RenderQueue
{
	uint32 capacity;
	uint32 size;
	bool32 changed;
	uint32 ssbo;
} rogue_RenderQueue;

void rogue_Render_addRectToQueue(rogue_RenderQueue* queue, int32 x, int32 y, int32 z, int32 w, uint32 rtl, uint32 rtr, uint32 rbl, uint32 rbr, Color color);
void rogue_Render_addTextToQueue(rogue_RenderQueue* queue, int32 x, int32 y, int32 z, int32 w, Color color, uint64 text);

//Context - General
typedef enum rogue_Cursor
{
	ROGUE_CURSOR_NORMAL,
	ROGUE_CURSOR_RESIZE_EW,
	ROGUE_CURSOR_RESIZE_NS,
	ROGUE_CURSOR_RESIZE_NESW,
	ROGUE_CURSOR_RESIZE_NWSE,
} rogue_Cursor;

//Context - Context
extern rogue_Context* rogueContext;
typedef void (*rogue_NodeFunc)(rogue_Node* current);

typedef struct rogue_Context
{
	//User Data
	rogue_mallocFunc mallocFunc;
	void* mallocCtx;
	rogue_updateFunc updateFunc;
	void* updateCtx;
	rogue_Update updateValue;
	rogue_requestFunc requestFunc;
	void* requestCtx;
	//Internal Data
	rogue_NodeFunc drawFuncs[ROGUE_WIDGET_COUNT];
	rogue_NodeFunc preDrawFuncs[ROGUE_WIDGET_COUNT];
	rogue_Input input;
	rogue_WindowPool windowPool;
	rogue_NodePool nodePool;
	int32 mouseOffsetX;
	int32 mouseOffsetY;
	rogue_Cursor cursor;
	rogue_Cursor lastCursor;
	uint32 cursorPriority;
	//Rendering Data
	uint32 vao;
	uint32 depth;
	uint32 fontTexture;
	uint32 rectShader;
	uint32 textShader;
	rogue_RenderQueue* rectStaticQueue;
	rogue_RenderQueue* rectDynamicQueue;
	rogue_RenderQueue* textQueue;
	int32 maskX;
	int32 maskY;
	int32 maskZ;
	int32 maskW;
	//Window
	rogue_Window* rootWindow;
	rogue_Window* rootEndWindow;
	rogue_Window* drawRootWindow;
	rogue_Window* currentWindow;
	rogue_Style* userStyle;
}rogue_Context;

void rogue_Context_createRenderData();
void rogue_Context_update();



#endif /* ROGUE_INTERNAL_H */
