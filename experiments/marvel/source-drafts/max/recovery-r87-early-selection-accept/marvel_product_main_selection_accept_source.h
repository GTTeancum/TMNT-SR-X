#ifndef MARVEL_PRODUCT_MAIN_SELECTION_ACCEPT_SOURCE_H
#define MARVEL_PRODUCT_MAIN_SELECTION_ACCEPT_SOURCE_H
#include "marvel_product_main_story_source.h"
typedef struct MarvelProductMainSelectionAcceptSource MarvelProductMainSelectionAcceptSource;
typedef struct MarvelProductMainSelectionAcceptOps { void *ctx; bool (*owns_actual_game_menu_query)(void*,const MarvelProductMainSelectionAcceptSource*,uint64_t,float); bool (*play_actual_selection_sound)(void*,MarvelProductMainSelectionAcceptSource*,const char*); } MarvelProductMainSelectionAcceptOps;
struct MarvelProductMainSelectionAcceptSource { const MarvelProductMainSelectionAcceptOps *ops; MarvelProductMainStorySource *story; const MarvelNativeMenuControl *focus; const MarvelProductMainMenuItem *selected; MarvelSourceMenuButtonSample sample; uint64_t visit,last_visit,serial; float dt; unsigned state; bool prepared,querying,invoking,sound_live,claimed,failed; };
bool marvel_product_main_selection_accept_prepare(MarvelProductMainSelectionAcceptSource*,const MarvelProductMainSelectionAcceptOps*,MarvelProductMainStorySource*);
bool marvel_product_main_selection_accept_visit(MarvelProductMainSelectionAcceptSource*,uint64_t,float,bool *called);
bool marvel_product_main_selection_claim_confirm(MarvelProductMainSelectionAcceptSource*,const char*,uint64_t*);
#endif
