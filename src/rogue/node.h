#ifndef ROGUE_NODE_H
#define ROGUE_NODE_H

#include "../base.h"
#include "../window.h"

#include <stdlib.h>

#define NODE_NEXT_CHILD() do{\
	if(!currentChild)\
	{\
		currentChild = _Node_create();\
		current->firstChild = currentChild;\
		current->lastChild = currentChild;\
	}\
	else if(!currentChild->next)\
	{\
		rogue_Node* n = _Node_create();\
		currentChild->next = n;\
		current->lastChild = n;\
		currentChild = n;\
	}\
	else if(current->childrenCount > 0)\
	{\
		currentChild = currentChild->next;\
	}\
	currentChild->parent = current;\
	current->childrenCount++;\
}while(0)\

#define NODE_MAKE_CURRENT() do{\
	current = currentChild;\
	currentChild = current->firstChild;\
	current->childrenCount = 0;\
}while(0)\

#define MAKE_PARENT() do{\
	rogue_Node* child = current;\
	current = current->parent;\
	currentChild = child;\
}while(0)\

#define DRAW_NODE(n,cw,ch,pw,ph) do {if(drawFuncs[n->type]) drawFuncs[node->type](n,cw,ch,pw,ph);}while(0)

typedef struct rogue_Node rogue_Node;
typedef uint8 rogue_NodeType;

typedef struct rogue_Node
{
	rogue_NodeType type;
	rogue_Node* parent;
	rogue_Node* firstChild;
	rogue_Node* lastChild;
	rogue_Node* next;
	uint32 childrenCount;
	void* data;
} rogue_Node;


rogue_Node* _Node_create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->type = 0;
	node->childrenCount = 0;
	node->parent = NULL;
	node->firstChild = NULL;
	node->lastChild = NULL;
	node->next = NULL;
	node->data = 0;

	return node;
}

typedef void (*DrawFuncPtr)(uint32* width, uint32* height, uint32 parentWidth, uint32 parentHeight);

rogue_Node* root = NULL;
rogue_Node* current = NULL;
rogue_Node* currentChild = NULL;

Window* window = NULL;
uint32 xPtr = 0;
uint32 yPtr = 0;


#endif /* ROGUE_NODE_H */
