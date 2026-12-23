#ifndef MARVEL_STAGE01_LIVE_ACTOR_DISPATCH_H
#define MARVEL_STAGE01_LIVE_ACTOR_DISPATCH_H
#include "marvel_stage01_live_factory.h"
#include "marvel_stage01_live_spawner.h"
#include "marvel_stage01_live_pickup.h"
#include "marvel_particle_runtime_owner.h"
typedef enum MarvelStage01LiveFactoryClass {
    MARVEL_FACTORY_OTHER,MARVEL_FACTORY_CHARACTER,MARVEL_FACTORY_SPAWNER,
    MARVEL_FACTORY_PICKUP,MARVEL_FACTORY_PARTICLE
} MarvelStage01LiveFactoryClass;
typedef struct MarvelStage01LiveParticle {
    MarvelParticleFXNative native;
    MarvelParticleFXSource source;
    const MarvelStage01ActorJoin *join;
    const LvlObject *row;
    bool admitted;
} MarvelStage01LiveParticle;
typedef struct MarvelStage01LiveFactorySlot {
    MarvelStage01LiveFactoryClass cls;
    size_t index;
    SceneObject *actor;
    bool source_init;
} MarvelStage01LiveFactorySlot;
typedef struct MarvelStage01LiveFactoryOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01LiveFactorySlot *slots;
    MarvelStage01LiveCharacter *characters;
    MarvelStage01LiveSpawner *spawners;
    MarvelStage01LivePickup *pickups;
    MarvelStage01LiveParticle *particles;
    size_t slot_count,character_count,spawner_count,pickup_count,particle_count;
    const MarvelStage01LiveCharacterOps *character_ops;
    const MarvelStage01LiveSpawnerOps *spawner_ops;
    const MarvelStage01LivePickupOps *pickup_ops;
    MarvelParticleRuntimeOwner *particle_owner;
    uint64_t source_generation,source_owner;
    bool configured,failed;
} MarvelStage01LiveFactoryOwner;
/* Configure from actual prepared immutable metadata source plan (not the
 * native Scene's current object count). Allocations retained through actual
 * sceneFree/levelFree. No Init, no mount, no source ownership invented. */
bool marvel_stage01_live_factory_configure(MarvelStage01LiveFactoryOwner *,MarvelStage01RoomOwner *,
    uint64_t,uint64_t,const MarvelStage01LiveCharacterOps *,const MarvelStage01LiveSpawnerOps *,
    const MarvelStage01LivePickupOps *,MarvelParticleRuntimeOwner *);
bool marvel_stage01_live_factory_construct(void *,MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const MarvelStage01TypedActor *,const LvlObject *,SceneObject **);
bool marvel_stage01_live_factory_qualify(void *,const MarvelStage01RoomOwner *,
    const MarvelStage01ActorJoin *,const MarvelStage01TypedActor *,const SceneObject *);
/* Source ParticleFX callback, compare the exact retained bounded typed row
 * plus independently accepted source generation/owner identity. */
bool marvel_stage01_live_factory_owns_particle_source(const void *,const MarvelParticleFXSource *);
/* Invoke at the actual GameObjectLayer.Init source visit with current
 * native member identity, not a bulk arbitrary factory-phase Init. */
bool marvel_stage01_live_factory_init_actor(MarvelStage01LiveFactoryOwner *,MarvelSceneIdentity);
bool marvel_stage01_live_factory_ready(const MarvelStage01LiveFactoryOwner *);
bool marvel_stage01_live_factory_setup_enemy_spawner(MarvelStage01LiveFactoryOwner *,MarvelStage01LiveCharacter *);
bool marvel_stage01_live_factory_move_pickup(MarvelStage01LiveFactoryOwner *,SceneObject *,float);
bool marvel_stage01_live_factory_dispose(MarvelStage01LiveFactoryOwner *,
    bool (*owns_completed_native_teardown)(void *,const MarvelStage01LiveFactoryOwner *),void *);
#endif
