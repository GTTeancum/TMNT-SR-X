#ifndef MARVEL_STAGE01_NONCHARACTER_ANIMATED_OWNER_H
#define MARVEL_STAGE01_NONCHARACTER_ANIMATED_OWNER_H
#include "marvel_stage01_live_pickup.h"
#include "marvel_stage01_live_spawner.h"
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_source_registry.h"
/* Common actual AnimatedGameObject owner for genuine Pickup and
 * AnimatedEnemySpawner, not a stock LvlPickup/LvlSpawner adapter. */
typedef struct MarvelStage01NonCharacterAnimatedOwner MarvelStage01NonCharacterAnimatedOwner;
typedef struct MarvelStage01NonCharacterAnimatedEntry MarvelStage01NonCharacterAnimatedEntry;
typedef struct MarvelStage01NonCharacterAnimatedHooks {
    void *ctx;
    /* Actual Pickup RigidBody position/cache and prediction services;
     * callback updates actual retained p->body_position and its source
     * quadrant/cache (old position remains available at callback). */
    bool (*pickup_body_position)(void*,MarvelStage01LivePickup*,Vec3);
    bool (*pickup_reset_prediction)(void*,MarvelStage01LivePickup*);
    bool (*pickup_shadow_position)(void*,MarvelStage01LivePickup*,Vec3,float);
    /* Real parent/child source Link cleanup, if reached. */
    bool (*clear_original_link)(void*,MarvelStage01NonCharacterAnimatedEntry*,SceneObject*);
    /* Source exact derived message receiver (including overlay separately),
     * actual static SoundID catalog and reached message behavior. */
    bool (*message_can)(void*,const MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool (*message_deliver)(void*,MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,uint32_t,int32_t,const char*);
    bool (*sound_qualify)(void*,const MarvelStage01NonCharacterAnimatedEntry*,const Animator*,const AnimSet*,const char*);
    void (*fault)(void*,const SceneObject*,const char*);
} MarvelStage01NonCharacterAnimatedHooks;
struct MarvelStage01NonCharacterAnimatedEntry {
    MarvelStage01NonCharacterAnimatedOwner *owner;
    MarvelStage01LivePickup *pickup;
    MarvelStage01LiveSpawner *spawner;
    const MarvelStage01TypedActor *source;
    const MarvelStage01ActorJoin *join;
    const LvlObject *native_row;
    SceneObject *object;
    Animator *animator;
    MarvelStage01NativeAnimatedBase *base;
    MarvelStage01NativeAnimatedInput *input;
    const MarvelRetainedAnimAsset *asset;
    MarvelStage01NativeAnimatedOps ops;
    AnimMarvelMessageOps overlay;
    uint64_t generation,incarnation;
    size_t hit_count;
    int32_t source_link_type;
    float source_handoff_timer;
    MarvelCookedBytes render_priority_override;
    bool prepared,failed;
};
struct MarvelStage01NonCharacterAnimatedOwner {
    MarvelStage01ProductCommonOwner *common;
    MarvelStage01SourceRegistry *registry;
    MarvelRetainedAnimOwner *animations;
    MarvelStage01NonCharacterAnimatedEntry *entries;
    size_t capacity,count;
    uint64_t *serial;
    const MarvelStage01NonCharacterAnimatedHooks *hooks;
    bool prepared,failed;
};
bool marvel_stage01_noncharacter_animated_prepare(MarvelStage01NonCharacterAnimatedOwner*,MarvelStage01ProductCommonOwner*,
    MarvelStage01SourceRegistry*,MarvelRetainedAnimOwner*,MarvelStage01NonCharacterAnimatedEntry*,size_t,uint64_t*,const MarvelStage01NonCharacterAnimatedHooks*);
bool marvel_stage01_noncharacter_bind_pickup(MarvelStage01NonCharacterAnimatedOwner*,MarvelStage01LivePickup*);
bool marvel_stage01_noncharacter_bind_spawner(MarvelStage01NonCharacterAnimatedOwner*,MarvelStage01LiveSpawner*);
bool marvel_stage01_noncharacter_owns_pickup(const MarvelStage01NonCharacterAnimatedOwner*,const MarvelStage01LivePickup*);
bool marvel_stage01_noncharacter_owns_spawner(const MarvelStage01NonCharacterAnimatedOwner*,const MarvelStage01LiveSpawner*);
#endif
