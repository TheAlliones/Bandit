#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

#define ROGUE_MAX_CHILDREN 8

#define primaryColor (Color) {160,  90, 220}	
#define secondaryColor (Color) { 50, 200, 220}

typedef struct RenderContext RenderContext;

void rogue_begin();
void rogue_end(RenderContext* renderContext);


void rogue_panel(Color color);


typedef enum rogue_NODETYPE
{
	ROOT = 0,
	PANEL,
	SPLIT,
} rogue_NODETYPE;

typedef struct rogue_Node rogue_Node;
typedef struct rogue_Node
{
	rogue_NODETYPE type;
	rogue_Node* children[ROGUE_MAX_CHILDREN];
	uint32 childrenCount;
	void* data;
} rogue_Node;

typedef struct rogue_Panel
{
	Color color;
} rogue_Panel;

typedef struct rogue_Split
{
	float devider;
} rogue_Split;


#endif /* ROGUE_H */
