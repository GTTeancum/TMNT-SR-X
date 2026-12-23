#ifndef MARVEL_STAGE01_SOURCE_DEFAULT_MENU_VISUAL_H
#define MARVEL_STAGE01_SOURCE_DEFAULT_MENU_VISUAL_H
#include "marvel_stage01_frontend_render_scope.h"
#include "marvel_stage01_source_input_registry.h"
#include "marvel_native_action_markup.h"
/* Source DefaultController is a real separate display-only singleton,
 * NOT PlayerManager participant, native attached controller or generated
 * input. This restricted implementation covers original unjoined panel
 * PressToJoinButton and actual disconnected seat0 only. */
typedef struct MarvelSourceDefaultMenuVisual {
 MarvelSourceInputRegistry *registry;
 const MarvelFrontendRenderScope *panel[4];
 uint64_t id,scan_epoch;
 bool ready,failed;
} MarvelSourceDefaultMenuVisual;
bool marvel_source_default_menu_visual_prepare(MarvelSourceDefaultMenuVisual *,MarvelSourceInputRegistry *,uint64_t *serial);
bool marvel_source_default_menu_visual_panel(MarvelSourceDefaultMenuVisual *,const MarvelFrontendRenderScope *);
bool marvel_source_default_menu_visual_action(void *,const MarvelNativeMenuControl *,int32_t,MarvelCookedBytes *,uint64_t *);
bool marvel_source_default_menu_visual_effective(void *,MarvelCookedBytes,uint64_t,MarvelOriginalEffectiveAction *);
bool marvel_source_default_menu_visual_owns(void *,const MarvelOriginalEffectiveAction *);
bool marvel_source_default_menu_visual_flash(void *,uint64_t,int32_t,float *,bool *,bool *);
#endif
