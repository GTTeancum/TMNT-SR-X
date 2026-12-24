#ifndef MARVEL_LEVEL01_PRODUCT_OVERLAY_OWNER_H
#define MARVEL_LEVEL01_PRODUCT_OVERLAY_OWNER_H
#include "marvel_level01_live_draw_bridge.h"
#include "marvel_stage01_product_stage_context.h"
typedef struct {
    ColorOverlay *native;
    const char *source_name,*priority;
    MarvelCookedGuid source_guid;
    uint64_t allocation,registration_generation,init_generation,reset_generation,postreset_generation,visibility_generation;
    bool inserted,initialized,reset,has_focus,just_regained_focus,active,visibility_updated,visible,audible;
    size_t reset_visits,postreset_visits,visibility_visits,lose_visits,regain_visits,post_regain_visits;
} MarvelLevel01ProductOverlay;
typedef struct {
    void *ctx;
    /* Original Playfield.Init.InsertGameObject index0, real source
     * constructor identity and actual source inserted list ownership. */
    /* Actual original CLR constructor Guid.NewGuid on genuine source
     * allocation, never a synthetic GUID derived from native pointer. */
    bool (*read_actual_overlay_guid)(void*,const MarvelStage01RoomOwner*,const ColorOverlay*,uint64_t,MarvelCookedGuid*);
    bool (*owns_actual_insert)(void*,const MarvelStage01RoomOwner*,const ColorOverlay*,const char*,const char*,uint64_t,bool background);
    bool (*owns_actual_lifecycle)(void*,const MarvelStage01RoomOwner*,uint64_t,MarvelLevel01BasicSourceVisit);
    bool (*read_original_initial_ambient)(void*,const MarvelStage01RoomOwner*,uint64_t,uint8_t[4]);
    bool (*record_original_overlay_invalidation)(void*,const MarvelStage01RoomOwner*,uint64_t,const ColorOverlay*);
    /* Actual source Registry.ClearAll and same source logical overlay
     * GameObject2d.set_Scene; no fake physical identity. */
    bool (*owns_actual_overlay_registry_clear)(void*,const MarvelStage01SourceRegistry*,uint64_t,uint64_t);
    bool (*owns_actual_overlay_set_scene)(void*,const MarvelStage01SourceRegistry*,const ColorOverlay*,uint64_t,MarvelCookedGuid,uint64_t);
    bool (*read_actual_overlay_active)(void*,const MarvelStage01RoomOwner*,uint64_t,bool*);
    bool (*read_actual_visible_rect)(void*,const Scene*,Rect,bool*);
    bool (*owns_actual_focus)(void*,const MarvelStage01RoomOwner*,uint64_t,MarvelLevel01SourceFocusVisit);
} MarvelLevel01ProductOverlayOps;
typedef struct {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistry *registry;
    const struct MarvelStage01ClassLocalScope *class_scope;
    uint64_t registry_generation;size_t registry_visits,registry_clears;
    MarvelLevel01ProductOverlayOps ops;
    MarvelLevel01ProductOverlay items[2]; /* native background,foreground; source inserted order inverse */
    size_t inserted;
    bool prepared;
} MarvelLevel01ProductOverlayOwner;
bool marvel_level01_product_overlay_prepare(MarvelLevel01ProductOverlayOwner*,MarvelStage01RoomOwner*,MarvelLevel01ProductOverlayOps);
/* Explicit actual class-local source Playfield/Layer proof only. Not
 * a product publication or a synthetic Room phase transition. */
bool marvel_level01_class_overlay_prepare(MarvelLevel01ProductOverlayOwner*,const struct MarvelStage01ClassLocalScope*,MarvelLevel01ProductOverlayOps);
bool marvel_level01_product_overlay_insert(MarvelLevel01ProductOverlayOwner*,bool background,uint64_t actual_source_allocation);
bool marvel_level01_product_overlay_bind_registry(MarvelLevel01ProductOverlayOwner*,MarvelStage01SourceRegistry*);
bool marvel_level01_product_overlay_clear_registry(void*,const MarvelStage01SourceRegistry*,uint64_t);
bool marvel_level01_product_overlay_set_scene(void*,const MarvelStage01SourceRegistry*,size_t,uint64_t);
bool marvel_level01_product_overlay_visit(MarvelLevel01ProductOverlayOwner*,uint64_t,MarvelLevel01BasicSourceVisit);
bool marvel_level01_product_overlay_read(void*,const MarvelStage01RoomOwner*,MarvelStage01ProductFocusRef[2]);
bool marvel_level01_product_overlay_owns(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*);
bool marvel_level01_product_overlay_focus(void*,MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelLevel01SourceFocusVisit);
bool marvel_level01_product_overlay_verify_focus(void*,const MarvelStage01RoomOwner*,const MarvelStage01ProductFocusRef*,MarvelLevel01SourceFocusVisit);
#endif
