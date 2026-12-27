#ifndef MARVEL_PRODUCT_MAIN_STATE4_SOURCE_H
#define MARVEL_PRODUCT_MAIN_STATE4_SOURCE_H
#include "marvel_product_main_selection_logic.h"
#include "marvel_product_main_story_panel.h"
typedef enum MarvelMainState4Event {MARVEL_MAIN_STATE4_ENTER=1,MARVEL_MAIN_STATE4_TICK,MARVEL_MAIN_STATE4_EXIT} MarvelMainState4Event;
typedef struct MarvelProductMainState4Source MarvelProductMainState4Source;
typedef struct MarvelProductMainState4SourceOps {
 void *ctx;
 bool (*owns_actual_event)(void*,const MarvelProductMainState4Source*,MarvelMainState4Event,uint64_t,float);
 bool (*read_actual_previous_state)(void*,const MarvelProductMainState4Source*,unsigned*);
 bool (*set_actual_story_focus)(void*,const MarvelProductMainState4Source*,const MarvelNativeMenuControl*);
 bool (*update_actual_right_description)(void*,const MarvelProductMainState4Source*,const MarvelNativeMenuControl*,uint64_t);
} MarvelProductMainState4SourceOps;
struct MarvelProductMainState4Source {
 const MarvelProductMainState4SourceOps *ops;
 MarvelProductMainStorySource *story;
 MarvelProductMainStoryPanel *panel;
 MarvelProductMainSelectionLogic *selection;
 uint64_t visit,last_enter,last_tick,last_exit;
 float event_dt;
 MarvelMainState4Event phase;
 bool prepared,active,in_event,getter_live,failed;
};
bool marvel_product_main_state4_source_prepare(MarvelProductMainState4Source*,const MarvelProductMainState4SourceOps*,MarvelProductMainStorySource*,MarvelProductMainStoryPanel*,MarvelProductMainSelectionLogic*);
bool marvel_product_main_state4_source_enter(MarvelProductMainState4Source*,uint64_t,float);
bool marvel_product_main_state4_source_tick(MarvelProductMainState4Source*,uint64_t,float);
bool marvel_product_main_state4_source_exit(MarvelProductMainState4Source*,uint64_t,float);
bool marvel_product_main_state4_source_owns_event(const MarvelProductMainState4Source*,MarvelMainState4Event);
bool marvel_product_main_state4_source_owns_player_getter(const MarvelProductMainState4Source*);
#endif
