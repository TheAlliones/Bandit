#include "rogue.h"
#include "../renderer.h"
#include "../window.h"
#include "../keys.h"
#include "stdlib.h"



#define ROGUE_NODETYPES(...)\
	typedef enum rogue_NodeType\
	{ __VA_ARGS__}\
	rogue_NodeType\

#define NEXT_CHILD(n) ((n)->children[(n)->childrenCount])
#define CURRENT_CHILD(n) ((n)->children[(n)->childrenCount-1])
#define DRAW_NODE(n,w,h) do {n->drawFunc(n,w,h);}while(0)


ROGUE_NODETYPES(
		NONE,
		RECT,
		HPANEL,
		VPANEL,
		SLIDER
		);

typedef union rogue_Data
{
	float  f   ;
	uint32 i   ;
	bool8  b[4];
	Color  c   ;
} rogue_Data;

typedef struct rogue_Node rogue_Node;

typedef void (*DrawFuncPtr)(rogue_Node* node, uint32* width, uint32* height);

typedef struct rogue_Node
{
	rogue_NodeType type;
	DrawFuncPtr drawFunc;
	rogue_Node* parent;
	rogue_Node* children[ROGUE_MAX_CHILDREN];
	uint32 childrenCount;
	rogue_Data d1;
	rogue_Data d2;
} rogue_Node;



rogue_Node* root = NULL;
rogue_Node* current = NULL;

Window* window = NULL;
uint32 xPtr = 0;
uint32 yPtr = 0;

rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->type = NONE;
	node->drawFunc = NULL;
	node->childrenCount = 0;
	node->parent = NULL;
	for(uint32 c = 0; c < ROGUE_MAX_CHILDREN; ++c)
	{
		node->children[c] = NULL;
	}
	node->d1 = (rogue_Data) {0};
	node->d2 = (rogue_Data) {0};

	return node;
}





void _Node_Rect_draw(rogue_Node* node, uint32* width, uint32* height)
{
	(void) node;
	RenderContext_drawRectEx(window->renderContext, xPtr, yPtr, *width, *height, 5, ROGUE_PRIMARY_COLOR);
}

void _Node_Rect_update(rogue_Node* node)
{
	if(node->type == RECT) return;

	node->type = RECT;
	node->drawFunc = _Node_Rect_draw;
}



void _Node_HPanel_draw(rogue_Node* node, uint32* width, uint32* height)
{
	uint32 sXPtr = xPtr;
	uint32 sYPtr = yPtr;
	
	uint32 outerPadding = MAX(*width,*height) * ROGUE_OUTER_PADDING;
	uint32 innerPadding = MAX(*width,*height) * ROGUE_INNER_PADDING;

	uint32 availableWidth = *width-2*outerPadding - innerPadding*(node->childrenCount-1);
	uint32 availableHeight = *height-2*outerPadding;

	RenderContext_drawRectEx(window->renderContext, xPtr, yPtr, *width, *height, 5, ROGUE_SECONDARY_COLOR);

	xPtr = sXPtr + outerPadding;
	yPtr = sYPtr + outerPadding;
	
	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		uint32 childWidth = availableWidth / (node->childrenCount-c);
		uint32 childHeight = availableHeight;

		DRAW_NODE(node->children[c], &childWidth, &childHeight);

		availableWidth -= childWidth;

		xPtr += childWidth;
		xPtr += innerPadding;
		yPtr = sYPtr + outerPadding;
	}

	xPtr = sXPtr;
	yPtr = sYPtr;
}

void _Node_HPanel_update(rogue_Node* node)
{
	node->childrenCount = 0;
	if(node->type == HPANEL) return;

	node->type = HPANEL;
	node->drawFunc = _Node_HPanel_draw;
}



void _Node_VPanel_draw(rogue_Node* node, uint32* width, uint32* height)
{
	uint32 sXPtr = xPtr;
	uint32 sYPtr = yPtr;

	uint32 outerPadding = MAX(*width,*height) * ROGUE_OUTER_PADDING;
	uint32 innerPadding = MAX(*width,*height) * ROGUE_INNER_PADDING;
	
	uint32 availableWidth = *width-2*outerPadding;
	uint32 availableHeight = *height-2*outerPadding - innerPadding*(node->childrenCount-1);
	
	RenderContext_drawRectEx(window->renderContext, xPtr, yPtr, *width, *height, 5, ROGUE_SECONDARY_COLOR);
	
	xPtr = sXPtr + outerPadding;
	yPtr = sYPtr + outerPadding;

	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		uint32 childWidth = availableWidth;
		uint32 childHeight = availableHeight / (node->childrenCount-c);
		
		DRAW_NODE(node->children[c], &childWidth, &childHeight);

		availableHeight -= childHeight;
		
		xPtr = sXPtr + outerPadding;
		yPtr += childHeight;
		yPtr += innerPadding;
	}
	
	xPtr = sXPtr;
	yPtr = sYPtr;
}

