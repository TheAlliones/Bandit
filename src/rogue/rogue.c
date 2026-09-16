#include "rogue.h"
#include "internal.h"
#include "helper.h"



//REGISTRY
#include "widget/box.h"
#include "widget/button.h"
#include "widget/canvas.h"
#include "widget/label.h"
#include "widget/panel.h"
#include "widget/rect.h"
#include "widget/slider.h"



//CONTEXT
rogue_Context* rogueContext;

rogue_Context* rogue_Context_create(void* mallocCtx, rogue_Context_mallocFunc mallocFunc, void* updateCtx, rogue_Context_updateFunc updateFunc)
{
	rogueContext = mallocFunc(mallocCtx, sizeof(rogue_Context));

	*rogueContext = (rogue_Context)
	{
		//User Data
		.mallocCtx = mallocCtx,
		.mallocFunc = mallocFunc,

		.updateCtx = updateCtx,
		.updateFunc = updateFunc,
		
		.updateValue = (rogue_ContextUpdate){0},
		
		//Internatl Data
		.drawFuncs = ROGUE_DRAW_NODE_FUNCS,
		.input = (rogue_Input)
		{
			.width = 0,
			.height = 0,
			.mouseX = 0,
			.mouseY = 0,
			.leftMouseButton = ROGUE_BUTTON_UP,
		},

		//NODE
		.root = NULL,
		.current = NULL,
		.currentParent = NULL,
		.userStyle = NULL,
	};

	rogue_Context_update();
	rogueContext->root = rogue_Node_create();
	rogueContext->root->type = ROGUE_PANEL;
	rogueContext->root->style = &panelDefaultStyle;

	return rogueContext;
}

void rogue_Context_update()
{
	rogueContext->updateFunc(rogueContext->updateCtx,&rogueContext->updateValue);

	rogueContext->input.width = rogueContext->updateValue.width;
	rogueContext->input.height = rogueContext->updateValue.height;

	rogueContext->input.mouseX = rogueContext->updateValue.mouseX;
	rogueContext->input.mouseY = rogueContext->updateValue.mouseY;	
	
	ROGUE_INPUT_BUTTON_UPDATE(rogueContext->input.leftMouseButton, rogueContext->updateValue.leftMouseDown);
}



//NODE
rogue_Node* rogue_Node_create()
{
	rogue_Node* node = rogueContext->mallocFunc(rogueContext->mallocCtx, sizeof(rogue_Node));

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



//ROGUE
void rogue_begin(rogue_Context* ctx)
{
	rogueContext = ctx;
	if(!rogueContext) return;

	rogueContext->currentParent = rogueContext->root;
	rogueContext->root->relation.childrenCount = 0;
	rogueContext->current = rogueContext->root->relation.firstChild;
}

void rogue_end()
{
	if(!rogueContext) return;
	
	rogue_Node* current = rogueContext->root;
	rogue_Node* currentParent = NULL;
	
	uint32 availableWidth;
	uint32 availableHeight;
	
	uint32 totalWidthSpacing; 
	uint32 totalHeightSpacing;
	
	int32 emptySpace;
	int32 frontSpace;
	int32 minorFrontDifference;
	int32 minorFrontSpace;

	current->layout.width = rogueContext->input.width;
	current->layout.height = rogueContext->input.height;
grows_node:
	current->layout.hgrows = false;
	current->layout.vgrows = false;

	if(current->relation.firstChild) goto grows_next_firstChild;
	goto grows_node_finished;

grows_next_firstChild:
	currentParent = current;
	current = currentParent->relation.firstChild;

	goto grows_node;

grows_next_next:
	current = current->relation.next;

	goto grows_node;

grows_node_finished:
	if(!currentParent)
	{
		current->layout.hgrows = true;
		current->layout.vgrows = true;
		goto grows_node_next;
	}

	if(current->style->width.type) current->layout.hgrows = false;
	if(!current->style->width.type && !current->style->width.wrap) current->layout.hgrows = true;

	if(current->layout.hgrows) currentParent->layout.hgrows = true;
	
	if(current->style->height.type) current->layout.vgrows = false;
	if(!current->style->height.type && !current->style->height.wrap) current->layout.vgrows = true;

	if(current->layout.vgrows) currentParent->layout.vgrows = true;

grows_node_next:
	if(current->relation.next) goto grows_next_next;
	if(!currentParent) goto grows_finished;

	current = currentParent;
	currentParent = current->relation.parent;
	goto grows_node_finished;

grows_finished:
	current = rogueContext->root;
	currentParent = NULL;
	goto layout_root_start;

layout_firstloop:
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) goto layout_firstloop_grow;
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows) goto layout_firstloop_grow;

	goto layout_firstloop_fixed;

