#ifndef ROGUE_H
#define ROGUE_H

typedef struct Window Window;

#ifndef ROGUE_MAX_CHILDREN
#define ROGUE_MAX_CHILDREN 8	
#endif /* ROGUE_MAX_CHILDREN */


#ifndef ROGUE_OUTER_PADDING
#define ROGUE_OUTER_PADDING 0.005f	
#endif /* ROGUE_OUTER_PADDING */

#ifndef ROGUE_INNER_PADDING
#define ROGUE_INNER_PADDING 0.01f	
#endif /* ROGUE_INNER_PADDING */


#ifndef ROGUE_PRIMARY_COLOR
#define ROGUE_PRIMARY_COLOR (Color) {43, 45, 66}	
#endif /* ROGUE_PRIMARY_COLOR */

#ifndef ROGUE_SECONDARY_COLOR
#define ROGUE_SECONDARY_COLOR (Color) {22, 23, 33}
#endif /* ROGUE_SECONDARY_COLOR */

#ifndef ROGUE_BORDER_COLOR
#define ROGUE_BORDER_COLOR (Color) {107, 107, 122}
#endif /* ROGUE_BORDER_COLOR */

#ifndef ROGUE_HIGHLIGHT_COLOR
#define ROGUE_HIGHLIGHT_COLOR (Color) {171, 168, 178}
#endif /* ROGUE_HIGHLIGHT_COLOR */


void rogue_begin(Window* window);
void rogue_end();

void rogue_Rect();

void rogue_HPanel_begin();
void rogue_HPanel_end();

void rogue_VPanel_begin();
void rogue_VPanel_end();

void rogue_Slider();


#endif /* ROGUE_H */
