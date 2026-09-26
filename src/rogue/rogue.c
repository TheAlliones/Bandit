#include "rogue.h"
#include "internal.h"
#include "helper.h"


#include <glad/glad.h>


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
		.currentWindow = NULL,
		//Node
		.current = NULL,
		.currentParent = NULL,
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
	
	if(x > rogueContext->maskX + rogueContext->maskWidth) return;
	if(y > rogueContext->maskY + rogueContext->maskHeight) return;
	if(z < rogueContext->maskX) return;
	if(w < rogueContext->maskY) return;

	rogue_RenderInstance* instance = &((rogue_RenderInstance*) ((queue)+1))[(queue)->size];

	ROGUE_RENDERQUEUE_VALUE(rect, x, x);
	ROGUE_RENDERQUEUE_VALUE(rect, y, y);
	ROGUE_RENDERQUEUE_VALUE(rect, z, z);
	ROGUE_RENDERQUEUE_VALUE(rect, w, w);
	
	ROGUE_RENDERQUEUE_VALUE(rect, mx, rogueContext->maskX);
	ROGUE_RENDERQUEUE_VALUE(rect, my, rogueContext->maskY);
	ROGUE_RENDERQUEUE_VALUE(rect, mz, rogueContext->maskX + rogueContext->maskWidth);
	ROGUE_RENDERQUEUE_VALUE(rect, mw, rogueContext->maskY + rogueContext->maskHeight);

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
		
	if(x > rogueContext->maskX + rogueContext->maskWidth) return;
	if(y > rogueContext->maskY + rogueContext->maskHeight) return;
	if(z < rogueContext->maskX) return;
	if(w < rogueContext->maskY) return;

	rogue_RenderInstance* instance = &((rogue_RenderInstance*) ((queue)+1))[(queue)->size];

	ROGUE_RENDERQUEUE_VALUE(text, x, x);
	ROGUE_RENDERQUEUE_VALUE(text, y, y);
	ROGUE_RENDERQUEUE_VALUE(text, z, z);
	ROGUE_RENDERQUEUE_VALUE(text, w, w);
		
	ROGUE_RENDERQUEUE_VALUE(rect, mx, rogueContext->maskX);
	ROGUE_RENDERQUEUE_VALUE(rect, my, rogueContext->maskY);
	ROGUE_RENDERQUEUE_VALUE(rect, mz, rogueContext->maskX + rogueContext->maskWidth);
	ROGUE_RENDERQUEUE_VALUE(rect, mw, rogueContext->maskY + rogueContext->maskHeight);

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

