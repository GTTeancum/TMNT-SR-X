#ifndef MARVEL_PRODUCT_MAIN_SELECTION_NATIVE_ANIM_H
#define MARVEL_PRODUCT_MAIN_SELECTION_NATIVE_ANIM_H
#include "marvel_product_main_selection_render.h"
/* Actual retained Main source Selection noarg Animator.Render leaf.
 * Future root wrapper passes actual same NativeMainServices pointer. */
bool marvel_product_main_selection_native_anim(void*,const MarvelProductMainSelectionRender*,const Animator*,const MarvelFrontendAnimLease*,float,float,uint32_t,float);
#endif
