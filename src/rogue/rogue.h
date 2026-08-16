#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

typedef struct Window Window;

void rogue_begin(Window* window);
void rogue_end();

void rogue_HPanel_begin();
void rogue_HPanel_end();

void rogue_VPanel_begin();
void rogue_VPanel_end();

void rogue_Rect(Color color);

void rogue_Label(char* text);

float rogue_Slider();

bool32 rogue_Button_begin();
void rogue_Button_end();
bool32 rogue_ButtonL(char* text);

#endif /* ROGUE_H */