void rogue_Node_draw()
{
	rogue_Node* root = ROGUE_NODE_CURRENT;
	uint32 availableWidth;
	uint32 availableHeight;
	
	uint32 totalWidthSpacing; 
	uint32 totalHeightSpacing;
	
	int32 emptySpace;
	int32 frontSpace;
	int32 minorFrontDifference;
	int32 minorFrontSpace;

	rogueContext->current->layout.width = ROGUE_WINDOW_WIDTH;
	rogueContext->current->layout.height = ROGUE_WINDOW_HEIGHT;
grows_node:
	rogueContext->current->layout.hgrows = false;
	rogueContext->current->layout.vgrows = false;

	if(rogueContext->current->relation.firstChild)
	{
		if(rogueContext->current->relation.childrenCount > 0) goto grows_next_firstChild;
		rogueContext->current->relation.firstChild = NULL;
		rogueContext->current->relation.lastChild = NULL;

		ROGUE_NODEPOOL_READD(rogueContext->current->relation.firstChild);
	}

	goto grows_node_finished;

grows_next_firstChild:
	rogueContext->currentParent = rogueContext->current;
	rogueContext->current = rogueContext->currentParent->relation.firstChild;

	goto grows_node;

grows_next_next:
	rogueContext->current = rogueContext->current->relation.next;

	goto grows_node;

grows_node_finished:
	if(!rogueContext->currentParent)
	{
		rogueContext->current->layout.hgrows = true;
		rogueContext->current->layout.vgrows = true;
		goto grows_node_next;
	}

	if(rogueContext->current->style->width.type) rogueContext->current->layout.hgrows = false;
	if(!rogueContext->current->style->width.type && !rogueContext->current->style->width.wrap) rogueContext->current->layout.hgrows = true;

	if(rogueContext->current->layout.hgrows) rogueContext->currentParent->layout.hgrows = true;
	
	if(rogueContext->current->style->height.type) rogueContext->current->layout.vgrows = false;
	if(!rogueContext->current->style->height.type && !rogueContext->current->style->height.wrap) rogueContext->current->layout.vgrows = true;

	if(rogueContext->current->layout.vgrows) rogueContext->currentParent->layout.vgrows = true;

grows_node_next:
	if(rogueContext->current->relation.next)
	{
		if(!rogueContext->currentParent) goto grows_next_next;
		if(rogueContext->current->relation.next->relation.childIndex < rogueContext->currentParent->relation.childrenCount) goto grows_next_next;

		ROGUE_NODEPOOL_READD(rogueContext->current->relation.next);

		rogueContext->current->relation.next = NULL;
		rogueContext->currentParent->relation.lastChild = rogueContext->current;
    }
 
	if(!rogueContext->currentParent) goto grows_finished;

	rogueContext->current = rogueContext->currentParent;
	rogueContext->currentParent = rogueContext->current->relation.parent;
	goto grows_node_finished;

grows_finished:
	rogueContext->current = root;
	rogueContext->currentParent = NULL;
	goto layout_root_start;

layout_firstloop:
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && rogueContext->current->layout.hgrows) goto layout_firstloop_grow;
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && rogueContext->current->layout.vgrows) goto layout_firstloop_grow;

	goto layout_firstloop_fixed;

layout_firstloop_fixed:	
	if(rogueContext->current->style->width.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.width = rogueContext->currentParent->layout.width - (2 * rogueContext->currentParent->layout.padding);
	}
	if(rogueContext->current->style->width.type == ROGUE_SIZE_PIXEL)
	{
		rogueContext->current->layout.width = rogueContext->current->style->width.value;
	}
	if(rogueContext->current->style->width.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		rogueContext->current->layout.width = rogueContext->input.width * (rogueContext->current->style->width.value / 1000.0f);
	}
	
	if(rogueContext->current->style->height.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.height = rogueContext->currentParent->layout.height - (2 * rogueContext->currentParent->layout.padding);
	}
	if(rogueContext->current->style->height.type == ROGUE_SIZE_PIXEL)
	{
		rogueContext->current->layout.height = rogueContext->current->style->height.value;
	}	
	if(rogueContext->current->style->height.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		rogueContext->current->layout.height = rogueContext->input.height * (rogueContext->current->style->height.value / 1000.0f);
	}

	if(rogueContext->current->style->width.type == ROGUE_SIZE_RELATIVE)
	{
		rogueContext->current->layout.width = rogueContext->current->layout.height * (rogueContext->current->styleData.relativeFactor / 1000.0f) * (rogueContext->current->style->width.value / 1000.0f);
	}
	if(rogueContext->current->style->height.type == ROGUE_SIZE_RELATIVE)
	{
		rogueContext->current->layout.height = rogueContext->current->layout.width * (1.0f/(rogueContext->current->styleData.relativeFactor / 1000.0f)) *(rogueContext->current->style->height.value / 1000.0f);
	}

	
	goto layout_firstloop_same;

layout_firstloop_grow:
	rogueContext->currentParent->layout.totalGrow += rogueContext->current->style->grow;
	
	if(rogueContext->current->relation.next) goto layout_firstloop_next_next;
	
	goto layout_firstloop_next_loop;

