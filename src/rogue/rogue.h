#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

typedef struct Window Window;

void rogue_begin(Window* window);
void rogue_end();

void rogue_Rect(Color color);

void rogue_HPanel_begin();
void rogue_HPanel_end();

void rogue_VPanel_begin();
void rogue_VPanel_end();

float rogue_Slider();

void rogue_label(const char* text);
#endif /* ROGUE_H */
