#ifndef ROGUE_HELPER_H
#define ROGUE_HELPER_H



//INPUT
#define ROGUE_INPUT_BUTTON_UPDATE(state, pressed)\
switch(state)\
{\
	case ROGUE_BUTTON_UP: state = pressed ? ROGUE_BUTTON_PRESSED : ROGUE_BUTTON_UP; break;\
	case ROGUE_BUTTON_PRESSED: state = pressed ? ROGUE_BUTTON_DOWN : ROGUE_BUTTON_RELEASED; break;\
	case ROGUE_BUTTON_DOWN: state =  pressed ? ROGUE_BUTTON_DOWN : ROGUE_BUTTON_RELEASED; break;\
	case ROGUE_BUTTON_RELEASED: state =  pressed ? ROGUE_BUTTON_PRESSED : ROGUE_BUTTON_UP; break;\
}

#define ROGUE_MOUSE_BUTTON_PRESSED (rogueContext->input.leftMouseButton == ROGUE_BUTTON_PRESSED)
#define ROGUE_MOUSE_BUTTON_DOWN (rogueContext->input.leftMouseButton == ROGUE_BUTTON_DOWN)
#define ROGUE_MOUSE_BUTTON_RELEASED (rogueContext->input.leftMouseButton == ROGUE_BUTTON_RELEASED)
#define ROGUE_MOUSE_BUTTON_UP (rogueContext->input.leftMouseButton == ROGUE_BUTTON_UP)

#define ROGUE_MOUSE_X (rogueContext->input.mouseX)
#define ROGUE_MOUSE_Y (rogueContext->input.mouseY)



//RENDERQUEUE
#define ROGUE_RENDERQUEUE_VALUE(slot, value) \
	if(instance->slot != value)\
	{\
		instance->slot = value;\
		queue->changed = true;\
	}\


//DRAW
#define ROGUE_DRAW_RECT(x,y,w,h,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectQueue, (x), (y), (x)+(w), (y)+(h), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_RECTR(x,y,w,h,rtl,rtr,rbl,rbr,c) \
	rogue_Render_addRectToQueue(rogueContext->rectQueue, (x), (y), (x)+(w), (y)+(h), (rtl), (rtr), (rbl), (rbr), (c))

#define ROGUE_DRAW_CIRCLE(x,y,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectQueue, (x)-(r), (y)-(r), (x)+(r), (y)+(r), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_TEXT(x,y,h,c,t) do{(void)(x);(void)(y);(void)(h);(void)(c);(void)(t);}while(0)



// NODE
#define ROGUE_NODE_MAKE_NEXT() do{\
	if(!rogueContext->current)\
	{\
		rogueContext->current = rogue_Node_create();\
		rogueContext->currentParent->relation.firstChild = rogueContext->current;\
		rogueContext->currentParent->relation.lastChild = rogueContext->current;\
	}\
	else if(rogueContext->currentParent->relation.childrenCount == 0)\
	{\
	}\
	else if(!rogueContext->current->relation.next)\
	{\
		rogue_Node* n = rogue_Node_create();\
		rogueContext->current->relation.next = n;\
		rogueContext->currentParent->relation.lastChild = n;\
		rogueContext->current = n;\
	}\
	else\
	{\
		rogueContext->current = rogueContext->current->relation.next;\
	}\
	rogueContext->current->relation.parent = rogueContext->currentParent;\
	rogueContext->current->relation.childrenCount = 0;\
	rogueContext->current->relation.childIndex = rogueContext->currentParent->relation.childrenCount;\
	rogueContext->current->style = &defaultStyle;\
	rogueContext->currentParent->relation.childrenCount++;\
}while(0)\

#define ROGUE_NODE_GOTO_CHILD() do{rogueContext->currentParent = rogueContext->current; rogueContext->current = rogueContext->current->relation.firstChild;}while(0)

#define ROGUE_NODE_GOTO_PARENT() do{rogueContext->current = rogueContext->currentParent; rogueContext->currentParent = rogueContext->current->relation.parent;}while(0)

#define ROGUE_NODE_WRONGTYPE(t) (rogueContext->current->type != (t))

#define ROGUE_NODE_NOPARENT (!rogueContext->currentParent)

#define ROGUE_NODE_INVALIDPARENT(t)(\
		(!rogueContext->currentParent) ||\
		(rogueContext->currentParent->type != (t)) ||\
		(!rogueContext->currentParent->relation.parent))

#define ROGUE_NODE_RESET(t) do{\
	rogueContext->current->type = (t);\
	rogueContext->current->styleData.relativeFactor = 1000;\
	rogueContext->current->data.p[0] = NULL;\
	rogueContext->current->data.p[1] = NULL;\
}while(0)

#define ROGUE_NODE_STYLE(defaultStyle) do{\
	rogueContext->current->style = (rogueContext->userStyle) ? (rogueContext->userStyle) : (defaultStyle);\
	rogueContext->userStyle = NULL;\
}while(0)

#define ROGUE_NODE_DATA (rogueContext->current->data)
#define ROGUE_NODE_STYLEDATA (rogueContext->current->styleData)

#define ROGUE_NODE_X (rogueContext->current->layout.x)
#define ROGUE_NODE_Y (rogueContext->current->layout.y)
#define ROGUE_NODE_XEND (rogueContext->current->layout.x + (int32)rogueContext->current->layout.width)
#define ROGUE_NODE_YEND (rogueContext->current->layout.y + (int32)rogueContext->current->layout.height)
#define ROGUE_NODE_WIDTH (rogueContext->current->layout.width)
#define ROGUE_NODE_HEIGHT (rogueContext->current->layout.height)

#endif /* ROGUE_HELPER_H */
