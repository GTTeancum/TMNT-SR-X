#ifndef MARVEL_STAGE01_FRONTEND_RENDER_SCOPE_H
#define MARVEL_STAGE01_FRONTEND_RENDER_SCOPE_H
#include "marvel_stage01_source_frontend_visual.h"
#include "marvel_stage01_source_save_owner.h"
#include "marvel_stage01_native_frontend_presenter.h"
/* Independent ORIGINAL visual data projection. NOT ContextManager entry,
 * not actual menu navigation, not a joined player, never legal consent.
 * Caller must own all actual typed source assets. Optional source fresh
 * Save snapshot is read-only and must remain unaccepted/unmarked. */
typedef struct MarvelFrontendScopeOps {
 void *ctx;
 bool (*owns_source_menu)(void *,const MarvelFrontendMenu *,uint64_t source);
 bool (*owns_source_catalog)(void *,const MarvelStageDataCatalogOwner *);
 bool (*owns_source_save)(void *,const MarvelSourceSaveOwner *);
 /* Original GetSelectionZone and GetCurrentFrameRect on actual retained
  * pre-Setup native animator. Pass null scope if independent source art view. */
 bool (*frame_rect)(void *,const MarvelNativeMenuControl *,const char *clip,int32_t out[4]);
} MarvelFrontendScopeOps;
typedef struct MarvelFrontendScopeItem {
 const MarvelStageDataObject *stage; uint64_t control;
 float initial_x,initial_y; int32_t rect[4]; bool completed,locked,selected;
} MarvelFrontendScopeItem;
typedef struct MarvelFrontendRenderScope {
 const MarvelFrontendScopeOps *ops;
 MarvelNativeMenuTree tree;
 const MarvelStageDataCatalogOwner *stages;
 const MarvelSourceSaveOwner *source_save;
 const MarvelStageDataObject *visual_stage; /* never actual CurrentStageData */
 MarvelSourceFrontendVisualOverride overrides[MARVEL_NATIVE_MENU_NODES];
 MarvelCookedBytes clip[MARVEL_NATIVE_MENU_NODES];
 char stage_title[128],bg[32],icon[32],panel_path[128];
 MarvelFrontendScopeItem items[64];
 size_t item_count;
 float group_x;
 unsigned panel_index,source_max_players;
 bool ready,failed;
} MarvelFrontendRenderScope;
bool marvel_frontend_render_scope_project(MarvelFrontendRenderScope *,const MarvelFrontendMenu *,uint64_t source,uint64_t *serial,const MarvelFrontendScopeOps *);
/* Story visual projection: no save => source no-host Setup (Prologue only
 * unlocked and no selected stage); a genuinely retained fresh source Save
 * enables independent preview of original initial map layout and selection
 * without claiming a host, GameInfo mutation, or legal navigation. */
bool marvel_frontend_render_scope_mission(MarvelFrontendRenderScope *,const MarvelStageDataCatalogOwner *,MarvelSourceSaveOwner *,
    MarvelCookedBytes actual_first_stage,float resolution_x);
bool marvel_frontend_render_scope_character(MarvelFrontendRenderScope *,const MarvelStageDataCatalogOwner *,
    MarvelCookedBytes actual_first_stage,unsigned actual_max_players);
/* Standalone actual CharacterSelectPanel nested menu with no players, source
 * state0 only. The real ButtonControl renderer still requires actual source
 * MenuController.DefaultController and source action mapping. */
bool marvel_frontend_render_scope_panel(MarvelFrontendRenderScope *,unsigned panel_index,unsigned actual_max_players);
bool marvel_frontend_render_scope_apply(const MarvelFrontendRenderScope *,MarvelFrontendPresenter *);
const MarvelSourceFrontendVisualOverride *marvel_frontend_render_scope_override(const MarvelFrontendRenderScope *,uint64_t);
bool marvel_frontend_render_scope_lines(const MarvelFrontendRenderScope *,const MarvelNativeMenuControl *,
    bool (*draw)(void *,float,float,float,float,unsigned,uint32_t,float),void *);
/* Scope deliberately never provides input, legal or context callbacks. */
#endif
