#ifndef MARVEL_PRODUCT_MAIN_SECTION_FADE_SOURCE_H
#define MARVEL_PRODUCT_MAIN_SECTION_FADE_SOURCE_H
#include "marvel_product_main_state3_source.h"
#include "marvel_original_main_section_flash.h"
typedef struct MarvelProductMainSectionFadeSource MarvelProductMainSectionFadeSource;
typedef enum MarvelMainFadeOccurrence {MARVEL_MAIN_FADE_GOTO=1,MARVEL_MAIN_FADE_ENTER,MARVEL_MAIN_FADE_TICK} MarvelMainFadeOccurrence;
typedef struct MarvelProductMainSectionFadeOps {
 MarvelMainSectionSourceReadOps authority;
 bool (*owns_actual_occurrence)(void*,const MarvelProductMainSectionFadeSource*,MarvelMainFadeOccurrence,uint64_t,float);
 /* Actual original MainMenu._nextState backing, NOT FSM.NextState. One
  * canonical retained field for original fade and right-panel states. */
 bool (*write_actual_next_section)(void*,const MarvelProductMainSectionFadeSource*,unsigned);
 bool (*read_actual_next_section)(void*,const MarvelProductMainSectionFadeSource*,unsigned*);
 /* Original FSM.ChangeState invokes actual old Exit/new Enter delegates
  * synchronously; no raw flow state or synthetic current UI flags. */
 bool (*change_actual_state)(void*,const MarvelProductMainSectionFadeSource*,unsigned);
 /* Real current source ContextManager single Fader, actual source
  * enum (0 transparent,1 opaque,2/3 transitions), not native enum. */
 bool (*request_actual_fade_out)(void*,const MarvelProductMainSectionFadeSource*,float,const uint8_t[4],bool);
 bool (*request_actual_fade_in)(void*,const MarvelProductMainSectionFadeSource*,float);
 bool (*read_actual_fade_state)(void*,const MarvelProductMainSectionFadeSource*,unsigned*);
} MarvelProductMainSectionFadeOps;
struct MarvelProductMainSectionFadeSource {
 const MarvelProductMainSectionFadeOps *ops;
 MarvelProductMainState3Source *state3;
 uint64_t visit,last_goto,last_tick;
 bool prepared,in_goto,entered,active,ticking,changing,failed;
};
bool marvel_product_main_section_fade_prepare(MarvelProductMainSectionFadeSource*,const MarvelProductMainSectionFadeOps*,MarvelProductMainState3Source*);
bool marvel_product_main_section_fade_goto(MarvelProductMainSectionFadeSource*,uint64_t);
bool marvel_product_main_section_fade_enter(MarvelProductMainSectionFadeSource*,uint64_t,float);
bool marvel_product_main_section_fade_tick(MarvelProductMainSectionFadeSource*,uint64_t,float);
#endif
