#ifndef ROGUE_H
#define ROGUE_H

#include "../base.h"

typedef struct Window Window;

void rogue_begin(Window* window);
void rogue_end();

void rogue_Panel_begin();
void rogue_Panel_end();

void rogue_HBox_begin();
void rogue_HBox_end();

void rogue_VBox_begin();
void rogue_VBox_end();

void rogue_CBox_begin(bool32 horizontal, bool32 vertical);
void rogue_CBox_end();

void rogue_Rect(Color color);

void rogue_Label(char* text);

float rogue_Slider();

bool32 rogue_Button_begin();
void rogue_Button_end();
bool32 rogue_ButtonL(char* text);

#endif /* ROGUE_H */
