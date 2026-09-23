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



//RenderData
#define ROGUE_SHADER_CREATE(vertexSource, fragmentSource, dest) {\
	int32 success;\
	uint32 vertexShader = glCreateShader(GL_VERTEX_SHADER);\
	glShaderSource(vertexShader,1,(vertexSource),NULL);\
	glCompileShader(vertexShader);\
	glGetShaderiv(vertexShader,GL_COMPILE_STATUS,&success);\
	if(!success)\
	{\
		char message[1024];\
		glGetShaderInfoLog(vertexShader,1024,NULL,message);\
		printf("Failed To Compile Vertex Shader!\n");\
		printf("%s\n",message);\
	}\
	\
	uint32 fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);\
	glShaderSource(fragmentShader,1,(fragmentSource),NULL);\
	glCompileShader(fragmentShader);\
	glGetShaderiv(fragmentShader,GL_COMPILE_STATUS,&success);\
	if(!success)\
	{\
		char message[1024];\
		glGetShaderInfoLog(fragmentShader,1024,NULL,message);\
		printf("Failed To Compile Fragement Shader!\n");\
		printf("%s\n",message);\
	}\
	\
	uint32 shaderProgram = glCreateProgram();\
	glAttachShader(shaderProgram,vertexShader);\
	glAttachShader(shaderProgram,fragmentShader);\
	glLinkProgram(shaderProgram);\
	glGetShaderiv(shaderProgram,GL_LINK_STATUS,&success);\
	if(!success)\
	{\
		printf("Failed To Link Shader Program!\n");\
	}\
	\
	glDeleteShader(vertexShader);\
	glDeleteShader(fragmentShader);\
	(dest) = shaderProgram;}

#define ROGUE_RENDERQUEUE_CREATE(queue, cap) {\
	(queue) = rogueContext->mallocFunc(rogueContext->mallocCtx, sizeof(rogue_RenderQueue) + (cap) * sizeof(rogue_RenderInstance));\
	*(queue) = (rogue_RenderQueue)\
	{\
		.capacity = (cap),\
		.size = 0,\
		.changed = true,\
		.ssbo = 0,\
	};\
		\
	glGenBuffers(1, &(queue)->ssbo);\
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, (queue)->ssbo);\
	glBufferData(\
    	GL_SHADER_STORAGE_BUFFER,\
    	(cap) * sizeof(rogue_RenderInstance),\
		(queue)+1,\
		GL_DYNAMIC_DRAW\
    );\
	glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);}
	

#define ROGUE_RENDERQUEUE_VALUE(type, slot, value) \
	if(instance->type.slot != value)\
	{\
		instance->type.slot = value;\
		queue->changed = true;\
	}\

#define ROGUE_RENDERQUEUE_RECT_DRAW(queue) {\
	if((queue)->changed)\
	{\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, (queue)->ssbo);\
		glBufferSubData(\
    		GL_SHADER_STORAGE_BUFFER,\
   			0,\
  		 	(queue)->size * sizeof(rogue_RenderInstance),\
 		  	(queue) + 1\
			);\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);\
	}\
	glUseProgram(rogueContext->rectShader);\
	glUniform2f(0, rogueContext->input.width/2.0f, rogueContext->input.height/2.0f);\
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, (queue)->ssbo);\
	glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, (queue)->size);}

#define ROGUE_RENDERQUEUE_TEXT_DRAW(queue) {\
	if((queue)->changed)\
	{\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, (queue)->ssbo);\
		glBufferSubData(\
    		GL_SHADER_STORAGE_BUFFER,\
   			0,\
  		 	(queue)->size * sizeof(rogue_RenderInstance),\
 		  	(queue) + 1\
			);\
		glBindBuffer(GL_SHADER_STORAGE_BUFFER, 0);\
	}\
	glUseProgram(rogueContext->textShader);\
	glUniform2f(0, rogueContext->input.width/2.0f, rogueContext->input.height/2.0f);\
	glActiveTexture(GL_TEXTURE0);\
	glBindTexture(GL_TEXTURE_2D, rogueContext->fontTexture);\
	glBindBufferBase(GL_SHADER_STORAGE_BUFFER, 0, (queue)->ssbo);\
	glDrawArraysInstanced(GL_TRIANGLE_FAN, 0, 4, (queue)->size);}


//DRAW
#define ROGUE_DRAW_RECT(x,y,w,h,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectStaticQueue, (x), (y), (x)+(w), (y)+(h), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_RECT_R(x,y,w,h,rtl,rtr,rbl,rbr,c) \
	rogue_Render_addRectToQueue(rogueContext->rectStaticQueue, (x), (y), (x)+(w), (y)+(h), (rtl), (rtr), (rbl), (rbr), (c))

#define ROGUE_DRAW_CIRCLE(x,y,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectStaticQueue, (x)-(r), (y)-(r), (x)+(r), (y)+(r), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_CIRCLE_C(x,y,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectStaticQueue, (x), (y), (x)+2*(r), (y)+2*(r), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_RECT_D(x,y,w,h,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectDynamicQueue, (x), (y), (x)+(w), (y)+(h), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_RECT_DR(x,y,w,h,rtl,rtr,rbl,rbr,c) \
	rogue_Render_addRectToQueue(rogueContext->rectDynamicQueue, (x), (y), (x)+(w), (y)+(h), (rtl), (rtr), (rbl), (rbr), (c))

