#include "rogue.h"
#include "internal.h"
#include "helper.h"


#include <glad/glad.h>
#include <stdlib.h>


//REGISTRY
#include "widget/box.h" // IWYU pragma: keep
#include "widget/button.h" // IWYU pragma: keep
#include "widget/canvas.h" // IWYU pragma: keep
#include "widget/label.h" // IWYU pragma: keep
#include "widget/panel.h" // IWYU pragma: keep
#include "widget/rect.h" // IWYU pragma: keep
#include "widget/slider.h" // IWYU pragma: keep
#include "widget/scroll.h" // IWYU pragma: keep
#include "widget/checkbox.h" // IWYU pragma: keep
#include "widget/toggle.h" // IWYU pragma: keep
#include "widget/space.h" // IWYU pragma: keep


//CONTEXT
rogue_Context* rogueContext;

rogue_Context* rogue_Context_create(rogue_mallocFunc mallocFunc, void* mallocCtx, rogue_updateFunc updateFunc, void* updateCtx, rogue_requestFunc requestFunc, void* requestCtx)
{
	rogueContext = mallocFunc(mallocCtx, sizeof(rogue_Context));

	*rogueContext = (rogue_Context)
	{
		//User Data
		.mallocFunc = mallocFunc,
		.mallocCtx = mallocCtx,

		.updateFunc = updateFunc,
		.updateCtx = updateCtx,
		.updateValue = (rogue_Update){0},
		
		.requestFunc = requestFunc,
		.requestCtx = requestCtx,

		//Internatl Data
		.drawFuncs = ROGUE_DRAW_NODE_FUNCS,
		.preDrawFuncs = ROGUE_PREDRAW_NODE_FUNCS,
		.input = (rogue_Input)
		{
			.width = 0,
			.height = 0,
			.mouseX = 0,
			.mouseY = 0,
			.leftMouseButton = ROGUE_BUTTON_UP,
		},
		.windowPool = (rogue_WindowPool)
		{
			.next = NULL,
			.size = 0,
			.capacity = 4,
		},
		.nodePool = (rogue_NodePool)
		{
			.next = NULL,
			.size = 0,
			.capacity = 32,
		},
		.cursor = ROGUE_CURSOR_NORMAL,
		.lastCursor = ROGUE_CURSOR_NORMAL,
		.cursorPriority = 0,
		.mouseOffsetX = 0,
		.mouseOffsetY = 0,
		//Rendering Data
		.vao = 0,
		.rectShader = 0,
		.rectStaticQueue = NULL,
		.rectDynamicQueue = NULL,
		//Window
		.rootWindow = NULL,
		.drawRootWindow = NULL,
		.currentWindow = NULL,
		//Style
		.userStyle = NULL,
	};
		
	//User Data
	rogue_Context_update();
	
	//Rendering Data
	rogue_Context_createRenderData();
	
	//Window
	rogue_WindowPool_increase();
	rogueContext->windowPool.capacity /= 2;

	//Node	
	rogue_NodePool_increase();
	rogueContext->nodePool.capacity /= 2;

	return rogueContext;
}

const char *rogue_rectVSource =
#include "shader/rect.vert"
;

const char *rogue_rectFSource =
#include "shader/rect.frag"
;

const char *rogue_textVSource =
#include "shader/text.vert"
;

const char *rogue_textFSource =
#include "shader/text.frag"
;

const uint64 rogue_defaultFontSource[] = {
#include "font/default.font"
};

