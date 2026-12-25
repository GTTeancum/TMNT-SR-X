#ifndef MARVEL_STAGE01_LOGICAL_OVERLAY_REGISTRY_H
#define MARVEL_STAGE01_LOGICAL_OVERLAY_REGISTRY_H
#include "marvel_stage01_source_registry.h"
#include "marvel_source_identity_time.h"
/* The actual original layer inserts two ColorOverlayGameObject source
 * carriers; native storage is embedded, not a SceneObject. Their GUIDs
 * and logical SetScene source registrations belong to same Scene domain. */
typedef struct MarvelStage01LogicalOverlayEntry {
    ColorOverlay*native;
    Scene*source_scene;
    MarvelCookedGuid id;
    uint64_t allocation,registration_generation;
    bool inserted,source_active;
} MarvelStage01LogicalOverlayEntry;
typedef struct MarvelStage01LogicalOverlayRegistry {
    MarvelStage01SourceRegistry*registry;
    MarvelSourceNewGuidOwner*guid;
    uint64_t*serial;
    void*ctx;
    bool(*owns_actual_phase)(void*,const MarvelStage01RoomOwner*,unsigned ordinal);
    MarvelStage01LogicalOverlayEntry items[2]; /* native BG/FG; source order FG/BG */
    size_t inserted,registered;
    uint64_t generation,clear_visits;
    bool prepared,failed;
} MarvelStage01LogicalOverlayRegistry;
/* phase ordinals 1 source Playfield.Init construction/insertion; 2 source
 * actual initial/repeat Registry bind; 3 original Reset.ClearAll. Caller
 * is authentic source iteration owner, not a general overlay mutation. */
bool marvel_stage01_logical_overlay_registry_prepare(MarvelStage01LogicalOverlayRegistry*,MarvelStage01SourceRegistry*,MarvelSourceNewGuidOwner*,uint64_t*,void*,bool(*)(void*,const MarvelStage01RoomOwner*,unsigned));
bool marvel_stage01_logical_overlay_construct(MarvelStage01LogicalOverlayRegistry*,bool background,uint64_t*allocation);
bool marvel_stage01_logical_overlay_read_guid(void*,const MarvelStage01RoomOwner*,const ColorOverlay*,uint64_t,MarvelCookedGuid*);
bool marvel_stage01_logical_overlay_owns_insert(void*,const MarvelStage01RoomOwner*,const ColorOverlay*,const char*,const char*,uint64_t,bool);
bool marvel_stage01_logical_overlay_clear(void*,const MarvelStage01SourceRegistry*,uint64_t old_generation,uint64_t new_generation);
bool marvel_stage01_logical_overlay_set_scene(void*,const MarvelStage01SourceRegistry*,const ColorOverlay*,uint64_t,MarvelCookedGuid,uint64_t);
bool marvel_stage01_logical_overlay_guid_exists(void*,MarvelCookedGuid,bool*);
bool marvel_stage01_logical_overlay_owns_registered(void*,const MarvelStage01SourceRegistry*,const ColorOverlay*,uint64_t);
bool marvel_stage01_logical_overlay_read_active(void*,const MarvelStage01RoomOwner*,uint64_t,bool*);
#endif
