#ifndef ROGUE_NODE_H
#define ROGUE_NODE_H

#include "rogue.h"
#include "../base.h"

#include <stdlib.h>

typedef void (*DrawFuncPtr)();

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

typedef rogue_Style rogue_NodeStyle;

rogue_NodeStyle defaultStyle = 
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
	uint32 width;
	uint32 height;
	uint32 childrenWidth;
	uint32 childrenHeight;
	uint32 padding;
	uint32 spacing;
	uint32 totalGrow;
	bool16 hgrows;
	bool16 vgrows;
} rogue_NodeLayout;


typedef union rogue_NodeData
{
	void*   p[2];
	float   f[4];
	bool16  b[8];
	int32   i[4];
	uint32  u[4];
	Color   c[4];
} rogue_NodeData;

typedef struct rogue_Node
{
	rogue_NodeRelation relation;
	rogue_NodeStyle* style;
	rogue_NodeStyleData styleData;
	rogue_NodeLayout layout;
	rogue_NodeData data;
	rogue_NodeType type;
} rogue_Node;


rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));

	node->type = 0;
	
	node->relation.childrenCount = 0;
	node->relation.parent = NULL;
	node->relation.firstChild = NULL;
	node->relation.lastChild = NULL;
	node->relation.next = NULL;

	node->style = &defaultStyle;

	node->styleData.relativeFactor = 1000;

	node->layout.width = 0;
	node->layout.height = 0;	
	node->layout.childrenWidth = 0;
	node->layout.childrenHeight = 0;
	node->layout.padding = 0;
	node->layout.spacing = 0;
	node->layout.totalGrow = 0;
	node->layout.hgrows = false;
	node->layout.vgrows = false;

	node->data.p[0] = NULL;
	node->data.p[1] = NULL;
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
	current->relation.childrenCount = 0;\
	current->relation.childIndex = currentParent->relation.childrenCount;\
	current->style = &defaultStyle;\
	currentParent->relation.childrenCount++;\
}while(0)\

#define ROGUE_NODE_GOTO_CHILD() do{currentParent = current; current = current->relation.firstChild;}while(0)

#define ROGUE_NODE_GOTO_PARENT() do{current = currentParent; currentParent = current->relation.parent;}while(0)

#define ROGUE_NODE_GOTO_NEXT() do{current = current->relation.next;}while(0)
#endif /* ROGUE_NODE_H */
