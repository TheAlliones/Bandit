#ifndef ROGUE_NODE_H
#define ROGUE_NODE_H

#include "../base.h"

#include <stdlib.h>



typedef void (*LayoutFuncPtr)(uint32* width, uint32* height);
typedef void (*DrawFuncPtr)();

extern LayoutFuncPtr layoutFuncs[];
extern DrawFuncPtr drawFuncs[];



typedef struct rogue_Node rogue_Node;

typedef uint8 rogue_NodeType;

typedef struct rogue_NodeLayout
{
	int32 x;
	int32 y;
	uint32 width;
	uint32 height;
	uint32 childrenWidth;
	uint32 childrenHeight;
	uint32 padding;
	uint32 spacing;
} rogue_NodeLayout;

typedef struct rogue_NodeRelation
{
	rogue_Node* parent;
	rogue_Node* firstChild;
	rogue_Node* lastChild;
	rogue_Node* next;
	uint32 childrenCount;
	uint32 childIndex;
} rogue_NodeRelation;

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

typedef struct rogue_NodeStyle
{
	uint32 hGrow;
	uint32 vGrow;
	uint32 padding;
	uint32 direction;
	uint32 spacing;
	uint32 layout;
	uint32 arrangment;
} rogue_NodeStyle;

rogue_NodeStyle defaultStyle = 
{
	.hGrow = 100,
	.vGrow = 100,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

typedef union rogue_NodeData
{
	void*   p;
	float   f[2];
	bool8   b[8];
	int32   i[2];
	uint32  u[2];
	Color   c[2];
} rogue_NodeData;

typedef struct rogue_Node
{
	rogue_NodeType type;
	rogue_NodeLayout layout;
	rogue_NodeRelation relation;
	rogue_NodeStyle* style;
	rogue_NodeData data;
} rogue_Node;

rogue_Node* current = NULL;
rogue_Node* currentParent = NULL;




rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->type = 0;
	node->layout.width = 0;
	node->layout.height = 0;	
	node->layout.childrenWidth = 0;
	node->layout.childrenHeight = 0;
	node->relation.childrenCount = 0;
	node->relation.parent = NULL;
	node->relation.firstChild = NULL;
	node->relation.lastChild = NULL;
	node->relation.next = NULL;
	node->style = &defaultStyle;
	node->data.p = NULL;
	return node;
}

#define ROGUE_NODE_MAKE_NEXT() do{\
	if(!current)\
	{\
		current = _Node_create();\
		currentParent->relation.firstChild = current;\
		currentParent->relation.lastChild = current;\
	}\
	else if(currentParent->relation.childrenCount == 0)\
	{\
		current = current;\
	}\
	else if(!current->relation.next)\
	{\
		rogue_Node* n = _Node_create();\
		current->relation.next = n;\
		currentParent->relation.lastChild = n;\
		current = n;\
	}\
	else\
	{\
		current = current->relation.next;\
	}\
	current->relation.parent = currentParent;\
	current->relation.childIndex = currentParent->relation.childrenCount;\
	currentParent->relation.childrenCount++;\
}while(0)\

#define ROGUE_NODE_GOTO_CHILD() do{currentParent = current; current = current->relation.firstChild;}while(0)

#define ROGUE_NODE_GOTO_PARENT() do{current = currentParent; currentParent = current->relation.parent;}while(0)

#define ROGUE_NODE_GOTO_NEXT() do{current = current->relation.next;}while(0)

#define ROGUE_NODE_CHILDRENCOUNT current->relation.childrenCount

#define ROGUE_NODE_CHILDRENCOUNT_RESET() do{current->relation.childrenCount = 0;}while(0)

#define ROGUE_NODE_LAYOUT(cw,ch) do {if(layoutFuncs[current->type]) layoutFuncs[current->type](cw,ch);}while(0)

#define ROGUE_NODE_UPDATE() do {if(updateFuncs[current->type]) updateFuncs[current->type]();}while(0)

#define ROGUE_NODE_DRAW() do {if(drawFuncs[current->type]) drawFuncs[current->type]();}while(0)

#define ROGUE_NODE_TYPE current->type

#define ROGUE_NODE_TYPE_SET(t) do{current->type = t;}while(0)

#define ROGUE_NODE_LAYOUT_WIDTH current->layout.width

#define ROGUE_NODE_LAYOUT_WIDTH_SET(v) do{current->layout.width = v;}while(0)

#define ROGUE_NODE_LAYOUT_HEIGHT current->layout.height

#define ROGUE_NODE_LAYOUT_HEIGHT_SET(v) do{current->layout.height = v;}while(0)

#define ROGUE_NODE_LAYOUT_CHILDRENWIDTH current->layout.childrenWidth

#define ROGUE_NODE_LAYOUT_CHILDRENWIDTH_SET(v) do{current->layout.childrenWidth = v;}while(0)

#define ROGUE_NODE_LAYOUT_CHILDRENHEIGHT current->layout.childrenHeight

#define ROGUE_NODE_LAYOUT_CHILDRENHEIGHT_SET(v) do{current->layout.childrenHeight = v;}while(0)

#define ROGUE_NODE_STYLE_HGROW current->style->hGrow

#define ROGUE_NODE_STYLE_VGROW current->style->vGrow

#define ROGUE_NODE_STYLE_PADDING current->style->padding

#define ROGUE_NODE_STYLE_DIRECTION current->style->direction

#define ROGUE_NODE_STYLE_SPACING current->style->spacing

#define ROGUE_NODE_STYLE_LAYOUT current->style->layout

#define ROGUE_NODE_STYLE_ARRANGEMENT current->style->arrangment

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
