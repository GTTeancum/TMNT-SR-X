#ifndef MARVEL_ORIGINAL_MAIN_PANEL_SLIDE_H
#define MARVEL_ORIGINAL_MAIN_PANEL_SLIDE_H
#include <stdbool.h>
/* Original Game.exe #1877 source local timer and Sine/Sine EaseInOut.
 * No source state, controller, Popup, or Save writes in this arithmetic. */
typedef struct MarvelOriginalMainPanelSlide {
 float remaining,position_x,black_alpha;
 bool change_state;
} MarvelOriginalMainPanelSlide;
bool marvel_original_main_panel_slide(float remaining,float dt,float start_x,float actual_target_width,bool closing,MarvelOriginalMainPanelSlide*);
#endif