layout_firstloop_same:
	rogueContext->current->layout.padding = MIN(rogueContext->input.width, rogueContext->input.height) * (rogueContext->current->style->padding / 1000.0f);
	rogueContext->current->layout.spacing = MIN(rogueContext->input.width, rogueContext->input.height) * (rogueContext->current->style->spacing / 1000.0f);
	rogueContext->current->layout.totalGrow = 0;

	totalWidthSpacing  = 
		(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(rogueContext->current->layout.spacing * (MAX(1, rogueContext->current->relation.childrenCount)-1)) :
		(0);
	totalHeightSpacing = 
		(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL ?
			(rogueContext->current->layout.spacing * (MAX(1, rogueContext->current->relation.childrenCount)-1)) :
		0);

	rogueContext->current->layout.childrenWidth = totalWidthSpacing;
	rogueContext->current->layout.childrenHeight = totalHeightSpacing;
	
	if(rogueContext->current->relation.childrenCount > 0) goto layout_firstloop_next_firstchild;
	goto layout_current_finished;

layout_firstloop_next_firstchild:
	rogueContext->currentParent = rogueContext->current;
	rogueContext->current = rogueContext->current->relation.firstChild;
	goto layout_firstloop;

layout_firstloop_next_next:	
	rogueContext->current = rogueContext->current->relation.next;
	goto layout_firstloop;

layout_firstloop_next_loop:
	if(rogueContext->currentParent) rogueContext->current = rogueContext->currentParent->relation.firstChild;
	goto layout_secondloop;

layout_secondloop:
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && rogueContext->current->layout.hgrows) goto layout_secondloop_grow_horizontal;
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && rogueContext->current->layout.vgrows) goto layout_secondloop_grow_vertical;
	
	goto layout_secondloop_fixed;

layout_secondloop_fixed:	
	if(rogueContext->current->relation.next) goto layout_secondloop_next_next;
	goto layout_secondloop_finished;

layout_secondloop_grow_horizontal:	
	availableWidth = 
		rogueContext->currentParent->layout.width - ((2 * rogueContext->currentParent->layout.padding) + (rogueContext->currentParent->layout.childrenWidth));

	if(rogueContext->current->style->width.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.width = (availableWidth * rogueContext->current->style->grow) / rogueContext->currentParent->layout.totalGrow;
	}
	
	if(rogueContext->current->style->height.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.height = rogueContext->currentParent->layout.height - (2 * rogueContext->currentParent->layout.padding);
	}
	if(rogueContext->current->style->height.type == ROGUE_SIZE_PIXEL)
	{
		rogueContext->current->layout.height = rogueContext->current->style->height.value;
	}
	if(rogueContext->current->style->height.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		rogueContext->current->layout.height = rogueContext->input.height * (rogueContext->current->style->height.value / 1000.0f);
	}
	
	if(rogueContext->current->style->height.type == ROGUE_SIZE_RELATIVE)
	{
		rogueContext->current->layout.height = rogueContext->current->layout.width * (1.0f/(rogueContext->current->styleData.relativeFactor / 1000.0f)) *(rogueContext->current->style->height.value / 1000.0f);
	}


	goto layout_secondloop_same;

layout_secondloop_grow_vertical:	
	availableHeight = 
		rogueContext->currentParent->layout.height - ((2 * rogueContext->currentParent->layout.padding) + (rogueContext->currentParent->layout.childrenHeight));

	if(rogueContext->current->style->width.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.width = rogueContext->currentParent->layout.width - (2 * rogueContext->currentParent->layout.padding);
	}
	if(rogueContext->current->style->width.type == ROGUE_SIZE_PIXEL)
	{
		rogueContext->current->layout.width = rogueContext->current->style->width.value;
	}
	if(rogueContext->current->style->width.type == ROGUE_SIZE_PERCENT_WINDOW)
	{
		rogueContext->current->layout.width = rogueContext->input.width * (rogueContext->current->style->width.value / 1000.0f);
	}

	if(rogueContext->current->style->height.type == ROGUE_SIZE_GROW)
	{
		rogueContext->current->layout.height = (availableHeight * rogueContext->current->style->grow) / rogueContext->currentParent->layout.totalGrow;
	}
	
	if(rogueContext->current->style->width.type == ROGUE_SIZE_RELATIVE)
	{
		rogueContext->current->layout.width = rogueContext->current->layout.height * (rogueContext->current->styleData.relativeFactor / 1000.0f) *(rogueContext->current->style->width.value / 1000.0f);
	}
	goto layout_secondloop_same;