void _Node_VPanel_update(rogue_Node* node)
{
	node->childrenCount = 0;
	if(node->type == VPANEL) return;

	node->type = VPANEL;
	node->drawFunc = _Node_VPanel_draw;
}



void _Node_Slider_draw(rogue_Node* node, uint32* width, uint32* height)
{

	uint32 widgetHeight = MIN(MIN(*height,*width/10),50);
	uint32 scale = widgetHeight/8;

	uint32 knobRadius = scale*3;
	
	uint32 barWidth = *width-2*knobRadius;
	uint32 barHeight = scale*2;
	uint32 barX = xPtr + knobRadius;
	uint32 barY = yPtr + scale*3;
	
	uint32 knobX = barX + barWidth * node->d1.f;
	uint32 knobY = barY + scale;
	
	if(Window_isMouseButtonPressed(window,MOUSE_BUTTON_LEFT))
	{		
		uint32 ds = SQR(Window_getMouseX(window)-knobX)+SQR(Window_getMouseY(window)-knobY);
		node->d2.b[0] = MAX(ds <= knobRadius*knobRadius,node->d2.b[0]);
	}
	if(Window_isMouseButtonUp(window,MOUSE_BUTTON_LEFT)) node->d2.b[0] = false;

	if(node->d2.b[0]) node->d1.f = MIN(MAX(Window_getMouseX(window)-(int32)barX,0)/(float)barWidth,1.0f);

	RenderContext_drawRectEx(window->renderContext, barX, barY, barWidth, barHeight, scale, ROGUE_BORDER_COLOR);
	RenderContext_drawCircle(window->renderContext, knobX, knobY, knobRadius*2, ROGUE_HIGHLIGHT_COLOR);

	*height = widgetHeight;
}

void _Node_Slider_update(rogue_Node* node)
{	
	if(node->type == SLIDER) return;

	node->type = SLIDER;
	node->drawFunc = _Node_Slider_draw;
}





void rogue_begin(Window* win)
{
	window = win;
	if(!root) root = _Node_create();
	_Node_HPanel_update(root);

	current = root;
}

void rogue_end()
{
	if(!root) return;
	if(!window) return;
	
	xPtr = 0;
	yPtr = 0;

	uint32 width = window->width;
	uint32 height = window->height;
	
	DRAW_NODE(root, &width, &height);

	current = NULL;
}



void rogue_Rect()
{
	if(!current) return;
	if(current->childrenCount >= ROGUE_MAX_CHILDREN) return;

	if(!NEXT_CHILD(current)) NEXT_CHILD(current) = _Node_create();

	NEXT_CHILD(current)->parent = current;
	current->childrenCount++;
	_Node_Rect_update(CURRENT_CHILD(current));
}



void rogue_HPanel_begin()
{
	if(!current) return;
	if(current->childrenCount >= ROGUE_MAX_CHILDREN) return;

	if(!NEXT_CHILD(current)) NEXT_CHILD(current) = _Node_create();

	NEXT_CHILD(current)->parent = current;
	current->childrenCount++;
	_Node_HPanel_update(CURRENT_CHILD(current));

	current = CURRENT_CHILD(current);
}

void rogue_HPanel_end()
{
	if(!current) return;
	if(current->type != HPANEL) return;
	if(!current->parent) return;

	current = current->parent;
}



void rogue_VPanel_begin()
{
	if(!current) return;
	if(current->childrenCount >= ROGUE_MAX_CHILDREN) return;

	if(!NEXT_CHILD(current)) NEXT_CHILD(current) = _Node_create();

	NEXT_CHILD(current)->parent = current;
	current->childrenCount++;
	_Node_VPanel_update(CURRENT_CHILD(current));

	current = CURRENT_CHILD(current);
}

void rogue_VPanel_end()
{
	if(!current) return;
	if(current->type != VPANEL) return;
	if(!current->parent) return;

	current = current->parent;
}


void rogue_Slider()
{
	if(!current) return;
	if(current->childrenCount >= ROGUE_MAX_CHILDREN) return;

	if(!NEXT_CHILD(current)) NEXT_CHILD(current) = _Node_create();

	NEXT_CHILD(current)->parent = current;
	current->childrenCount++;
	_Node_Slider_update(CURRENT_CHILD(current));
}