layout_firstloop_fixed:	
	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = currentParent->layout.width - (2 * currentParent->layout.padding);
	}
	if(current->style->width.type == ROGUE_SIZE_PIXEL)
	{
		current->layout.width = current->style->width.value;
	}
	if(current->style->width.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		current->layout.width = rogueContext->input.width * (current->style->width.value / 1000.0f);
	}
	
	if(current->style->height.type == ROGUE_SIZE_GROW)
	{
		current->layout.height = currentParent->layout.height - (2 * currentParent->layout.padding);
	}
	if(current->style->height.type == ROGUE_SIZE_PIXEL)
	{
		current->layout.height = current->style->height.value;
	}	
	if(current->style->height.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		current->layout.height = rogueContext->input.height * (current->style->height.value / 1000.0f);
	}

	if(current->style->width.type == ROGUE_SIZE_RELATIVE)
	{
		current->layout.width = current->layout.height * (current->styleData.relativeFactor / 1000.0f) * (current->style->width.value / 1000.0f);
	}
	if(current->style->height.type == ROGUE_SIZE_RELATIVE)
	{
		current->layout.height = current->layout.width * (1.0f/(current->styleData.relativeFactor / 1000.0f)) *(current->style->height.value / 1000.0f);
	}

	
	goto layout_firstloop_same;

layout_firstloop_grow:
	currentParent->layout.totalGrow += current->style->grow;
	
	if(current->relation.next) goto layout_firstloop_next_next;
	
	goto layout_firstloop_next_loop;

layout_firstloop_same:
	current->layout.padding = MIN(rogueContext->input.width, rogueContext->input.height) * (current->style->padding / 1000.0f);
	current->layout.spacing = MIN(rogueContext->input.width, rogueContext->input.height) * (current->style->spacing / 1000.0f);
	current->layout.totalGrow = 0;

	totalWidthSpacing  = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		(0);
	totalHeightSpacing = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL ?
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		0);

	current->layout.childrenWidth = totalWidthSpacing;
	current->layout.childrenHeight = totalHeightSpacing;
	
	if(current->relation.childrenCount > 0) goto layout_firstloop_next_firstchild;
	goto layout_current_finished;

layout_firstloop_next_firstchild:
	currentParent = current;
	current = current->relation.firstChild;
	goto layout_firstloop;

layout_firstloop_next_next:	
	current = current->relation.next;
	goto layout_firstloop;

layout_firstloop_next_loop:
	if(currentParent) current = currentParent->relation.firstChild;
	goto layout_secondloop;

layout_secondloop:
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) goto layout_secondloop_grow_horizontal;
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows) goto layout_secondloop_grow_vertical;
	
	goto layout_secondloop_fixed;

layout_secondloop_fixed:	
	if(current->relation.next) goto layout_secondloop_next_next;
	goto layout_secondloop_finished;

layout_secondloop_grow_horizontal:	
	availableWidth = 
		currentParent->layout.width - ((2 * currentParent->layout.padding) + (currentParent->layout.childrenWidth));

	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = (availableWidth * current->style->grow) / currentParent->layout.totalGrow;
	}
	
	if(current->style->height.type == ROGUE_SIZE_GROW)
	{
		current->layout.height = currentParent->layout.height - (2 * currentParent->layout.padding);
	}
	if(current->style->height.type == ROGUE_SIZE_PIXEL)
	{
		current->layout.height = current->style->height.value;
	}
	if(current->style->height.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		current->layout.height = rogueContext->input.height * (current->style->height.value / 1000.0f);
	}
	
	if(current->style->height.type == ROGUE_SIZE_RELATIVE)
	{
		current->layout.height = current->layout.width * (1.0f/(current->styleData.relativeFactor / 1000.0f)) *(current->style->height.value / 1000.0f);
	}


	goto layout_secondloop_same;

layout_secondloop_grow_vertical:	
	availableHeight = 
		currentParent->layout.height - ((2 * currentParent->layout.padding) + (currentParent->layout.childrenHeight));

	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = currentParent->layout.width - (2 * currentParent->layout.padding);
	}
	if(current->style->width.type == ROGUE_SIZE_PIXEL)
	{
		current->layout.width = current->style->width.value;
	}
	if(current->style->width.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		current->layout.width = rogueContext->input.width * (current->style->width.value / 1000.0f);
	}

	if(current->style->height.type == ROGUE_SIZE_GROW)
	{
		current->layout.height = (availableHeight * current->style->grow) / currentParent->layout.totalGrow;
	}
	
	if(current->style->width.type == ROGUE_SIZE_RELATIVE)
	{
		current->layout.width = current->layout.height * (current->styleData.relativeFactor / 1000.0f) *(current->style->width.value / 1000.0f);
	}
	goto layout_secondloop_same;

layout_secondloop_same:
	currentParent->layout.totalGrow -= current->style->grow;
layout_root_start:
	current->layout.padding = MIN(rogueContext->input.width, rogueContext->input.height) * (current->style->padding / 1000.0f);
	current->layout.spacing = MIN(rogueContext->input.width, rogueContext->input.height) * (current->style->spacing / 1000.0f);
	
	current->layout.totalGrow = 0;

	totalWidthSpacing  = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		(0);
	totalHeightSpacing = 
		(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL ?
			(current->layout.spacing * (MAX(1, current->relation.childrenCount)-1)) :
		0);

	current->layout.childrenWidth = totalWidthSpacing;
	current->layout.childrenHeight = totalHeightSpacing;

	if(current->relation.childrenCount > 0) goto layout_secondloop_next_firstchild;
	goto layout_current_finished;

