#ifndef ROGUE_NODE_H
#define ROGUE_NODE_H

#include "../base.h"

#include <stdlib.h>

typedef struct rogue_Node rogue_Node;
typedef uint8 rogue_NodeType;

typedef void (*LayoutFuncPtr)(uint32* width, uint32* height);
typedef void (*UpdateFuncPtr)();
typedef void (*DrawFuncPtr)();

extern LayoutFuncPtr layoutFuncs[];
extern UpdateFuncPtr updateFuncs[];
extern DrawFuncPtr drawFuncs[];

typedef union rogue_NodeData
{
	void*   p;
	float   f[2];
	bool8   b[8];
	int32   i[2];
	uint32  u[2];
	Color   c[2];
} rogue_NodeData;

typedef struct rogue_NodeLayout
{
	int32 x;
	int32 y;
	uint32 width;
	uint32 height;
} rogue_NodeLayout;

typedef struct rogue_Node
{
	rogue_NodeType type;
	rogue_NodeLayout layout;
	rogue_Node* parent;
	rogue_Node* firstChild;
	rogue_Node* lastChild;
	rogue_Node* next;
	uint32 childrenCount;
	rogue_NodeData data;
} rogue_Node;


rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->type = 0;
	node->layout.x = 0;
	node->layout.y = 0;
	node->layout.width = 0;
	node->layout.height = 0;
	node->childrenCount = 0;
	node->parent = NULL;
	node->firstChild = NULL;
	node->lastChild = NULL;
	node->next = NULL;
	node->data.p = NULL;
	return node;
}

rogue_Node* current = NULL;
rogue_Node* currentParent = NULL;

#define ROGUE_NODE_MAKE_NEXT() do{\
	if(!current)\
	{\
		current = _Node_create();\
		currentParent->firstChild = current;\
		currentParent->lastChild = current;\
	}\
	else if(currentParent->childrenCount == 0)\
	{\
		current = current;\
	}\
	else if(!current->next)\
	{\
		rogue_Node* n = _Node_create();\
		current->next = n;\
		currentParent->lastChild = n;\
		current = n;\
	}\
	else\
	{\
		current = current->next;\
	}\
	current->parent = currentParent;\
	currentParent->childrenCount++;\
}while(0)\

#define ROGUE_NODE_GOTO_CHILD() do{currentParent = current; current = current->firstChild;}while(0)

#define ROGUE_NODE_GOTO_PARENT() do{current = currentParent; currentParent = current->parent;}while(0)

#define ROGUE_NODE_GOTO_NEXT() do{current = current->next;}while(0)

#define ROGUE_NODE_LAYOUT(cw,ch) do {if(layoutFuncs[current->type]) layoutFuncs[current->type](cw,ch);}while(0)

#define ROGUE_NODE_UPDATE() do {if(updateFuncs[current->type]) updateFuncs[current->type]();}while(0)

#define ROGUE_NODE_DRAW() do {if(drawFuncs[current->type]) drawFuncs[current->type]();}while(0)

#define ROGUE_NODE_TYPE current->type

#define ROGUE_NODE_TYPE_SET(t) do{current->type = t;}while(0)

#define ROGUE_NODE_LAYOUT_X current->layout.x

#define ROGUE_NODE_LAYOUT_X_SET(v) do{current->layout.x = v;}while(0)

#define ROGUE_NODE_LAYOUT_Y current->layout.y

#define ROGUE_NODE_LAYOUT_Y_SET(v) do{current->layout.y = v;}while(0)

#define ROGUE_NODE_LAYOUT_WIDTH current->layout.width

#define ROGUE_NODE_LAYOUT_WIDTH_SET(v) do{current->layout.width = v;}while(0)

#define ROGUE_NODE_LAYOUT_HEIGHT current->layout.height

#define ROGUE_NODE_LAYOUT_HEIGHT_SET(v) do{current->layout.height = v;}while(0)

#define ROGUE_NODE_CHILDRENCOUNT current->childrenCount

#define ROGUE_NODE_CHILDRENCOUNT_RESET() do{current->childrenCount = 0;}while(0)

#define ROGUE_NODE_DATA_POINTER current->data.p;

#define ROGUE_NODE_DATA_POINTER_SET(d) do{current->data.p = d;}while(0)

#define ROGUE_NODE_DATA_COLOR(i) &current->data.c[i]

#define ROGUE_NODE_DATA_COLOR_SET(i,d) do{current->data.c[i][0] = d[0];current->data.c[i][1] = d[1];current->data.c[i][2] = d[2];current->data.c[i][3] = d[3];}while(0)

#define ROGUE_NODE_DATA_BOOL(i) current->data.b[i]

#define ROGUE_NODE_DATA_BOOL_SET(i,d) do{current->data.b[i] = d;}while(0)

#define ROGUE_NODE_DATA_FLOAT(i) current->data.f[i]

#define ROGUE_NODE_DATA_FLOAT_SET(i,d) do{current->data.f[i] = d;}while(0)

#define ROGUE_NODE_DATA_INT(i) current->data.i[i]

#define ROGUE_NODE_DATA_INT_SET(i,d) do{current->data.i[i] = d;}while(0)

#define ROGUE_NODE_DATA_UINT(i) current->data.u[i]

#define ROGUE_NODE_DATA_UINT_SET(i,d) do{current->data.u[i] = d;}while(0)

#endif /* ROGUE_NODE_H */