layout_secondloop_same:
	rogueContext->currentParent->layout.totalGrow -= rogueContext->current->style->grow;
layout_root_start:
	rogueContext->current->layout.padding = MIN(rogueContext->input.width, rogueContext->input.height) * (rogueContext->current->style->padding / 1000.0f);
	rogueContext->current->layout.spacing = MIN(rogueContext->input.width, rogueContext->input.height) * (rogueContext->current->style->spacing / 1000.0f);
	
	rogueContext->current->layout.totalGrow = 0;

	totalWidthSpacing  = 
		(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
			(rogueContext->current->layout.spacing * (MAX(1, rogueContext->current->relation.childrenCount)-1)) :
		(0);
	totalHeightSpacing = 
		(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL ?
			(rogueContext->current->layout.spacing * (MAX(1, rogueContext->current->relation.childrenCount)-1)) :
		0);

	rogueContext->current->layout.childrenWidth = totalWidthSpacing;
	rogueContext->current->layout.childrenHeight = totalHeightSpacing;

	if(rogueContext->current->relation.childrenCount > 0) goto layout_secondloop_next_firstchild;
	goto layout_current_finished;

layout_secondloop_next_firstchild:
	rogueContext->currentParent = rogueContext->current;
	rogueContext->current = rogueContext->current->relation.firstChild;
	goto layout_firstloop;

layout_secondloop_next_next:	
	rogueContext->current = rogueContext->current->relation.next;
	goto layout_secondloop;

layout_secondloop_finished:
	if(!rogueContext->currentParent) goto layout_finished;
	rogueContext->current = rogueContext->currentParent;
	rogueContext->currentParent = rogueContext->current->relation.parent;
	goto layout_current_finished;

layout_current_finished:
	if(rogueContext->currentParent)
	{
		if(rogueContext->current->style->height.wrap)
			rogueContext->current->layout.height = rogueContext->current->layout.childrenHeight + 2 * rogueContext->current->layout.padding;

		if(rogueContext->current->style->width.wrap)
			rogueContext->current->layout.width = rogueContext->current->layout.childrenWidth + 2 * rogueContext->current->layout.padding;

		rogueContext->currentParent->layout.childrenWidth = 
			(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ? 
				(rogueContext->currentParent->layout.childrenWidth + rogueContext->current->layout.width) :
			MAX(rogueContext->currentParent->layout.childrenWidth , rogueContext->current->layout.width);	

		rogueContext->currentParent->layout.childrenHeight = 
			(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ? 
				(rogueContext->currentParent->layout.childrenHeight + rogueContext->current->layout.height) :
			MAX(rogueContext->currentParent->layout.childrenHeight , rogueContext->current->layout.height);
	}

	if(rogueContext->current->relation.childrenCount > 0)
	{
		emptySpace =
			(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
				(rogueContext->current->layout.width - (rogueContext->current->layout.childrenWidth + 2 * rogueContext->current->layout.padding)) :
			(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
				(rogueContext->current->layout.height - (rogueContext->current->layout.childrenHeight + 2 * rogueContext->current->layout.padding)) :
			(0);

		frontSpace =
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
				(0) :
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
				(emptySpace) :
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
				(emptySpace / 2) :
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
				((rogueContext->current->relation.childrenCount != 1 ? 
					(0) : 
				(emptySpace / 2))):
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
				(emptySpace / (rogueContext->current->relation.childrenCount + 1)) :
			(0);

		rogueContext->current->relation.firstChild->layout.x = 
			(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
				(frontSpace):
			(0);

		rogueContext->current->relation.firstChild->layout.y = 
			(rogueContext->current->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
				(frontSpace):
			(0);
		rogueContext->current->layout.spacing =
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_FRONT) ?
				(rogueContext->current->layout.spacing):
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_BACK) ?
				(rogueContext->current->layout.spacing):
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_CENTER) ?
				(rogueContext->current->layout.spacing):
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_SPACED) ?
				(rogueContext->current->layout.spacing + emptySpace / (((1) > (rogueContext->current->relation.childrenCount - 1)) ? (1) : (rogueContext->current->relation.childrenCount - 1))) :
			(rogueContext->current->style->layout == ROGUE_STYLE_LAYOUT_PADDED) ?
				(rogueContext->current->layout.spacing + emptySpace / (rogueContext->current->relation.childrenCount + 1))
			: (0);
	}
	if(!rogueContext->currentParent || (rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL && rogueContext->current->layout.hgrows) ||
			(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL && rogueContext->current->layout.vgrows ))
	{
		if(!rogueContext->current->relation.next) goto layout_secondloop_finished;
		goto layout_secondloop_next_next;
	}
	if(!rogueContext->current->relation.next) goto layout_firstloop_next_loop;
	goto layout_firstloop_next_next;

layout_finished:
	rogueContext->current = root;
	rogueContext->currentParent = NULL;

	rogueContext->current->layout.x = ROGUE_WINDOW_X;
	rogueContext->current->layout.y = ROGUE_WINDOW_Y + ROGUE_WINDOW_BAR_SIZE;
	rogueContext->current->layout.clipX = rogueContext->current->layout.padding;
	rogueContext->current->layout.clipY = rogueContext->current->layout.padding;
	rogueContext->current->layout.clipZ = rogueContext->current->layout.width - rogueContext->current->layout.padding;
	rogueContext->current->layout.clipW = rogueContext->current->layout.height - rogueContext->current->layout.padding;
	
	goto render_node_fromroot;

render_node:
	if(rogueContext->current->relation.next)
	{
		rogueContext->current->relation.next->layout.x = rogueContext->current->layout.x;
		if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) rogueContext->current->relation.next->layout.x += rogueContext->current->layout.width + rogueContext->currentParent->layout.spacing;
		
		rogueContext->current->relation.next->layout.y = rogueContext->current->layout.y;
		if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) rogueContext->current->relation.next->layout.y += rogueContext->current->layout.height + rogueContext->currentParent->layout.spacing;
	}

	minorFrontDifference =
		(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) ?
			(rogueContext->currentParent->layout.height - (rogueContext->current->layout.height + 2 * rogueContext->currentParent->layout.padding)):
		(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) ?
			(rogueContext->currentParent->layout.width - (rogueContext->current->layout.width + 2 * rogueContext->currentParent->layout.padding)):
		(0);

	minorFrontSpace = 
		(rogueContext->currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_FRONT) ?
			(0):
		(rogueContext->currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_BACK) ?
			(minorFrontDifference):
		(rogueContext->currentParent->style->arrangment == ROGUE_STYLE_ARRANGEMENT_CENTER) ?
			(minorFrontDifference / 2):
		(0);
	
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_HORIZONTAL) rogueContext->current->layout.y += minorFrontSpace;
	if(rogueContext->currentParent->style->direction == ROGUE_STYLE_DIRECTION_VERTICAL) rogueContext->current->layout.x += minorFrontSpace;

	rogueContext->current->layout.clipX = MAX(
			rogueContext->currentParent->layout.clipX,
			rogueContext->current->layout.x + (int32)rogueContext->current->layout.padding
			);
	rogueContext->current->layout.clipY = MAX(
			rogueContext->currentParent->layout.clipY,
			rogueContext->current->layout.y + (int32)rogueContext->current->layout.padding
			);
	rogueContext->current->layout.clipZ = MIN(
			rogueContext->currentParent->layout.clipZ,
			(int32)(rogueContext->current->layout.x + rogueContext->current->layout.width - (int32)rogueContext->current->layout.padding)
			);
	rogueContext->current->layout.clipW = MIN(
			rogueContext->currentParent->layout.clipW,
			(int32)(rogueContext->current->layout.y + rogueContext->current->layout.height - (int32)rogueContext->current->layout.padding)
			);

