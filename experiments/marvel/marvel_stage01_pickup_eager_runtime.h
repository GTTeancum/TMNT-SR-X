#ifndef MARVEL_STAGE01_PICKUP_EAGER_RUNTIME_H
#define MARVEL_STAGE01_PICKUP_EAGER_RUNTIME_H
#include "marvel_stage01_live_pickup.h"
#include "marvel_stage01_class_local_scope.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_stage01_source_players.h"
typedef struct {
    void*ctx;
    /* Real source AnimatedGameObject admission and retained resource,
     * shared owner may not substitute a Character or stock Pickup. */
    bool (*bind_animated)(void*,MarvelStage01LivePickup*);
    bool (*owns_animated)(void*,const MarvelStage01LivePickup*);
    bool (*invalidate_original_body)(void*,MarvelStage01LivePickup*);
    bool (*read_actual_empty_players)(void*,bool*);
    /* Production actual selected PlayerInfo/save source unlock check;
     * not the isolated class-empty PlayerManager rule. */
    bool (*read_actual_cube_all_unlocked)(void*,const MarvelStage01LivePickup*,bool*);
} MarvelStage01PickupEagerHooks;
typedef struct {
    MarvelStage01LivePickup*pickup;
    const MarvelStage01TypedActor*source;
    uint64_t allocation;
    MarvelSceneIdentity member;
    Rect collision_box;
    Vec3 previous,intermediate,accel_factor,max_factor,shadow_position;
    float shadow_floor;
    /* Original ShadowRenderer._shadowPosition is distinct from object
     * source pose. CLR constructor zero; actual PostTick is sole writer,
     * Reset does not clear it. Current eager scope has zero visits. */
    float shadow_render_x,shadow_render_y;
    uint64_t actual_shadow_posttick_visits;
    Animator shadow;
    const MarvelRetainedAnimAsset*shadow_asset;
    int32_t effective_shadow_type,blob_clip;
    uint8_t fsm_count,previous_state,next_state;
    bool body_constructed,body_reset,body_invalid,body_enabled,
       body_moved_by_tick,body_affected_by_passive,fall_thru,fell_thru,override_decel,
       boundary_x,boundary_y,camera_top,camera_bottom,disable_repulse_x,disable_repulse_y,
       shadow_initialized,shadow_visible,shadow_force_from_pit,
       flash_collect,flash_idle,fsm_initialized;
    float displacement_factor;
    int32_t flash_palette;
    const char*states[3];
} MarvelStage01PickupEagerEntry;
typedef struct {
    MarvelStage01ClassLocalScope*scope; /* genuine class-only scope or NULL for product */
    MarvelStage01ProductCommonOwner*common;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01RoomOwner*room;
    const MarvelStage01PickupEagerHooks*hooks;
    struct MarvelStage01CollisionDomain *collision_domain;
    MarvelStage01LivePickupOps ops;
    MarvelStage01PickupEagerEntry entries[9];
    size_t count;
    uint64_t *serial;
    bool prepared,failed;
} MarvelStage01PickupEagerRuntime;
bool marvel_stage01_pickup_eager_prepare(MarvelStage01PickupEagerRuntime*,MarvelStage01ClassLocalScope*,const MarvelStage01PickupEagerHooks*,uint64_t*);
/* Explicit actual common CollisionManager body registration before Init.
 * Existing production/source preparation remains intact. */
bool marvel_stage01_pickup_eager_bind_collision_domain(MarvelStage01PickupEagerRuntime*,struct MarvelStage01CollisionDomain*);
bool marvel_stage01_pickup_eager_set_body_enabled(void*,MarvelStage01LivePickup*,bool);
bool marvel_stage01_pickup_eager_message(void*,MarvelStage01LivePickup*,SceneObject*,int,const void*);
bool marvel_stage01_pickup_eager_prepare_product(MarvelStage01PickupEagerRuntime*,MarvelStage01ProductCommonOwner*,
    MarvelStage01SourceRegistry*,const MarvelStage01PickupEagerHooks*,uint64_t*);
#endif
