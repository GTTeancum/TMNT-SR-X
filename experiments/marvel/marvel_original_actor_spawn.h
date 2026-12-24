#ifndef MARVEL_ORIGINAL_ACTOR_SPAWN_H
#define MARVEL_ORIGINAL_ACTOR_SPAWN_H
#include "marvel_stage01_class_local_scope.h"
#include "marvel_stage01_live_pickup.h"
#include "marvel_typed_animation_messages.h"
/* Actual reached source Spawn branch, current physical originating
 * authored Character or Pickup. The first room's source Breakable/
 * CosmicCubeBreakable/Pickup are deliberately not treated as BasicAnim. */
typedef struct MarvelOriginalActorSpawnSubject {
    const MarvelStage01ClassLocalScope *scope; /* explicit class diagnostic only */
    const MarvelStage01RoomOwner *room;
    const MarvelStage01SourceRegistry *registry;
    MarvelStage01ProductCommonOwner *common;
    SceneObject *creator;
    const MarvelStage01NativeAnimatedBase *animated;
    const MarvelStage01TypedActor *source;
    MarvelSceneIdentity member;
    uint64_t allocation,native_source_generation,source_generation; /* row vs shared global source lease */
} MarvelOriginalActorSpawnSubject;
typedef struct MarvelOriginalActorSpawnRequest {
    Scene *scene;
    SceneObject *creator;
    const Animator *animator;
    const AnimSet *origin;
    const MarvelStage01TypedActor *source;
    MarvelSceneIdentity creator_member;
    uint64_t creator_allocation,creator_native_source_generation,source_generation; /* distinct actual room actor and global resource owners */
    uint32_t current_frame;
    MarvelAnimationText path,animation,requested_anchor;
    Vec3 offset,position;
    MarvelSpawnFlip flip_setting;
    int32_t link_type;
    bool linked,flipped,used_anchor;
    bool send_network,reliable,persistent;
    int32_t player_partition;
} MarvelOriginalActorSpawnRequest;
typedef struct MarvelOriginalActorSpawnOps {
    void *ctx;
    /* Requalify exact live typed owner and native source origin; actual
     * registry/source ownership also checked independently by this bridge. */
    bool (*owns_subject)(void*,const MarvelOriginalActorSpawnSubject*,const Animator*,const AnimSet*);
    bool (*qualify_source_pool)(void*,const MarvelOriginalActorSpawnSubject*,MarvelAnimationText original_path);
    bool (*spawn_actual)(void*,const MarvelOriginalActorSpawnRequest*,SceneObject**);
    bool (*owns_spawned)(void*,const MarvelOriginalActorSpawnRequest*,const SceneObject*);
    bool (*set_creator)(void*,const MarvelOriginalActorSpawnRequest*,SceneObject*);
    bool (*is_animated)(void*,const SceneObject*,bool*);
    bool (*set_animation)(void*,SceneObject*,MarvelAnimationText);
    /* Call real source virtual link type, attachment offset, and Link
     * setters in their original sequence. Do not use a stock link alias. */
    bool (*set_link_type)(void*,SceneObject*,int);
    bool (*set_link_offset)(void*,SceneObject*,Vec3);
    bool (*set_link)(void*,SceneObject*,SceneObject*);
    bool (*set_flip)(void*,SceneObject*,bool);
    bool (*on_spawned)(void*,const MarvelOriginalActorSpawnRequest*,SceneObject*);
} MarvelOriginalActorSpawnOps;
/* Optional exact reached predicate diagnostic; same source guards. */
bool marvel_original_actor_spawn_character_subject_observed(const MarvelStage01ClassLocalScope*,const MarvelStage01CommonRuntimeActor*,MarvelOriginalActorSpawnSubject*,volatile uint32_t*progress);
bool marvel_original_actor_spawn_character_subject(const MarvelStage01ClassLocalScope*,const MarvelStage01CommonRuntimeActor*,MarvelOriginalActorSpawnSubject*);
bool marvel_original_actor_spawn_pickup_subject(const MarvelStage01ClassLocalScope*,const MarvelStage01LivePickup*,uint64_t actual_allocation,MarvelOriginalActorSpawnSubject*);
/* Actual normal product owner, no class proof or virtual scope stand-in. */
bool marvel_original_actor_spawn_character_subject_product(MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,const MarvelStage01CommonRuntimeActor*,MarvelOriginalActorSpawnSubject*);
bool marvel_original_actor_spawn_pickup_subject_product(MarvelStage01RoomOwner*,MarvelStage01SourceRegistry*,MarvelStage01ProductCommonOwner*,const MarvelStage01LivePickup*,uint64_t,MarvelOriginalActorSpawnSubject*);
bool marvel_original_actor_spawn_qualify(const MarvelOriginalActorSpawnOps*,const MarvelOriginalActorSpawnSubject*,
    const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
bool marvel_original_actor_spawn_project(const MarvelOriginalActorSpawnOps*,const MarvelOriginalActorSpawnSubject*,
    const Animator*,const AnimSet*,uint32_t,int32_t,const char*,MarvelOriginalActorSpawnRequest*);
bool marvel_original_actor_spawn_deliver(const MarvelOriginalActorSpawnOps*,const MarvelOriginalActorSpawnSubject*,
    const Animator*,const AnimSet*,uint32_t,int32_t,const char*,SceneObject**);
#endif
