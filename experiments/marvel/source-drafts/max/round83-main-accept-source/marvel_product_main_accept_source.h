#ifndef MARVEL_PRODUCT_MAIN_ACCEPT_SOURCE_H
#define MARVEL_PRODUCT_MAIN_ACCEPT_SOURCE_H
#include "marvel_product_main_story_panel.h"
typedef struct MarvelProductMainAcceptSource MarvelProductMainAcceptSource;
typedef struct MarvelProductMainAcceptSourceOps {
 void *ctx;
 /* Actual original MenuContext.Tick #13929 IL0x306..0x333 after real
  * ButtonDisplay.Tick, GameMenu.Tick, direction and X/Y/LB/RB queries.
  * Root must prove the original source action visit, not a general
  * current Main poll. Keep this synchronous scope also through an actual
  * Story context switch request until virtual Accept has returned. */
 bool (*owns_actual_accept_query)(void*,const MarvelProductMainAcceptSource*,uint64_t,float);
} MarvelProductMainAcceptSourceOps;
struct MarvelProductMainAcceptSource {
 const MarvelProductMainAcceptSourceOps *ops;
 MarvelProductMainStorySource *story;
 MarvelProductMainStoryPanel *panel;
 MarvelSourceMenuButtonSample sample;
 uint64_t visit,last_visit;
 float dt;
 unsigned entry_state;
 bool prepared,querying,invoking,failed;
};
bool marvel_product_main_accept_source_prepare(MarvelProductMainAcceptSource*,const MarvelProductMainAcceptSourceOps*,MarvelProductMainStorySource*,MarvelProductMainStoryPanel*);
/* One actual #13929 query, no caller-supplied press. 'called' says whether
 * virtual Accept was actually reached; 'source_return' is its original
 * Boolean return (MenuContext.Accept literal false). Neither is consent. */
bool marvel_product_main_accept_source_visit(MarvelProductMainAcceptSource*,uint64_t,float,bool*called,bool*source_return);
/* Forward root StorySource/StoryPanel callbacks to the same synchronous
 * owner. No repeat query, no fabricated selection, no legal decision. */
bool marvel_product_main_accept_source_owns_story(void*,const MarvelProductMainStorySource*,const MarvelSourceMenuButtonSample*);
bool marvel_product_main_accept_source_owns_panel(void*,const MarvelProductMainStoryPanel*,MarvelMainPanelOccurrence,const MarvelSourceMenuButtonSample*);
#endif
