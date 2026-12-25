#ifndef MARVEL_STAGE01_COMMON_RUNTIME_H
#define MARVEL_STAGE01_COMMON_RUNTIME_H
#include "marvel_stage01_common_runtime_settings.h"
#include "marvel_stage01_native_body_materializer.h"
#include "marvel_stage01_live_factory.h"
#include "marvel_retained_anim_owner.h"
#include "marvel_attack_fx_runtime.h"
#include "marvel_particle_runtime_owner.h"
#include "marvel_source_collision_cache.h"

typedef struct MarvelSourceGameObjectCollisionCache MarvelSourceGameObjectCollisionCache;
typedef struct MarvelStage01CommonRuntime MarvelStage01CommonRuntime;
typedef struct MarvelStage01CommonRuntimeActor MarvelStage01CommonRuntimeActor;

/* Actual original ContextManager/Scene2d Active and local transport
 * state at this visit. Must be observed by product owner, not guessed
 * from current actor pointer or source recommendation. */
typedef struct MarvelCommonContext {
    Scene *active_scene; /* genuine null before source active Scene */
    uint64_t source_generation,room_generation;
    bool editor,network_connected,scene_is3d,scene_messages_disabled,collision_invalidation_disabled;
} MarvelCommonContext;
typedef struct MarvelCommonRuntimeOps {
    void *ctx;
    bool (*owns_global_source)(void *,MarvelCookedBytes engine,MarvelCookedBytes game,uint64_t);
    bool (*read_context)(void *,MarvelCommonContext *);
    /* Source actual class AddMessageLinks, removal of genuinely linked
     * actor/rigid body, delayed messages, or later typed message effects.
     * Common unlinked/empty initial structures below are concrete. */
    bool (*link_original_message)(void *,MarvelStage01CommonRuntimeActor *,int32_t source_message_id);
    bool (*clear_original_link)(void *,MarvelStage01CommonRuntimeActor *,SceneObject *);
    bool (*source_message_can)(void *,const MarvelStage01CommonRuntimeActor *,const Animator *,
                               const AnimSet *,uint32_t,int32_t,const char *);
    bool (*source_message_deliver)(void *,MarvelStage01CommonRuntimeActor *,const Animator *,
                                   const AnimSet *,uint32_t,int32_t,const char *);
    bool (*source_sound_qualify)(void *,const MarvelStage01CommonRuntimeActor *,const Animator *,const AnimSet *,const char *);
    bool (*source_animation_finished)(void *,MarvelStage01CommonRuntimeActor *,const Animator *);
    void (*fault)(void *,const SceneObject *,const char *);
    /* Actual product CharacterManager worker may reach exact detached
     * Character.Init while the published AttackList.Load.Init is still
     * executing independently. Only this real source scope can supply
     * published metadata and original row-local/pool visits. */
    bool (*owns_published_attack_precontext)(void*,const MarvelNativeAttackOwner*);
} MarvelCommonRuntimeOps;

typedef struct MarvelCommonRuntimeClassOps {
    void *ctx;
    /* Actual independent concrete source class factory proof, source
     * effective getters + initialized class-specific fields. Not a
     * substitute for runtime source table or native allocation checks. */
    bool (*owns_class)(void *,const MarvelStage01CommonRuntimeActor *);
    bool (*add_states)(void *,MarvelStage01CommonRuntimeActor *,unsigned *);
    bool (*run_state)(void *,MarvelStage01CommonRuntimeActor *,uint8_t,int,float);
    bool (*read_class_bool)(void *,const MarvelStage01CommonRuntimeActor *,MarvelStage01CommonBool,bool *);
    bool (*read_ko_state)(void *,const MarvelStage01CommonRuntimeActor *,uint8_t *);
    const CharacterVT *subtype_dispatch; /* actual class-specific later handlers */
    bool (*visit_component)(void *,MarvelStage01CommonRuntimeActor *,const void *,MarvelStage01CommonComponentPhase,float);
    bool (*visit_special)(void *,MarvelStage01CommonRuntimeActor *,MarvelStage01CommonVisit,float,bool);
} MarvelCommonRuntimeClassOps;

