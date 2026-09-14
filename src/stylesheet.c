#include "rogue/rogue.h"

rogue_Style upperStyle = 
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};


rogue_Style lowerStyle = 
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 20,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_CENTER,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};

rogue_Style labelStyle = 
{
	.width.value = 1000,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 1000,
	.height.type = ROGUE_SIZE_RELATIVE,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_HORIZONTAL,
	.spacing = 5,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};