render_node_fromroot:
	if(rogueContext->current->relation.childrenCount > 0) goto render_next_firstchild;
	goto render_current_finished;

render_next_firstchild:
	rogueContext->currentParent = rogueContext->current;
	rogueContext->current = rogueContext->current->relation.firstChild;

	rogueContext->current->layout.x += rogueContext->currentParent->layout.x;
	rogueContext->current->layout.y += rogueContext->currentParent->layout.y;

	rogueContext->current->layout.x += rogueContext->currentParent->layout.padding;
	rogueContext->current->layout.y += rogueContext->currentParent->layout.padding;
	
	goto render_node;

render_next_nextchild:
	rogueContext->current = rogueContext->current->relation.next;	

	goto render_node;

render_current_finished:
	rogue_NodeDrawFunc drawFunc = rogueContext->drawFuncs[rogueContext->current->type];
	if(drawFunc) drawFunc();

	if(rogueContext->current->relation.next) goto render_next_nextchild;

	if(!rogueContext->current->relation.parent) return;

	rogueContext->current = rogueContext->currentParent;
	rogueContext->currentParent = rogueContext->current->relation.parent;
	
	if(rogueContext->current->relation.next) 			goto render_next_nextchild;
	if(rogueContext->current->relation.parent)			goto render_current_finished;

	return;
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
		rogueContext->currentWindow = rogueContext->rootWindow;
		rogue_Window_init(id);
		goto rogue_Window_begin_root;
	}

	if(rogueContext->currentWindow->id == id)
	{
		rogueContext->currentWindow->alive = true;
		goto rogue_Window_begin_root;
	}

	rogue_Window* searchWindow = rogueContext->currentWindow;
	do
	{
		searchWindow = searchWindow->next;
		if(!searchWindow) searchWindow = rogueContext->rootWindow;
	}
	while(searchWindow->id != id && searchWindow->id != rogueContext->currentWindow->id);

	if(searchWindow->id == id)
	{
		rogueContext->currentWindow->alive = true;
		goto rogue_Window_begin_root;
	}
		
	rogue_Window* newWindow;
	ROGUE_WINODWPOOL_GET(newWindow);

	newWindow->prev = rogueContext->currentWindow->prev;
	newWindow->next = rogueContext->currentWindow;

	rogueContext->currentWindow->prev = newWindow;
	if(newWindow->prev == NULL)rogueContext->rootWindow = newWindow;
	else newWindow->prev->next = newWindow;
	
	rogueContext->currentWindow = newWindow;
	rogue_Window_init(id);