enum { MARVEL_COMMON_RUNTIME_COMPONENTS=16, MARVEL_COMMON_RUNTIME_STATUS=8 };
typedef struct MarvelCommonRuntimeShadow {
    Animator blob;
    const MarvelRetainedAnimAsset *asset;
    Vec3 object_position;
    float x,y,floor;
    int32_t type,state,clip;
    bool has_blob,initialized,force_from_pit,visible;
} MarvelCommonRuntimeShadow;
struct MarvelStage01CommonRuntimeActor {
    MarvelStage01CommonRuntime *runtime;
    MarvelStage01NativeCommonActor *common;
    Character *character;
    MarvelStage01LiveCharacter *eager;
    MarvelStage01DetachedBody *hero;
    const MarvelCommonRuntimeClassOps *class_ops;
    const MarvelRetainedAnimAsset *primary,*equipment,*shadow_asset;
    MarvelRetainedAnimView palette;
    MarvelStage01NativeCommonActorOps common_ops;
    MarvelStage01NativeAnimatedOps animated_ops;
    CharacterVT vtable;
    const void *components[MARVEL_COMMON_RUNTIME_COMPONENTS];
    size_t component_count;
    uint64_t allocation_generation,source_generation;
    FlashAnim pulse[3];
    MarvelCommonRuntimeShadow shadow,equipment_shadow;
    uint8_t status[MARVEL_COMMON_RUNTIME_STATUS];
    size_t status_count;
    size_t delayed_count,linked_body_children_count,source_message_link_visits;
    uint64_t source_shadow_posttick_visits,source_shadow_total_posttick_visits; /* lifetime counter never cleared by Reset */
    float handoff_timer,network_update_timer;
    int32_t handoff_reason;
    char flying_idle[128],render_override_key[128];
    MarvelCookedBytes render_override;
    bool source_messages_linked,registered,failed,trail_created,flash_constructed,flash_initialized,shadow_spawn_toggled;
};
struct MarvelStage01CommonRuntime {
    const MarvelCommonRuntimeOps *ops;
    MarvelAttackFXRuntime *fx;
    MarvelParticleRuntimeOwner *particles;
    MarvelRetainedAnimOwner *animations;
    const MarvelStage01RoomOwner *room;
    MarvelSourceCollisionCache *collision_cache;
    MarvelSourceGameObjectCollisionCache *gameobject_collision_cache;
    MarvelCommonRuntimeSettings settings;
    MarvelStage01CommonRuntimeActor *actors;
    size_t capacity;
    uint64_t *allocation_serial;
    bool prepared,failed,published_attack_precontext;
};

/* Exact original ParisObject/GameObject2d/Character and subtype
 * AddMessageLinks sequence. MessageSystem.Link appends each reached visit.
 * The output are source message IDs, not native stock enum aliases. */
bool marvel_stage01_common_message_links(MarvelCookedStageType source_type,bool actual_player,bool pooled,
    int32_t *ids,size_t capacity,size_t *out_count);

/* Actual original global source and retained native resource/pool owners.
 * Stable actor storage, no fixture source owner admitted by this API. */
bool marvel_stage01_common_runtime_prepare(MarvelStage01CommonRuntime *,const MarvelCommonRuntimeOps *,
    MarvelAttackFXRuntime *,MarvelParticleRuntimeOwner *,MarvelRetainedAnimOwner *,
    MarvelCookedBytes actual_engine,uint64_t actual_source_generation,MarvelStage01CommonRuntimeActor *,size_t,
    uint64_t *allocation_serial);
bool marvel_stage01_common_runtime_prepare_published(MarvelStage01CommonRuntime *,const MarvelCommonRuntimeOps *,
    MarvelAttackFXRuntime *,MarvelParticleRuntimeOwner *,MarvelRetainedAnimOwner *,
    MarvelCookedBytes,uint64_t,MarvelStage01CommonRuntimeActor *,size_t,uint64_t *);