layout_secondloop_next_firstchild:
	currentParent = current;
	current = current->relation.firstChild;
	goto layout_firstloop;

layout_secondloop_next_next:	
	current = current->relation.next;
	goto layout_secondloop;

layout_secondloop_finished:
	if(!currentParent) goto layout_finished;
	current = currentParent;
	currentParent = current->relation.parent;
	goto layout_current_finished;

layout_current_finished:
	if(currentParent)
	{
		if(current->style->height.wrap)
			current->layout.height = current->layout.childrenHeight + 2 * current->layout.padding;

		if(current->style->width.wrap)
			current->layout.width = current->layout.childrenWidth + 2 * current->layout.padding;

		currentParent->layout.childrenWidth = 
			(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
				(currentParent->layout.childrenWidth + current->layout.width) :
			MAX(currentParent->layout.childrenWidth , current->layout.width);	

		currentParent->layout.childrenHeight = 
			(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? 
				(currentParent->layout.childrenHeight + current->layout.height) :
			MAX(currentParent->layout.childrenHeight , current->layout.height);
	}

	if(current->relation.childrenCount > 0)
	{
		emptySpace =
			(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
				(current->layout.width - (current->layout.childrenWidth + 2 * current->layout.padding)) :
			(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
				(current->layout.height - (current->layout.childrenHeight + 2 * current->layout.padding)) :
			(0);

		frontSpace =
			(current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
				(0) :
			(current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
				(emptySpace) :
			(current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
				(emptySpace / 2) :
			(current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
				((current->relation.childrenCount != 1 ? 
					(0) : 
				(emptySpace / 2))):
			(current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
				(emptySpace / (current->relation.childrenCount + 1)) :
			(0);

		current->relation.firstChild->layout.x = 
			(current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
				(frontSpace):
			(0);

		current->relation.firstChild->layout.y = 
			(current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
				(frontSpace):
			(0);
		current->layout.spacing =
			(current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
				(current->layout.spacing):
			(current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
				(current->layout.spacing):
			(current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
				(current->layout.spacing):
			(current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
				(current->layout.spacing + emptySpace / (((1) > (current->relation.childrenCount - 1)) ? (1) : (current->relation.childrenCount - 1))) :
			(current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
				(current->layout.spacing + emptySpace / (current->relation.childrenCount + 1))
			: (0);
	}
	if(!currentParent || (currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) ||
			(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows ))
	{
		if(!current->relation.next) goto layout_secondloop_finished;
		goto layout_secondloop_next_next;
	}
	if(!current->relation.next) goto layout_firstloop_next_loop;
	goto layout_firstloop_next_next;

layout_finished:
	current = rogueContext->root;
	currentParent = NULL;

	current->layout.x = 0;
	current->layout.y = 0;
	goto render_node_fromroot;

render_node:

	if(current->relation.next)
	{
		current->relation.next->layout.x = current->layout.x;
		if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) current->relation.next->layout.x += current->layout.width + currentParent->layout.spacing;
		
		current->relation.next->layout.y = current->layout.y;
		if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) current->relation.next->layout.y += current->layout.height + currentParent->layout.spacing;
	}

	minorFrontDifference =
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
			(currentParent->layout.height - (current->layout.height + 2 * currentParent->layout.padding)):
		(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
			(currentParent->layout.width - (current->layout.width + 2 * currentParent->layout.padding)):
		(0);

	minorFrontSpace = 
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_FRONT) ?
			(0):
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_BACK) ?
			(minorFrontDifference):
		(currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_CENTER) ?
			(minorFrontDifference / 2):
		(0);
	
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) current->layout.y += minorFrontSpace;
	if(currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) current->layout.x += minorFrontSpace;

render_node_fromroot:
	rogue_NodeDrawFunc drawFunc = rogueContext->drawFuncs[current->type];
	if(drawFunc) drawFunc();

	if(current->relation.childrenCount > 0) goto render_next_firstchild;
	if(current->relation.next) 				goto render_next_nextchild;
	if(current->relation.parent)			goto render_current_finished;

	goto render_finished;

render_next_firstchild:
	currentParent = current;
	current = current->relation.firstChild;

	current->layout.x += currentParent->layout.x;
	current->layout.y += currentParent->layout.y;

	current->layout.x += currentParent->layout.padding;
	current->layout.y += currentParent->layout.padding;
	
	goto render_node;

render_next_nextchild:
	current = current->relation.next;	

	goto render_node;

render_current_finished:
	current = currentParent;
	currentParent = current->relation.parent;
	
	if(current->relation.next) 				goto render_next_nextchild;
	if(current->relation.parent)			goto render_current_finished;

	goto render_finished;

render_finished:
	(void) current;
}



void rogue_Style_apply(rogue_Style* style)
{
	rogueContext->userStyle = style;
}
