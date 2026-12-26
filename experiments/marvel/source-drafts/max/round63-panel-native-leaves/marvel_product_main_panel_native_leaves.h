#ifndef MARVEL_PRODUCT_MAIN_PANEL_NATIVE_LEAVES_H
#define MARVEL_PRODUCT_MAIN_PANEL_NATIVE_LEAVES_H
#include "marvel_product_main_story_panel.h"
/* Direct partial native Main services provider. ctx = same retained
 * MarvelProductNativeMainServices. No source FSM/input admission here:
 * panel owner must already qualify the actual source action/visit. */
bool marvel_product_main_panel_native_active_buttons(void*,const MarvelProductMainStoryPanel*,unsigned);
bool marvel_product_main_panel_native_width(void*,const MarvelProductMainStoryPanel*,const MarvelFrontendPresentedControl*,float*);
#endif