bool marvel_stage01_common_runtime_attach_room(MarvelStage01CommonRuntime *,const MarvelStage01RoomOwner *);
bool marvel_stage01_common_runtime_attach_collision_cache(MarvelStage01CommonRuntime *,MarvelSourceCollisionCache *);
/* Separate original GameObject invalidation HashSet, actual source
 * attack cache update only at reached original attack/query boundary. */
bool marvel_stage01_common_runtime_attach_gameobject_cache(MarvelStage01CommonRuntime *,MarvelSourceGameObjectCollisionCache *);
bool marvel_stage01_common_runtime_invalidate_game_object(MarvelStage01CommonRuntime *,SceneObject *);
bool marvel_stage01_common_runtime_invalidate_body(MarvelStage01CommonRuntime *,Character *);
/* Actual physical common class source state proof for shared ordered source
 * CollisionManager cache. Composite class owner supplies Pickup/other
 * Actor2d classes separately. */
bool marvel_stage01_common_runtime_read_collision_body(void *,const MarvelSourceCollisionBodyRef *,MarvelSourceCollisionBodyState *);
bool marvel_stage01_common_runtime_cleanup_collision_body(void *,const MarvelSourceCollisionBodyRef *);
MarvelStage01CommonRuntimeActor *marvel_stage01_common_runtime_collision_actor(MarvelStage01CommonRuntime *,const MarvelSourceCollisionBodyRef *);
/* Mission.prepare_actual on the actual allocated class. Resource resolver
 * is concrete Asset retained loader, original typed source ordinal and
 * effective CharClass already qualified by real class owner. */
bool marvel_stage01_common_runtime_prepare_eager(MarvelStage01CommonRuntime *,MarvelStage01LiveCharacter *,
    const MarvelCommonRuntimeClassOps *,const MarvelStage01NativeCharClassInputs *);
bool marvel_stage01_common_runtime_attach_hero(void *,MarvelStage01DetachedBody *,
    const MarvelStage01NativeCommonActorOps **);
/* Actual subtype Component.Add call, preserving ordered original list. */
bool marvel_stage01_common_runtime_add_component(MarvelStage01CommonRuntimeActor *,const void *);
MarvelStage01CommonRuntimeActor *marvel_stage01_common_runtime_actor(MarvelStage01CommonRuntime *,const Character *);
/* Actual original Character AttackAlternateCounter / AttackStartedInAir
 * retained per physical owner. Not inferred from attack-list index/pose.
 * Actor source bind constructs default false; original Reset only clears
 * alternate counter. Later actual StartAttack must store true operand. */
/* Original Character.GetVisibilityZone = primary current frame rect
 * plus visible EQUIPMENT overlay (not ordinary Character overlay).
 * Accepted Stage01 initial Nova/Spider and 224 eager classes have no
 * equipment. Native initial scale1/rotation0 branch is exact. Source
 * unresolved visible equipment/other transform remains fail closed. */
/* Original source Character.ToggleShadow writes separate spawn-toggled
 * flag and retained primary/equipment ShadowRenderer.Visible. */
bool marvel_stage01_common_runtime_toggle_shadow(MarvelStage01CommonRuntime *,Character *,bool visible,bool source_force);
/* Original OverrideRenderPriority action sets exact source ID or clears;
 * source renderer can independently resolve override/base ID via read. */
bool marvel_stage01_common_runtime_set_render_priority(MarvelStage01CommonRuntime *,Character *,MarvelCookedBytes exact_override);
bool marvel_stage01_common_runtime_read_render_priority(MarvelStage01CommonRuntime *,const Character *,MarvelCookedBytes *,bool *overridden);
bool marvel_stage01_common_runtime_visibility(MarvelStage01CommonRuntime *,Character *,
    void *camera_owner,bool (*actual_scene_visible_rect)(void *,const Scene *,Rect,bool *));
bool marvel_stage01_common_runtime_attack_flags(MarvelStage01CommonRuntime *,const Character *,int32_t *,bool *);
bool marvel_stage01_common_runtime_retire_actor(MarvelStage01CommonRuntime *,Character *);
#endif
