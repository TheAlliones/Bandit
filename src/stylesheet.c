#include "rogue/rogue.h"

rogue_Style rootStyle = 
{
	.width.value = 0,
	.width.type = ROGUE_SIZE_GROW,
	.width.wrap = false,
	
	.height.value = 0,
	.height.type = ROGUE_SIZE_GROW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 0,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_CENTER,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};


rogue_Style panelStyle = 
{
	.width.value = 500,
	.width.type = ROGUE_SIZE_PERCENT_WINDOW,
	.width.wrap = false,
	
	.height.value = 500,
	.height.type = ROGUE_SIZE_PERCENT_WINDOW,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 10,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_CENTER,
};

rogue_Style rectStyle = 
{
	.width.value = 100,
	.width.type = ROGUE_SIZE_PERCENT_WINDOW,
	.width.wrap = false,
	
	.height.value = 1000,
	.height.type = ROGUE_SIZE_RELATIVE,
	.height.wrap = false,
	
	.grow = 10,
	.padding = 15,
	.direction = ROGUE_STYLE_DIRECTION_VERTICAL,
	.spacing = 0,
	.layout = ROGUE_STYLE_LAYOUT_FRONT,
	.arrangment = ROGUE_STYLE_ARRANGEMENT_FRONT,
};