rogue_Window_begin_root:
	ROGUE_WINDOW_ROOT->relation.childrenCount = 0;
	ROGUE_NODE_CURRENTPARENT = ROGUE_WINDOW_ROOT;
	ROGUE_NODE_CURRENT = ROGUE_WINDOW_ROOT->relation.firstChild;
}

void rogue_Window_end()
{
	rogueContext->currentWindow = rogueContext->currentWindow->next;
	if(!rogueContext->currentWindow) rogueContext->currentWindow = rogueContext->rootWindow;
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
}

void rogue_Window_init(uint64 id)
{
	rogueContext->currentWindow->id = id;
	rogueContext->currentWindow->alive = true;
	rogueContext->currentWindow->x = 100;
	rogueContext->currentWindow->y = 100;
	rogueContext->currentWindow->width = 400;
	rogueContext->currentWindow->height = 300;

	ROGUE_NODEPOOL_GET(ROGUE_WINDOW_ROOT);

	ROGUE_WINDOW_ROOT->type = ROGUE_BOX;
	ROGUE_WINDOW_ROOT->style = &rogue_vboxDefaultStyle;
}

void rogue_Window_draw()
{	
	const int32 windowBorder = 3;
	const int32 windowResizeZone = 6;

	if(ROGUE_MOUSE_BUTTON_UP) ROGUE_WINDOW_STATE = ROGUE_WINDOWSTATE_NONE;

	ROGUE_WINDOW_UPDATE_HOVERED();
	
	if(!ROGUE_WINDOW_IS_HOVERED)
	{
		ROGUE_WINDOW_ZONE = ROGUE_WINDOWZONE_NONE;
		goto rogue_Window_state_update;
	}	

	ROGUE_WINDOW_UPDATE_ZONE();

	if(!ROGUE_WINDOW_ZONE) goto rogue_Window_state_update;
	
	if(ROGUE_MOUSE_BUTTON_PRESSED)
	{
		ROGUE_WINDOW_FOCUS();
		ROGUE_WINDOW_UPDATE_STATE_MOUSEPRESSED();
	}

rogue_Window_state_update:
	
	if(ROGUE_WINDOW_STATE)
	{
		ROGUE_WINDOW_UPDATE_RECT();

		if(ROGUE_WINDOW_WIDTH > rogueContext->input.width) ROGUE_WINDOW_WIDTH = rogueContext->input.width;
		if(ROGUE_WINDOW_HEIGHT > rogueContext->input.height) ROGUE_WINDOW_HEIGHT = rogueContext->input.height;
		if(ROGUE_WINDOW_X < 0) ROGUE_WINDOW_X = 0;
		if(ROGUE_WINDOW_Y < 0) ROGUE_WINDOW_Y = 0;
		if(ROGUE_WINDOW_X + ROGUE_WINDOW_WIDTH > rogueContext->input.width) ROGUE_WINDOW_X = rogueContext->input.width - ROGUE_WINDOW_WIDTH;
		if(ROGUE_WINDOW_Y + ROGUE_WINDOW_HEIGHT > rogueContext->input.height) ROGUE_WINDOW_Y =  rogueContext->input.height - ROGUE_WINDOW_HEIGHT;
	}
	
//DRAW - NODES
	rogueContext->maskX = ROGUE_WINDOW_X;
	rogueContext->maskY = ROGUE_WINDOW_Y + ROGUE_WINDOW_BAR_SIZE;
	rogueContext->maskWidth = ROGUE_WINDOW_WIDTH;
	rogueContext->maskHeight = ROGUE_WINDOW_HEIGHT - ROGUE_WINDOW_BAR_SIZE;

	rogueContext->currentParent = NULL;
	rogueContext->current = ROGUE_WINDOW_ROOT;
	
	rogue_Node_draw();
	
	rogueContext->maskX = 0;
	rogueContext->maskY = 0;
	rogueContext->maskWidth = rogueContext->input.width;
	rogueContext->maskHeight = rogueContext->input.height;

//DRAW - Window
	ROGUE_DRAW_RECT_R(
			ROGUE_WINDOW_X + windowBorder,
			ROGUE_WINDOW_Y + ROGUE_WINDOW_BAR_SIZE,
			ROGUE_WINDOW_WIDTH - 2 * windowBorder,
			ROGUE_WINDOW_HEIGHT - windowBorder - ROGUE_WINDOW_BAR_SIZE,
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

	rogueContext->maskX = 0;
	rogueContext->maskY = 0;
	rogueContext->maskWidth = rogueContext->input.width;
	rogueContext->maskHeight = rogueContext->input.height;

	rogueContext->currentWindow = rogueContext->rootWindow;

	while(rogueContext->currentWindow)
	{
		if(rogueContext->currentWindow->alive)
		{
			rogue_Window* next = rogueContext->currentWindow->next;

			rogue_Window_draw();

			rogueContext->currentWindow = next;
			continue;
		}
		
		if(rogueContext->currentWindow->prev) rogueContext->currentWindow->prev->next = rogueContext->currentWindow->next;
		if(rogueContext->currentWindow->next) rogueContext->currentWindow->next->prev = rogueContext->currentWindow->prev;
		
		rogue_Window* nextWindow = rogueContext->currentWindow->next;
		ROGUE_WINDOWPOOL_READD(rogueContext->currentWindow);

		rogueContext->currentWindow = nextWindow;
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