void rogue_Context_createRenderData()
{
	//VAO
	glCreateVertexArrays(1, &rogueContext->vao);

	//Texture	
	glGenTextures(1, &rogueContext->fontTexture);
	glBindTexture(GL_TEXTURE_2D, rogueContext->fontTexture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glGenerateMipmap(GL_TEXTURE_2D);

	uint8 textureData[(16*4)*(16*8)];
	memset(textureData, 0, sizeof(textureData));
	uint8* texPtr = &textureData[(16*4)*(2*8)];
	for(uint64 i = 0; i < sizeof(rogue_defaultFontSource)/sizeof(uint64); i++)
	{
		uint64 val = rogue_defaultFontSource[i];
		for(int j = 0; j < 64; j++)
		{
			if(val & 0x8000000000000000) *texPtr = 255;
			val = val << 1;
			texPtr++;
		}
	}

	glTexImage2D(GL_TEXTURE_2D, 0, GL_R8, 64, 128, 0, GL_RED, GL_UNSIGNED_BYTE, textureData);
	
	glBindTexture(GL_TEXTURE_2D,0);

	//Shader
	ROGUE_SHADER_CREATE(&rogue_rectVSource, &rogue_rectFSource, rogueContext->rectShader);
	ROGUE_SHADER_CREATE(&rogue_textVSource, &rogue_textFSource, rogueContext->textShader);

	//Queue
	
	ROGUE_RENDERQUEUE_CREATE(rogueContext->rectStaticQueue, 256);
	ROGUE_RENDERQUEUE_CREATE(rogueContext->rectDynamicQueue, 64);
	ROGUE_RENDERQUEUE_CREATE(rogueContext->textQueue, 128);
}

void rogue_Context_update()
{
	rogueContext->updateFunc(rogueContext->updateCtx,&rogueContext->updateValue);

	rogueContext->input.width = rogueContext->updateValue.width;
	rogueContext->input.height = rogueContext->updateValue.height;

	rogueContext->input.mouseX = rogueContext->updateValue.mouseX;
	rogueContext->input.mouseY = rogueContext->updateValue.mouseY;	
	
	ROGUE_INPUT_BUTTON_UPDATE(rogueContext->input.leftMouseButton, rogueContext->updateValue.leftMouseDown);
	ROGUE_INPUT_HOVEREDWINODW = 0;
}

//Render
void rogue_Render_addRectToQueue(rogue_RenderQueue* queue, int32 x, int32 y, int32 z, int32 w, uint32 rtl, uint32 rtr, uint32 rbl, uint32 rbr, Color color)
{
	if(queue->size >= queue->capacity) return;
	
	if(x > z) return;
	if(y > w) return;
	if(rogueContext->maskX >= rogueContext->maskZ) return;
	if(rogueContext->maskY >= rogueContext->maskW) return;

	if(x > rogueContext->maskZ) return;
	if(y > rogueContext->maskW) return;
	if(z < rogueContext->maskX) return;
	if(w < rogueContext->maskY) return;

	rogue_RenderInstance* instance = &((rogue_RenderInstance*) ((queue)+1))[(queue)->size];

	ROGUE_RENDERQUEUE_VALUE(rect, x, x);
	ROGUE_RENDERQUEUE_VALUE(rect, y, y);
	ROGUE_RENDERQUEUE_VALUE(rect, z, z);
	ROGUE_RENDERQUEUE_VALUE(rect, w, w);
	
	ROGUE_RENDERQUEUE_VALUE(rect, mx, rogueContext->maskX);
	ROGUE_RENDERQUEUE_VALUE(rect, my, rogueContext->maskY);
	ROGUE_RENDERQUEUE_VALUE(rect, mz, rogueContext->maskZ);
	ROGUE_RENDERQUEUE_VALUE(rect, mw, rogueContext->maskW);

	ROGUE_RENDERQUEUE_VALUE(rect, rtl, rtl);
	ROGUE_RENDERQUEUE_VALUE(rect, rtr, rtr);
	ROGUE_RENDERQUEUE_VALUE(rect, rbl, rbl);
	ROGUE_RENDERQUEUE_VALUE(rect, rbr, rbr);
	
	ROGUE_RENDERQUEUE_VALUE(rect, depth, rogueContext->depth);
	ROGUE_RENDERQUEUE_VALUE(rect, color, color);

	queue->size++;
	rogueContext->depth++;
}

void rogue_Render_addTextToQueue(rogue_RenderQueue* queue, int32 x, int32 y, int32 z, int32 w, Color color, uint64 text)
{
	if(queue->size >= queue->capacity) return;
		
	if(x > z) return;
	if(y > w) return;
	if(rogueContext->maskX >= rogueContext->maskZ) return;
	if(rogueContext->maskY >= rogueContext->maskW) return;

	if(x > rogueContext->maskZ) return;
	if(y > rogueContext->maskW) return;
	if(z < rogueContext->maskX) return;
	if(w < rogueContext->maskY) return;

	rogue_RenderInstance* instance = &((rogue_RenderInstance*) ((queue)+1))[(queue)->size];

	ROGUE_RENDERQUEUE_VALUE(text, x, x);
	ROGUE_RENDERQUEUE_VALUE(text, y, y);
	ROGUE_RENDERQUEUE_VALUE(text, z, z);
	ROGUE_RENDERQUEUE_VALUE(text, w, w);
		
	ROGUE_RENDERQUEUE_VALUE(rect, mx, rogueContext->maskX);
	ROGUE_RENDERQUEUE_VALUE(rect, my, rogueContext->maskY);
	ROGUE_RENDERQUEUE_VALUE(rect, mz, rogueContext->maskZ);
	ROGUE_RENDERQUEUE_VALUE(rect, mw, rogueContext->maskW);

	ROGUE_RENDERQUEUE_VALUE(text, text, text);
	
	ROGUE_RENDERQUEUE_VALUE(text, depth, rogueContext->depth);
	ROGUE_RENDERQUEUE_VALUE(text, color, color);

	queue->size++;
	rogueContext->depth++;

}


//NODE
void rogue_Node_reset(rogue_Node* node)
{
	node->type = 0;
	
	node->relation.childrenCount = 0;
	node->relation.parent = NULL;
	node->relation.firstChild = NULL;
	node->relation.lastChild = NULL;
	node->relation.next = NULL;

	node->style = &rogue_defaultStyle;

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
}

void rogue_NodeTree_grow()
{	
	rogue_Node* current = ROGUE_WINDOW_NODE_ROOT;
	rogue_Node* parent = NULL;

	current->layout.width = ROGUE_WINDOW_WIDTH - 2 * ROGUE_WINDOW_BORDER_SIZE;
	current->layout.height = ROGUE_WINDOW_HEIGHT - ROGUE_WINDOW_BAR_SIZE - ROGUE_WINDOW_BORDER_SIZE;

	while(current)
	{
		current->layout.hgrows = false;
		current->layout.vgrows = false;
		
		if(current->relation.firstChild)
		{
			if(current->relation.childrenCount > 0)
			{
				parent = current;
				current = parent->relation.firstChild;
				continue;
			}
			
			ROGUE_NODEPOOL_READD(current->relation.firstChild);
			current->relation.firstChild = NULL;
			current->relation.lastChild = NULL;
		}
	
		do
		{
			if(!parent)
			{
				current->layout.hgrows = true;
				current->layout.vgrows = true;
			}
			else
			{
				if(current->style->width.type) current->layout.hgrows = false;
				if(!current->style->width.type && !current->style->width.wrap)	current->layout.hgrows = true;

				if(current->layout.hgrows) parent->layout.hgrows = true;
				
				if(current->style->height.type) current->layout.vgrows = false;
				if(!current->style->height.type && !current->style->height.wrap) current->layout.vgrows = true;

				if(current->layout.vgrows) parent->layout.vgrows = true;
			}

			if(current->relation.next)
			{
				if(current->relation.next->relation.childIndex < parent->relation.childrenCount) 
				{
					current = current->relation.next;
					break;
				}
				else
				{
					ROGUE_NODEPOOL_READD(current->relation.next);

					current->relation.next = NULL;
					parent->relation.lastChild = current;
				}
			}
		 
			if(!parent) return;

			current = parent;
			parent = current->relation.parent;

		}while(true);
	}
}

void rogue_NodeTree_layout()
{
	rogue_Node* current = ROGUE_WINDOW_NODE_ROOT;
	rogue_Node* parent = NULL;
	uint32 availableWidth;
	uint32 availableHeight;
	
	uint32 totalWidthSpacing; 
	uint32 totalHeightSpacing;
	
	int32 emptySpace;
	int32 frontSpace;
	current = ROGUE_WINDOW_NODE_ROOT;
	parent = NULL;
	
	goto layout_root_start;

layout_firstloop:
	if(parent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) goto layout_firstloop_grow;
	if(parent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows) goto layout_firstloop_grow;

	goto layout_firstloop_fixed;

layout_firstloop_fixed:	
	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = parent->layout.width - (2 * parent->layout.padding);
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
		current->layout.height = parent->layout.height - (2 * parent->layout.padding);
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
	parent->layout.totalGrow += current->style->grow;
	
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
	parent = current;
	current = current->relation.firstChild;
	goto layout_firstloop;

layout_firstloop_next_next:	
	current = current->relation.next;
	goto layout_firstloop;

layout_firstloop_next_loop:
	if(parent) current = parent->relation.firstChild;
	goto layout_secondloop;

layout_secondloop:
	if(parent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) goto layout_secondloop_grow_horizontal;
	if(parent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows) goto layout_secondloop_grow_vertical;
	
	goto layout_secondloop_fixed;

layout_secondloop_fixed:	
	if(current->relation.next) goto layout_secondloop_next_next;
	goto layout_secondloop_finished;

layout_secondloop_grow_horizontal:	
	availableWidth = 
		parent->layout.width - ((2 * parent->layout.padding) + (parent->layout.childrenWidth));

	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = (availableWidth * current->style->grow) / parent->layout.totalGrow;
	}
	
	if(current->style->height.type == ROGUE_SIZE_GROW)
	{
		current->layout.height = parent->layout.height - (2 * parent->layout.padding);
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
		parent->layout.height - ((2 * parent->layout.padding) + (parent->layout.childrenHeight));

	if(current->style->width.type == ROGUE_SIZE_GROW)
	{
		current->layout.width = parent->layout.width - (2 * parent->layout.padding);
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
		current->layout.height = (availableHeight * current->style->grow) / parent->layout.totalGrow;
	}
	
	if(current->style->width.type == ROGUE_SIZE_RELATIVE)
	{
		current->layout.width = current->layout.height * (current->styleData.relativeFactor / 1000.0f) *(current->style->width.value / 1000.0f);
	}
	goto layout_secondloop_same;

layout_secondloop_same:
	parent->layout.totalGrow -= current->style->grow;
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
	parent = current;
	current = current->relation.firstChild;
	goto layout_firstloop;

layout_secondloop_next_next:	
	current = current->relation.next;
	goto layout_secondloop;

layout_secondloop_finished:
	if(!parent) return;
	current = parent;
	parent = current->relation.parent;
	goto layout_current_finished;

layout_current_finished:
	if(parent)
	{
		if(current->style->height.wrap)
			current->layout.height = MIN(current->layout.height, current->layout.childrenHeight + 2 * (int32)current->layout.padding);

		if(current->style->width.wrap)
			current->layout.width = MIN(current->layout.width,current->layout.childrenWidth + 2 * (int32)current->layout.padding);

		parent->layout.childrenWidth = 
			(parent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
				(parent->layout.childrenWidth + current->layout.width) :
			MAX(parent->layout.childrenWidth , current->layout.width);	

		parent->layout.childrenHeight = 
			(parent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? 
				(parent->layout.childrenHeight + current->layout.height) :
			MAX(parent->layout.childrenHeight , current->layout.height);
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
	if(!parent || (parent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && current->layout.hgrows) ||
			(parent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && current->layout.vgrows ))
	{
		if(!current->relation.next) goto layout_secondloop_finished;
		goto layout_secondloop_next_next;
	}
	if(!current->relation.next) goto layout_firstloop_next_loop;
	goto layout_firstloop_next_next;

	return;
}

void rogue_NodeTree_draw()
{
	rogue_Node* current = ROGUE_WINDOW_NODE_ROOT;
	if(current->relation.childrenCount < 1) return;

	//Setup Root Node
	current->layout.x = ROGUE_WINDOW_X + ROGUE_WINDOW_BORDER_SIZE;
	current->layout.y = ROGUE_WINDOW_Y + ROGUE_WINDOW_BAR_SIZE;
	current->layout.width = ROGUE_WINDOW_WIDTH - 2 * ROGUE_WINDOW_BORDER_SIZE;
	current->layout.height = ROGUE_WINDOW_HEIGHT - ROGUE_WINDOW_BAR_SIZE - ROGUE_WINDOW_BORDER_SIZE;

	current = current->relation.firstChild;

	current->layout.x += current->relation.parent->layout.x + current->relation.parent->layout.padding;
	current->layout.y += current->relation.parent->layout.y + current->relation.parent->layout.padding;

	while(current)
	{
		rogue_Node* parent = current->relation.parent;
		rogue_Node* next = current->relation.next;
	
		//Setup Next Node
		if(next)
		{
			next->layout.x = current->layout.x;
			next->layout.y = current->layout.y;

			if(parent->style->direction) next->layout.y += current->layout.height + parent->layout.spacing;
			else next->layout.x += current->layout.width + parent->layout.spacing;
		}

		//Calculate Fornt Space
		int32 minorDiff;
		if(parent->style->direction) minorDiff = parent->layout.width - (current->layout.width + 2 * parent->layout.padding);
		else minorDiff = parent->layout.height - (current->layout.height + 2 * parent->layout.padding);

		int32 minorFrontSpace = 0;
		
		if(parent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_BACK) minorFrontSpace = minorDiff;
		if(parent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_CENTER) minorFrontSpace = minorDiff/2;
	
		if(parent->style->direction)current->layout.x += minorFrontSpace;
		else current->layout.y += minorFrontSpace;

		//Execute PreDraw Function 
		rogue_NodeFunc preDrawFunc = rogueContext->preDrawFuncs[current->type];
		if(preDrawFunc) preDrawFunc(current);
		
		ROGUE_NODE_MASK_CASH();
		ROGUE_DRAW_MASK_NODE();
		
		//Draw Node If No Children
		if(current->relation.childrenCount < 1)
		{
			do
			{	
				ROGUE_DRAW_MASK_NODE_CASH();
				rogue_NodeFunc drawFunc = rogueContext->drawFuncs[current->type];
				if(drawFunc) drawFunc(current);
				
				if(next)
				{
					//Goto Next And Break Loop
					current = next;
					next = current->relation.next;
					break;
				}
				else
				{
					//Goto Parent
					current = parent;
					parent = current->relation.parent;
					next = current->relation.next;
				}
			}
			//If Parent Is Root Drawing Is Finished
			while(current->type != ROGUE_ROOT);
			if(current->type == ROGUE_ROOT) return;
			continue;
		}
		else
		{
			//Goto Child
			current = current->relation.firstChild;	
			parent = current->relation.parent;
			next = current->relation.next;


			current->layout.x += parent->layout.x + parent->layout.padding;
			current->layout.y += parent->layout.y + parent->layout.padding;
			continue;
		}
	}
}



//Node Pool
void rogue_NodePool_increase()
{	
	rogue_Node* nodes = rogueContext->mallocFunc(rogueContext->mallocCtx, sizeof(rogue_Node) * rogueContext->nodePool.capacity);
	for(uint32 i = 0; i < rogueContext->nodePool.capacity-1; i++)
	{
		rogue_Node_reset(&nodes[i]);
		nodes[i].relation.next = &nodes[i+1];
	}
	rogue_Node* last = &nodes[rogueContext->nodePool.capacity-1];
	rogue_Node_reset(last);
	last->relation.next = rogueContext->nodePool.next;
	rogueContext->nodePool.next = nodes;
	rogueContext->nodePool.size += rogueContext->nodePool.capacity;
	rogueContext->nodePool.capacity *= 2;
}



//Window
void rogue_Window_begin(uint64 id)
{
	if(!rogueContext->rootWindow)
	{
		ROGUE_WINODWPOOL_GET(rogueContext->rootWindow);
		rogueContext->rootEndWindow = rogueContext->rootWindow;
		rogueContext->currentWindow = rogueContext->rootWindow;
		rogue_Window_init(id);	
		return;
	}

	if(!rogueContext->currentWindow)
	{
		ROGUE_WINODWPOOL_GET(rogueContext->currentWindow);
		rogueContext->rootEndWindow->next = rogueContext->currentWindow;
		rogueContext->currentWindow->prev = rogueContext->rootEndWindow;
		rogueContext->rootEndWindow = rogueContext->currentWindow;
		rogue_Window_init(id);	
		return;
	}
	
	if(rogueContext->currentWindow->id == id)
	{
		rogueContext->currentWindow->alive = true;	
		ROGUE_WINDOW_NODE_ROOT->relation.childrenCount = 0;
		ROGUE_WINDOW_NODE_PARENT = ROGUE_WINDOW_NODE_ROOT;
		ROGUE_WINDOW_NODE_CURRENT = ROGUE_WINDOW_NODE_ROOT->relation.firstChild;
		return;
	}

	if(rogueContext->currentWindow->next && rogueContext->currentWindow->next->id == id)
	{	

		rogue_Window* currentWindow = rogueContext->currentWindow;
		rogue_Window* swapWindow = rogueContext->currentWindow->next;
		
		rogue_Window* currentWindowPrev = currentWindow->prev;
		
		rogue_Window* swapWindowNext = swapWindow->next;

		if(currentWindowPrev) currentWindowPrev->next = swapWindow;
		else rogueContext->rootWindow = swapWindow;

		swapWindow->prev = currentWindowPrev;

		if(swapWindowNext) swapWindowNext->prev = currentWindow;
		else rogueContext->rootEndWindow = currentWindow;

		currentWindow->next = swapWindowNext;

		swapWindow->next = currentWindow;
		currentWindow->prev = swapWindow;

		rogueContext->currentWindow = swapWindow;

	
		rogueContext->currentWindow->alive = true;	
		ROGUE_WINDOW_NODE_ROOT->relation.childrenCount = 0;
		ROGUE_WINDOW_NODE_PARENT = ROGUE_WINDOW_NODE_ROOT;
		ROGUE_WINDOW_NODE_CURRENT = ROGUE_WINDOW_NODE_ROOT->relation.firstChild;
		return;
	}

	rogue_Window* searchWindow = rogueContext->currentWindow; 

	while(searchWindow != NULL && searchWindow->id != id)
	{
		searchWindow = searchWindow->next;
	}

	if(searchWindow)
	{
		rogue_Window* swapWindow = rogueContext->currentWindow;
		
		rogue_Window* searchWindowPrev = searchWindow->prev;
		rogue_Window* searchWindowNext = searchWindow->next;
		
		rogue_Window* swapWindowPrev = swapWindow->prev;
		rogue_Window* swapWindowNext = swapWindow->next;

		if(swapWindowPrev) swapWindowPrev->next = searchWindow;
		if(swapWindowNext) swapWindowNext->prev = searchWindow;

		if(searchWindowPrev) searchWindowPrev->next = swapWindow;
		if(searchWindowNext) searchWindowNext->prev = swapWindow;

		if(rogueContext->rootWindow == swapWindow) rogueContext->rootWindow = searchWindow;
		if(rogueContext->rootEndWindow == searchWindow) rogueContext->rootEndWindow = swapWindow;

		swapWindow->next = searchWindowNext;
		swapWindow->prev = searchWindowPrev;

		searchWindow->next = swapWindowNext;
		searchWindow->prev = swapWindowPrev;

		rogueContext->currentWindow = searchWindow;

		rogueContext->currentWindow->alive = true;	
		ROGUE_WINDOW_NODE_ROOT->relation.childrenCount = 0;
		ROGUE_WINDOW_NODE_PARENT = ROGUE_WINDOW_NODE_ROOT;
		ROGUE_WINDOW_NODE_CURRENT = ROGUE_WINDOW_NODE_ROOT->relation.firstChild;
		return;
	}

	rogue_Window* newWindow;
	ROGUE_WINODWPOOL_GET(newWindow);

	rogue_Window* swapWindow = rogueContext->currentWindow;
	
	rogue_Window* swapWindowPrev = swapWindow->prev;

	if(swapWindowPrev) swapWindowPrev->next = newWindow;
	else rogueContext->rootWindow = newWindow;

	newWindow->prev = swapWindowPrev;
	newWindow->next = swapWindow;
	swapWindow->prev = newWindow;

	rogueContext->currentWindow = newWindow;
	rogue_Window_init(id);
	return;
}

void rogue_Window_end()
{
	rogueContext->currentWindow = rogueContext->currentWindow->next;
}

rogue_Style rogue_windowRootDefaultStyle =
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = true,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = true,
	
	.grow = 10,
	.padding = 5,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

void rogue_Window_init(uint64 id)
{
	rogueContext->currentWindow->id = id;
	rogueContext->currentWindow->alive = true;
	rogueContext->currentWindow->x = 100;
	rogueContext->currentWindow->y = 100;
	rogueContext->currentWindow->width = 400;
	rogueContext->currentWindow->height = 300;

	if(!rogueContext->drawRootWindow)
	{
		rogueContext->drawRootWindow = rogueContext->currentWindow;
	}
	else
	{
		rogueContext->currentWindow->drawNext = rogueContext->drawRootWindow;
		rogueContext->drawRootWindow->drawPrev = rogueContext->currentWindow;
		rogueContext->drawRootWindow = rogueContext->currentWindow;
	}
	
	ROGUE_NODEPOOL_GET(ROGUE_WINDOW_NODE_ROOT);
	
	ROGUE_WINDOW_NODE_ROOT->type = ROGUE_ROOT;
	ROGUE_WINDOW_NODE_ROOT->style = &rogue_windowRootDefaultStyle;
	ROGUE_WINDOW_NODE_ROOT->relation.childrenCount = 0;
	ROGUE_WINDOW_NODE_PARENT = ROGUE_WINDOW_NODE_ROOT;
	ROGUE_WINDOW_NODE_CURRENT = ROGUE_WINDOW_NODE_ROOT->relation.firstChild;
}

void rogue_Window_reset(rogue_Window* window)
{
	window->x = 0;
	window->y = 0;
	window->height = 0;
	window->width = 0;
	window->id = 0;
	window->alive = false;
	window->hoveredZone = ROGUE_WINDOWZONE_NONE,
	window->state = ROGUE_WINDOWSTATE_NONE,
	window->next = NULL;
	window->prev = NULL;	
	window->drawNext = NULL;
	window->drawPrev = NULL;
}

void rogue_Window_update()
{
	const int32 windowResizeZone = 6;

	if(ROGUE_MOUSE_BUTTON_UP) ROGUE_WINDOW_STATE = ROGUE_WINDOWSTATE_NONE;

	ROGUE_WINDOW_UPDATE_HOVERED();
	
	ROGUE_WINDOW_UPDATE_ZONE();

	if( ROGUE_WINDOW_ZONE && ROGUE_MOUSE_BUTTON_PRESSED)
	{
		ROGUE_WINDOW_FOCUS();
		ROGUE_WINDOW_UPDATE_STATE_MOUSEPRESSED();
	}

	if(ROGUE_WINDOW_STATE)
	{
		ROGUE_WINDOW_UPDATE_RECT();
	}
	
	if(ROGUE_WINDOW_X < 0) ROGUE_WINDOW_X = 0;
	if(ROGUE_WINDOW_Y < 0) ROGUE_WINDOW_Y = 0;
	if(ROGUE_WINDOW_X + ROGUE_WINDOW_WIDTH > (int32)rogueContext->input.width) ROGUE_WINDOW_X = rogueContext->input.width - ROGUE_WINDOW_WIDTH;
	if(ROGUE_WINDOW_Y + ROGUE_WINDOW_HEIGHT > (int32)rogueContext->input.height) ROGUE_WINDOW_Y =  rogueContext->input.height - ROGUE_WINDOW_HEIGHT;
}

void rogue_Window_draw()
{	
	ROGUE_DRAW_MASK_WINDOW();
	
	rogue_NodeTree_grow();
	rogue_NodeTree_layout();
	rogue_NodeTree_draw();

	ROGUE_DRAW_MASK_SCREEN();

	ROGUE_DRAW_RECT_R(
			ROGUE_WINDOW_X + ROGUE_WINDOW_BORDER_SIZE,
			ROGUE_WINDOW_Y + ROGUE_WINDOW_BAR_SIZE,
			ROGUE_WINDOW_WIDTH - 2 * ROGUE_WINDOW_BORDER_SIZE,
			ROGUE_WINDOW_HEIGHT - ROGUE_WINDOW_BAR_SIZE - ROGUE_WINDOW_BORDER_SIZE,
			2,
			2,
			5,
			5,
			ROGUE_COLOR_PRIMARY
			);

	ROGUE_DRAW_RECT(
			ROGUE_WINDOW_X,
			ROGUE_WINDOW_Y,
			ROGUE_WINDOW_WIDTH,
			ROGUE_WINDOW_HEIGHT,
			5,
			ROGUE_COLOR_BORDER
			);
}



//Window Pool
void rogue_WindowPool_increase()
{
	rogue_Window* windows = rogueContext->mallocFunc(rogueContext->mallocCtx, sizeof(rogue_Window) * rogueContext->windowPool.capacity);
	for(uint32 i = 0; i < rogueContext->windowPool.capacity-1; i++)
	{
		rogue_Window_reset(&windows[i]);
		windows[i].next = &windows[i+1];
	}
	rogue_Window* last = &windows[rogueContext->windowPool.capacity-1];
	rogue_Window_reset(last);
	last->next = rogueContext->windowPool.next;
	rogueContext->windowPool.next = windows;
	rogueContext->windowPool.size += rogueContext->windowPool.capacity;
	rogueContext->windowPool.capacity *= 2;
}



//ROGUE
void rogue_begin(rogue_Context* ctx)
{
	rogueContext = ctx;
	if(!rogueContext) return;

	rogue_Context_update();

	rogueContext->depth = 0;

	rogueContext->rectStaticQueue->size = 0;
	rogueContext->rectStaticQueue->changed = false;

	rogueContext->rectDynamicQueue->size = 0;
	rogueContext->rectDynamicQueue->changed = false;

	rogueContext->textQueue->size = 0;
	rogueContext->textQueue->changed = false;

	//Window
	rogueContext->currentWindow = rogueContext->rootWindow;
}

void rogue_end()
{
	if(!rogueContext) return;
	
	if(!rogueContext->rootWindow) return;

	rogueContext->cursor = ROGUE_CURSOR_NORMAL;
	rogueContext->cursorPriority = 0;

	ROGUE_DRAW_MASK_SCREEN();

	//Clear Window List From Dead Windows
	rogueContext->currentWindow = rogueContext->rootWindow;

	while(rogueContext->currentWindow)
	{
		if(rogueContext->currentWindow->alive)
		{
			rogueContext->currentWindow = rogueContext->currentWindow->next;
			continue;
		}

		if(rogueContext->rootWindow == rogueContext->currentWindow)
		{
			rogueContext->rootWindow = NULL;
			break;
		}
		
		rogueContext->currentWindow->prev->next = NULL;
		break;
	}
	//Clear Draw List From Dead Windows
	rogueContext->currentWindow = rogueContext->drawRootWindow;
	while(rogueContext->currentWindow)
	{
		if(rogueContext->currentWindow->alive)
		{
			rogueContext->currentWindow = rogueContext->currentWindow->drawNext;
			continue;
		}
		rogue_Window* windowPrev = rogueContext->currentWindow->drawPrev;
		rogue_Window* windowNext = rogueContext->currentWindow->drawNext;
		
		if(rogueContext->currentWindow->id == 0) exit(1);
		
		if(windowPrev)
		{
			windowPrev->drawNext = windowNext;
		}
		else
		{
			rogueContext->drawRootWindow = windowNext;
		}
		if(windowNext) windowNext->drawPrev = windowPrev;

		ROGUE_WINDOWPOOL_READD(rogueContext->currentWindow);
	
		rogueContext->currentWindow = windowNext;

	}
	//Draw Windows
	rogueContext->currentWindow = rogueContext->drawRootWindow;
	while(rogueContext->currentWindow)
	{
		rogue_Window* nextWindow = rogueContext->currentWindow->drawNext;
		rogue_Window_update();
		rogue_Window_draw();
		
		rogueContext->currentWindow->alive = false;
		rogueContext->currentWindow = nextWindow;
		continue;
	}

	if(rogueContext->cursor != rogueContext->lastCursor)
	{
		ROGUE_REQUEST(ROGUE_REQUEST_CURSOR_NORMAL + rogueContext->cursor);
		rogueContext->lastCursor = rogueContext->cursor;
	}

	glClearDepth(1.0);
	glClear(GL_DEPTH_BUFFER_BIT);
	
	glEnable(GL_DEPTH_TEST);
	glDepthFunc(GL_LEQUAL);

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  

	glBindVertexArray(rogueContext->vao);
	
	ROGUE_RENDERQUEUE_RECT_DRAW(rogueContext->rectStaticQueue);
	ROGUE_RENDERQUEUE_RECT_DRAW(rogueContext->rectDynamicQueue);
	ROGUE_RENDERQUEUE_TEXT_DRAW(rogueContext->textQueue);
	
	/*
	printf("RectQueue Size = %u\n", rogueContext->rectStaticQueue->size);
	printf("DynamicQueue Size = %u\n", rogueContext->rectDynamicQueue->size);
	printf("TextQueue Size = %u\n", rogueContext->textQueue->size);
	*/

	glBindVertexArray(0);
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, 0);
	glBindTexture(GL_TEXTURE_2D, 0);

	glDisable(GL_DEPTH_TEST);
}



void rogue_Style_apply(rogue_Style* style)
{
	rogueContext->userStyle = style;
}

void rogue_Style_root(rogue_Style* style)
{
	(void) style;
}
