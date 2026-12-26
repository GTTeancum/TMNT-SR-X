#ifndef MARVEL_PRODUCT_MAIN_FOCUS_NATIVE_H
#define MARVEL_PRODUCT_MAIN_FOCUS_NATIVE_H
#include "marvel_product_main_story_panel.h"
/* Actual native Story slide Enter calls source GameMenu.Focus=null
 * through same retained native Main services. No general-purpose
 * focus mutation or simulated source event. */
bool marvel_product_main_focus_native_clear(void*,const MarvelProductMainStoryPanel*);
#endif
