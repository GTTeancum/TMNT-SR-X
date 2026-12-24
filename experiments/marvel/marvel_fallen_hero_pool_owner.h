#ifndef MARVEL_FALLEN_HERO_POOL_OWNER_H
#define MARVEL_FALLEN_HERO_POOL_OWNER_H
#include "marvel_stage01_native_animated_base.h"
#include "cooked_stage01_roles.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_original_global_pool_runtime.h"
#include "marvel_source_identity_time.h"
#include "physics.h"
enum {MARVEL_FALLEN_HERO_POOL_SIZE=4};
/* Actual process global source context. No diagnostic class promotion.
 * GameInfoPreloadable source request must run in actual current content
 * scope with original DisableInvalidate and no active Scene. */
typedef struct MarvelFallenHeroContext {
    const Scene *active_scene;
    uint64_t global_generation;
    bool editor,network_connected,use_global_content,disable_invalidate;
} MarvelFallenHeroContext;
typedef struct MarvelFallenHeroPoolSourceOps {
    void *ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool (*read_context)(void*,MarvelFallenHeroContext*);
    /* Original AddPoolInternal poolStack and source content/invalidation
     * scope. Called inside actual dictionary lock, once before allocation
     * and once after real dictionary publication; no fake successful scope. */
    bool (*begin_add_scope)(void*,const char*,bool persistent);
    bool (*end_add_scope)(void*,const char*);
    /* Actual source ParisObject.UnlinkAllMessages, with exact actual
     * native FallenHero allocation identity. Original ctor and final
     * Disposed(true) both reach this visit, even for no linked receiver. */
    bool (*unlink_original)(void*,SceneObject*,uint64_t);
    bool (*new_original_guid)(void*,MarvelCookedGuid*); /* actual process identity owner, ctor before typed overwrite */
    void (*fault)(void*,const char*);
} MarvelFallenHeroPoolSourceOps;
typedef struct MarvelFallenHeroInput {
    MarvelCookedBytes source,animator_key;
    MarvelCookedObjectPrefix prefix;
    MarvelCookedRoleField fields[11];
    size_t field_count;
    Rect collision_box;
    int32_t camera_x,camera_y,orientation,shader_palette,audibility[4];
    uint8_t rgba[4];
    bool enable_messages,face_right,reenable_messages,accepted;
} MarvelFallenHeroInput;
typedef struct MarvelFallenHeroRigidBody {
    const SceneObject *owner; /* actual native non-Character physical actor */
    BodyBox box;
    Vec3 position,previous,intermediate,speed,accel,max_speed,correction,camera_correction,link_displacement;
    Vec3 accel_factor,max_factor,previous_gravity_accel_factor,previous_gravity_max_factor;
    int32_t camera_x,camera_y;
    uint16_t collision_type,collision_mask,playfield_type,collide_with_tiles;
    float displacement_factor;
    size_t linked_children;
    const void *link_parent,*pushed_against;
    bool constructed,reset,enabled,invalid_quadrant,moved_by_tick,affected_by_passive,
         can_go_up_through_fallthrough,boundary_x,boundary_y,camera_top,camera_bottom,
         extend_x,extend_y,displacement_enabled,network_prediction,fall_thru,fell_thru;
} MarvelFallenHeroRigidBody;
typedef struct MarvelFallenHeroPoolOwner MarvelFallenHeroPoolOwner;
typedef struct MarvelFallenHeroBody {
    SceneObject obj;
    Animator anim;
    MarvelStage01NativeAnimatedBase animated;
    MarvelStage01NativeAnimatedInput input;
    MarvelRetainedAnimView view;
    MarvelFallenHeroRigidBody rigid;
    MarvelFallenHeroPoolOwner *owner;
    MarvelCookedGuid guid,ctor_guid;
    uint64_t allocation;
    int64_t ctor_disposed_time,ctor_set_disposed_time,disposed_time;
    int32_t shader_palette;
    uint8_t fsm_current,fsm_next,fsm_previous;
    size_t fsm_states,unlink_visits;
    bool fsm_constructed,fsm_initialized,fsm_has_changed,original_init,allocated,retirement_observed,failed;
    char name[64];
} MarvelFallenHeroBody;
struct MarvelFallenHeroPoolOwner {
    MarvelFallenHeroInput source;
    const MarvelFallenHeroPoolSourceOps *ops;
    MarvelRetainedAnimOwner *animations;
    const MarvelRetainedAnimAsset *asset;
    MarvelOriginalGlobalPoolRuntime *global;
    MarvelStage01NativeAnimatedOps animated_ops;
    MarvelFallenHeroBody bodies[MARVEL_FALLEN_HERO_POOL_SIZE];
    SceneObject *members[MARVEL_FALLEN_HERO_POOL_SIZE];
    ScenePool pool;
    uint64_t source_generation,*serial,pool_generation;
    size_t count,actual_init_count,actual_disposed_count;
    bool prepared,scope_active,registering,registered,failed;
};
bool marvel_fallen_hero_input_read(MarvelCookedBytes,MarvelFallenHeroInput*);
bool marvel_fallen_hero_pool_prepare(MarvelFallenHeroPoolOwner*,MarvelOriginalGlobalPoolRuntime*,MarvelRetainedAnimOwner*,
    MarvelCookedBytes original_actor,uint64_t original_generation,const MarvelFallenHeroPoolSourceOps*,uint64_t*serial);
/* Exact actual GameInfoPreloadable request only FX\\FallenHero,4,true. */
bool marvel_fallen_hero_pool_add_original(MarvelFallenHeroPoolOwner*,const char*,int32_t,bool);
/* Nonrecursive actual physical per-member class proof for global owner's
 * owns_other_source_pool aggregator. No fake Scene/native Character. */
bool marvel_fallen_hero_pool_owns_class(void*,const ScenePool*,uint64_t);
bool marvel_fallen_hero_pool_guid_exists(void*,MarvelCookedGuid,bool*);
#endif
