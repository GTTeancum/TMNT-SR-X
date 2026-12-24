#ifndef MARVEL_LEVEL01_PRODUCT_OVERLAY_OWNER_H
#define MARVEL_LEVEL01_PRODUCT_OVERLAY_OWNER_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_stage01_product_stage_context.h"
typedef struct {
    ColorOverlay *native;
    const char *source_name,*priority;
    uint64_t allocation;
    bool inserted,initialized,reset,has_focus,just_regained_focus;
    size_t reset_visits,postreset_visits,visibility_visits,lose_visits,regain_visits,post_regain_visits;
} MarvelLevel01ProductOverlay;
typedef struct {
    void *ctx;
    /* Original Playfield.Init.InsertGameObject index0, real source
     * constructor identity and actual source inserted list ownership. */
    bool (*owns_actual_insert)(void*,const MarvelStage01RoomOwner*,const ColorOverlay*,const char*,const char*,uint64_t,bool background);
    bool (*owns_actual_lifecycle)(void*,const MarvelStage01RoomOwner*,uint64_t,MarvelLevel01BasicSourceVisit);
    bool (*read_original_initial_ambient)(void*,const MarvelStage01RoomOwner*,uint64_t,uint8_t[4]);
    bool (*record_original_overlay_invalidation)(void*,const MarvelStage01RoomOwner*,uint64_t,const ColorOverlay*);
    bool (*owns_actual_focus)(void*,const MarvelStage01RoomOwner*,uint64_t,MarvelLevel01SourceFocusVisit);
} MarvelLevel01ProductOverlayOps;
typedef struct {
    MarvelStage01RoomOwner *room;
    MarvelLevel01ProductOverlayOps ops;
    MarvelLevel01ProductOverlay items[2]; /* native background,foreground; source inserted order inverse */
    size_t inserted;
    bool prepared;
} MarvelLevel01ProductOverlayOwner;
bool marvel_level01_product_overlay_prepare(MarvelLevel01ProductOverlayOwner*,MarvelStage01RoomOwner*,MarvelLevel01ProductOverlayOps);
bool marvel_level01_product_overlay_insert(MarvelLevel01ProductOverlayOwner*,bool background,uint64_t actual_source_allocation);
bool marvel_level01_product_overlay_visit(MarvelLevel01ProductOverlayOwner*,uint64_t,MarvelLevel01BasicSourceVisit);
bool marvel_level01_product_overlay_read(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductFocusRef[2]);
bool marvel_level01_product_overlay_owns(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*);
bool marvel_level01_product_overlay_focus(void*,MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelLevel01SourceFocusVisit);
bool marvel_level01_product_overlay_verify_focus(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelLevel01SourceFocusVisit);
#endif
