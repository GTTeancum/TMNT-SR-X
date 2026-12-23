#ifndef MARVEL_STAGE01_HERO_INITIAL_COMPONENTS_H
#define MARVEL_STAGE01_HERO_INITIAL_COMPONENTS_H
#include "marvel_stage01_common_runtime_settings.h"
#include "marvel_stage01_native_body_materializer.h"
#include "marvel_grab_menu_runtime.h"
/* Original Marvel ring has ten actual slots; native TMNT CombatRing
 * has seven and is NOT a substitute. This owner is stable per real hero,
 * not shared among PlayerInfo alternate slots. */
typedef struct MarvelSourceCombatRingSlot {
    int32_t id,priority,layer,action;
    bool attack_slot;
    float dir_x,distance;
    Vec3 offset,target_offset;
    Character *occupant;
} MarvelSourceCombatRingSlot;
typedef struct MarvelSourceCombatRing {
    Player *owner;
    MarvelSourceCombatRingSlot slots[10];
    Character **token_holders;
    float *cooldowns;
    int32_t attack_slot_count,token_count;
    size_t token_holder_count,cooldown_count;
    Rect combat_bounds;
    bool initialized;
} MarvelSourceCombatRing;
bool marvel_source_combat_ring_init(MarvelSourceCombatRing *,Player *,const MarvelCookedStage01Globals *,int32_t actual_difficulty);
bool marvel_source_combat_ring_reset(MarvelSourceCombatRing *,const MarvelCookedStage01Globals *,int32_t actual_difficulty);
/* Original CombatRing.Tick: cooldown list reverse RemoveAt, then
 * actual current GameCamera2d.GetScreenZone Inflate(-16,-4). Genuine
 * absent camera retains original CombatBounds unchanged. */
bool marvel_source_combat_ring_tick(MarvelSourceCombatRing *,float,bool actual_camera,Rect actual_screen_zone);
void marvel_source_combat_ring_release(MarvelSourceCombatRing *);
typedef struct MarvelStage01HeroInitialComponents {
    MarvelStage01DetachedBody *body;
    uint64_t allocation_generation;
    MarvelSourceCombatRing ring;
    FlashAnim spawn_flash,passive_flash;
    uint8_t spawn_colors[4][4];
    MarvelStage01GrabMenuLease grab;
    const MarvelGrabMenuRuntime *grab_owner;
    float update_network_frequency;
    bool initialized;
} MarvelStage01HeroInitialComponents;
/* Actual Player.Init tail after common clips and swap animators. The
 * separate source Trail.Init occurs between ring ctor and GrabReaction;
 * actual indexed/standard source shader/filter owner required. */
typedef struct MarvelHeroInitialOps {
    void *ctx;
    bool (*read_difficulty)(void *,int32_t *);
    bool (*read_editor)(void *,bool *);
    bool (*read_active_scene)(void *,Scene **);
    bool (*init_original_swap_trail)(void *,MarvelStage01DetachedBody *,bool actual_indexed_shader);
} MarvelHeroInitialOps;
typedef struct MarvelStage01HeroInitialPlan {
    const MarvelCommonRuntimeSettings *settings;
    MarvelGrabMenuRuntime *grab_menu;
    const MarvelGrabMenuSceneOps *grab_scene_ops;
    const MarvelHeroInitialOps *ops;
} MarvelStage01HeroInitialPlan;
bool marvel_stage01_hero_initial_components_init(MarvelStage01HeroInitialComponents *,MarvelStage01DetachedBody *,
    const MarvelCommonRuntimeSettings *,MarvelGrabMenuRuntime *,const MarvelGrabMenuSceneOps *,const MarvelHeroInitialOps *);
bool marvel_stage01_hero_initial_components_reset_ring(MarvelStage01HeroInitialComponents *,const MarvelCommonRuntimeSettings *,
    const MarvelHeroInitialOps *);
void marvel_stage01_hero_initial_components_release(MarvelStage01HeroInitialComponents *);
#endif
