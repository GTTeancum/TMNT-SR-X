#ifndef MARVEL_PRODUCT_MAIN_STATE3_SOURCE_H
#define MARVEL_PRODUCT_MAIN_STATE3_SOURCE_H
#include "marvel_product_main_notification_source.h"
#include "marvel_product_main_selection_logic.h"
typedef struct MarvelProductMainState3Source MarvelProductMainState3Source;
typedef struct MarvelProductMainState3SourceOps {
 MarvelMainSectionSourceReadOps authority;
 /* Actual original FSM Enter/Tick/Exit delegate, not caller timer or
  * generic state flags. Enter/Exit source delegate dt=0. */
 bool (*owns_actual_event)(void*,const MarvelProductMainState3Source*,MarvelMainSectionSourceReadPhase,uint64_t,float);
 /* Current closed-only MultiDash cannot support Main.Visible=true.
  * Must prove actual same retained source visible Tick/Render owner. */
 bool (*owns_actual_visible_multidash_route)(void*,const MarvelProductMainState3Source*);
 bool (*read_actual_previous_state)(void*,const MarvelProductMainState3Source*,unsigned*);
 bool (*read_actual_next_state)(void*,const MarvelProductMainState3Source*,unsigned*);
 /* Exact #1853 actual source LocID/dialog setter, not synthetic strings
    or a display assertion. Must read actual source Selection. */
 bool (*update_actual_main_description)(void*,const MarvelProductMainState3Source*,const MarvelNativeMenuControl*,uint64_t);
} MarvelProductMainState3SourceOps;
struct MarvelProductMainState3Source {
 const MarvelProductMainState3SourceOps *ops;
 MarvelProductMainStorySource *story;
 MarvelProductMainSelectionLogic *selection;
 MarvelProductMainNotificationSource *notifications;
 uint64_t visit,last_enter,last_tick,last_exit;
 unsigned phase;
 float event_dt;
 bool prepared,active,in_event,music_live,failed;
};
bool marvel_product_main_state3_source_prepare(MarvelProductMainState3Source*,const MarvelProductMainState3SourceOps*,MarvelProductMainStorySource*,MarvelProductMainSelectionLogic*,MarvelProductMainNotificationSource*);
bool marvel_product_main_state3_source_enter(MarvelProductMainState3Source*,uint64_t,float);
bool marvel_product_main_state3_source_tick(MarvelProductMainState3Source*,uint64_t,float);
bool marvel_product_main_state3_source_exit(MarvelProductMainState3Source*,uint64_t,float);
bool marvel_product_main_state3_source_owns_music(const MarvelProductMainState3Source*,const MarvelFrontendFlow*);
#ifdef TMNX_MARVEL_PRODUCT_MAIN_STATE3_SOURCE
bool marvel_frontend_flow_emit_main_state3_music(MarvelFrontendFlow*,const MarvelProductMainState3Source*);
#endif
#endif