#define ROGUE_DRAW_CIRCLE_D(x,y,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectDynamicQueue, (x)-(r), (y)-(r), (x)+(r), (y)+(r), (r), (r), (r), (r), (c))

#define ROGUE_DRAW_CIRCLE_CD(x,y,r,c) \
	rogue_Render_addRectToQueue(rogueContext->rectDynamicQueue, (x), (y), (x)+2*(r), (y)+2*(r), (r), (r), (r), (r), (c))



#define ROGUE_DRAW_TEXT(x,y,h,c,t,l) do{\
	char* data = (t);\
	uint32 leng = (l);\
	uint32 blockId = 0;\
	while ((leng) > 0)\
	{\
		uint64 v = 0;\
		uint32 count = leng >= 8 ? 8 : leng;\
		memcpy(&v, data, count);\
		rogue_Render_addTextToQueue(rogueContext->textQueue, (x) + (h) * 4.5 * blockId, (y), (x) + (h) * 4.5 * (blockId+1), (y) + (h), (c), (v));\
		data += count;\
		blockId ++;\
		leng -= count;\
	}}while(0)



//WINDOW
#define ROGUE_WINODWPOOL_GET(slot) do{\
	if(rogueContext->windowPool.size < 1) rogue_WindowPool_increase();\
	rogue_Window* pool_get_window = rogueContext->windowPool.next;\
	rogueContext->windowPool.size--;\
	rogueContext->windowPool.next = pool_get_window->next;\
	pool_get_window->next = NULL;\
	slot = pool_get_window;\
}while(0)

#define ROGUE_WINDOWPOOL_READD(window) do{\
	rogue_Window_reset(window);\
	window->next = rogueContext->windowPool.next;\
	rogueContext->windowPool.next = window;\
	rogueContext->windowPool.size++;\
}while(0)


// NODE
#define ROGUE_NODEPOOL_GET(slot) do{\
	if(rogueContext->nodePool.size < 1) rogue_NodePool_increase();\
	rogue_Node* pool_get_node = rogueContext->nodePool.next;\
	rogueContext->nodePool.size--;\
	rogueContext->nodePool.next = pool_get_node->relation.next;\
	pool_get_node->relation.next = NULL;\
	slot = pool_get_node;\
}while(0)

#define ROGUE_NODEPOOL_READD(node) do{\
	rogue_Node *rCurrent = node;\
	rogue_Node *finalParent = rCurrent->relation.parent;\
	while(rCurrent)\
	{\
		if (rCurrent -> relation.firstChild)\
		{\
			rCurrent = rCurrent->relation.firstChild;\
			continue;\
		}\
		rogue_Node* next = rCurrent->relation.next;\
		rogue_Node* parent = rCurrent->relation.parent;\
		rogue_Node_reset(rCurrent);\
		rCurrent->relation.next = rogueContext->nodePool.next;\
		rogueContext->nodePool.next = rCurrent;\
		rogueContext->nodePool.size ++;\
		if(next)\
		{\
			rCurrent = next;\
			continue;\
		}\
		if(parent != finalParent)\
		{\
			parent->relation.firstChild = NULL;\
			rCurrent = parent;\
			continue;\
		}\
		rCurrent = NULL;\
	}\
}while(0)\

#define ROGUE_NODE_MAKE_NEXT() do{\
	if(!rogueContext->current)\
	{\
		ROGUE_NODEPOOL_GET(rogueContext->current);\
		rogueContext->currentParent->relation.firstChild = rogueContext->current;\
		rogueContext->currentParent->relation.lastChild = rogueContext->current;\
	}\
	else if(rogueContext->currentParent->relation.childrenCount == 0)\
	{\
	}\
	else if(!rogueContext->current->relation.next)\
	{\
		rogue_Node* n;\
		ROGUE_NODEPOOL_GET(n);\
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
	rogueContext->current->style = &rogue_defaultStyle;\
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

#define ROGUE_NODE_INVALIDPARENTPARENT(t)(\
		(!rogueContext->currentParent->relation.parent) ||\
		(rogueContext->currentParent->relation.parent->type != (t)) ||\
		(!rogueContext->currentParent->relation.parent->relation.parent))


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
#define ROGUE_NODE_CWIDTH (rogueContext->current->layout.childrenWidth)
#define ROGUE_NODE_CHEIGHT (rogueContext->current->layout.childrenHeight)
#define ROGUE_NODE_PADDING (rogueContext->current->layout.padding)
#define ROGUE_NODE_DIRECTION (rogueContext->current->style->direction)

#define ROGUE_NODE_SIZE_PRIMARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_WIDTH : ROGUE_NODE_HEIGHT)
#define ROGUE_NODE_SIZE_SECONDARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_HEIGHT : ROGUE_NODE_WIDTH)
#define ROGUE_NODE_CSIZE_PRIMARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_CWIDTH : ROGUE_NODE_CHEIGHT)
#define ROGUE_NODE_CSIZE_SECONDARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_CHEIGHT : ROGUE_NODE_CWIDTH)
#define ROGUE_NODE_LOCATION_PRIMARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_X : ROGUE_NODE_Y)
#define ROGUE_NODE_LOCATION_SECONDARY (!ROGUE_NODE_DIRECTION ? ROGUE_NODE_Y : ROGUE_NODE_X)
#define ROGUE_NODE_PS_CHOOSE(p,s) (!ROGUE_NODE_DIRECTION ? p : s)

#endif /* ROGUE_HELPER_H */
