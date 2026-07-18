#include "rogue.h"
#include "../renderer.h"
#include "stdlib.h"



#define ROGUE_NODETYPES(...)\
	typedef enum rogue_NodeType\
	{ __VA_ARGS__}\
	rogue_NodeType\

#define NEXT_CHILD(n) ((n)->children[(n)->childrenCount])
#define CURRENT_CHILD(n) ((n)->children[(n)->childrenCount-1])
#define DRAW_NODE(n,w,h) do {n->drawFunc(n,w,h);}while(0)


ROGUE_NODETYPES(
		HPANEL,
		VPANEL,
		RECT,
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



rogue_Node* root;
rogue_Node* current;

RenderContext* renderContext;
uint32 xPtr;
uint32 yPtr;

rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->childrenCount = 0;
	node->parent = NULL;
	for(uint32 c = 0; c < ROGUE_MAX_CHILDREN; ++c)
	{
		node->children[c] = NULL;
	}
	node->d2 = (rogue_Data) {0};
	node->d1 = (rogue_Data) {0};

	return node;
}





void _Node_Rect_draw(rogue_Node* node, uint32* width, uint32* height)
{
	(void) node;
	RenderContext_drawRectEx(renderContext, xPtr, yPtr, *width, *height, 50, ROGUE_PRIMARY_COLOR);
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

	uint32 usedWidth = 0;
	uint32 usedHeight = *height;
	
	RenderContext_drawRectEx(renderContext, xPtr, yPtr, *width, *height, 30, ROGUE_BORDER_COLOR);
	
	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		uint32 childWidth = (*width-usedWidth) / (node->childrenCount-c);
		uint32 childHeight = *height;
		DRAW_NODE(node->children[c], &childWidth, &childHeight);
		usedWidth += childWidth;
		if(childHeight > usedHeight) usedHeight = childHeight;
	
		xPtr = sXPtr + usedWidth;
		yPtr = sYPtr;
	}

	*width = usedWidth;
	*height = usedHeight;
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

	uint32 usedWidth = *width;
	uint32 usedHeight = 0;

	RenderContext_drawRectEx(renderContext, xPtr, yPtr, *width, *height, 30, ROGUE_SECONDARY_COLOR);

	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		uint32 childWidth = *width;
		uint32 childHeight = (*height-usedHeight) / (node->childrenCount-c);

		DRAW_NODE(node->children[c], &childWidth, &childHeight);

		if(childWidth > usedWidth) usedWidth = childWidth;
		usedHeight += childHeight;	

		xPtr = sXPtr;
		yPtr = sYPtr + usedHeight;
	}

	*width = usedWidth;
	*height = usedHeight;
}

void _Node_VPanel_update(rogue_Node* node)
{
	node->childrenCount = 0;
	if(node->type == VPANEL) return;

	node->type = VPANEL;
	node->drawFunc = _Node_VPanel_draw;
}





void rogue_begin()
{
	if(!root) root = _Node_create();
	_Node_HPanel_update(root);

	current = root;
}

void rogue_end(RenderContext* context)
{
	if(!root) return;
	if(!context) return;
	
	xPtr = 0;
	yPtr = 0;

	renderContext = context; 

	uint32 width = renderContext->width;
	uint32 height = renderContext->height;
	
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



