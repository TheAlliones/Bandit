#ifndef ROGUE_H
#define ROGUE_H

typedef struct RenderContext RenderContext;

#ifndef ROGUE_MAX_CHILDREN
#define ROGUE_MAX_CHILDREN 8	
#endif /* ROGUE_MAX_CHILDREN */



#ifndef ROGUE_PRIMARY_COLOR
#define ROGUE_PRIMARY_COLOR (Color) {160,  90, 220}	
#endif /* ROGUE_PRIMARY_COLOR */

#ifndef ROGUE_SECONDARY_COLOR
#define ROGUE_SECONDARY_COLOR (Color) { 50, 200, 220}
#endif /* ROGUE_SECONDARY_COLOR */

#ifndef ROGUE_BORDER_COLOR
#define ROGUE_BORDER_COLOR (Color) { 30, 50, 145}
#endif /* ROGUE_BORDER_COLOR */


void rogue_begin();
void rogue_end(RenderContext* renderContext);

void rogue_Rect();

void rogue_HPanel_begin();
void rogue_HPanel_end();

void rogue_VPanel_begin();
void rogue_VPanel_end();


#endif /* ROGUE_H */
