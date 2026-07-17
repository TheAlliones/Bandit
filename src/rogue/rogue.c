#include "rogue.h"
#include "../renderer.h"
#include "stdlib.h"

rogue_Node* root;
rogue_Node* current;

RenderContext* renderContext;
uint32 xPtr;
uint32 yPtr;

rogue_Node* _Node_Create()
{
	rogue_Node* node = malloc(sizeof(rogue_Node));
	node->childrenCount = 0;
	for(uint32 c = 0; c < ROGUE_MAX_CHILDREN; ++c)
	{
		node->children[c] = NULL;
	}
	node->data = NULL;
	return node;
}

void _Node_Destroy(rogue_Node* node)
{
	if(node == NULL) return;
	if(node->data != NULL) free(node->data);
	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		_Node_Destroy(node->children[c]);
	}
	free(node);
}


void _Node_Draw(rogue_Node* node, uint32 pW, uint32 pHv);

rogue_Node* _Node_CreateRoot()
{
	rogue_Node* node = _Node_Create();
	node->type = ROOT;

	return node;
}

void _Node_DrawRoot(rogue_Node* node, uint32 pW, uint32 pH)
{
	uint32 startX = xPtr;

	for(uint32 c = 0; c < node->childrenCount; ++c)
	{
		uint32 w =  (pW-xPtr+startX)/ (node->childrenCount-c);
		_Node_Draw(node->children[c], w, pH);
	}
}

rogue_Node* _Node_CreatePanel(Color color)
{
	rogue_Node* node = _Node_Create();
	node->type = PANEL;
	
	rogue_Panel* data = malloc(sizeof(rogue_Panel));
	
	data->color[0] = color[0];
	data->color[1] = color[1];
	data->color[2] = color[2];
	
	node->data = data;

	return node;
}

void _Node_UpdatePanel(rogue_Node* node, Color color)
{
	if(node->type != PANEL) return;
	rogue_Panel* data = node->data;
		
	data->color[0] = color[0];
	data->color[1] = color[1];
	data->color[2] = color[2];
}

void _Node_DrawPanel(rogue_Node* node, uint32 pW, uint32 pH)
{
	(void) node;
	RenderContext_drawRectEx(renderContext, xPtr, yPtr, pW, pH, 0, secondaryColor);
	RenderContext_drawRectEx(renderContext, xPtr+5, yPtr+5, pW-10, pH-10, 5, primaryColor);
	xPtr += pW;
}

void _Node_Draw(rogue_Node* node, uint32 pW, uint32 pH)
{
	switch (node->type) {
		case ROOT   : _Node_DrawRoot(node, pW, pH); break;
		case PANEL  : _Node_DrawPanel(node, pW, pH); break;
		case SPLIT  : break;
	}


}


void rogue_begin()
{
	if(!root) root = _Node_CreateRoot();
	root->childrenCount = 0;
	current = root;
}

void rogue_end(RenderContext* context)
{
	if(!root) return;
	if(!context) return;
	
	xPtr = 0;
	yPtr = 0;

	renderContext = context; 

	_Node_Draw(root, renderContext->width, renderContext->height);
}

void rogue_panel(Color color)
{
	if(current->childrenCount >= ROGUE_MAX_CHILDREN) return;
	rogue_Node* child = current->children[current->childrenCount]; 
	if(child == NULL)
	{
		current->children[current->childrenCount] = _Node_CreatePanel(color);
		current->childrenCount++;
		return;
	}
	if(child->type != PANEL)
	{
		_Node_Destroy(child);
		current->children[current->childrenCount] = _Node_CreatePanel(color);
		current->childrenCount++;
		return;
	}	

	current->childrenCount++;
	_Node_UpdatePanel(child, color);
}


