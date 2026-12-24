#ifndef MARVEL_STAGE01_NEWSPAPER_SPAWN_OWNER_H
#define MARVEL_STAGE01_NEWSPAPER_SPAWN_OWNER_H
#include "marvel_stage01_source_registry.h"
#include "marvel_newspaper_particle_owner.h"
#include "marvel_source_identity_time.h"
#include "marvel_level01_basic_spawn_receiver.h"
/* Original source services are separately owned by the actual global pool,
 * Scene lifecycle and visibility owner; never use native stock sceneSpawnPooled. */
typedef struct {
    void *ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool (*begin_spawn_lock)(void*);
    bool (*end_spawn_lock)(void*);
    bool (*begin_pool_scope)(void*);
    bool (*end_pool_scope)(void*);
    bool (*register_persistent_pool)(void*,ScenePool*,uint64_t);
    bool (*owns_persistent_pool)(void*,const ScenePool*,uint64_t);
    bool (*link_pool_message18)(void*,Scene*,SceneObject*);
    bool (*original_particle_just_spawned)(void*,Scene*,MarvelParticleFXNative*);
} MarvelStage01NewspaperSceneOps;
typedef struct {
    MarvelCookedGuid guid;
    MarvelParticleFXNative *particle;
    MarvelSceneIdentity member_id,creator_id;
    SceneObject *creator;
    Scene *source_scene;
    uint64_t disposed_time,allocation_generation,spawn_visits,unspawn_visits;
    unsigned repeat_scene_sets;
    bool identity,has_focus,disposed_time_valid,pending,spawn_lifecycle,creator_linked,flip_set,spawn_complete;
} MarvelStage01NewspaperMember;
typedef struct {
    MarvelStage01SourceRegistry *registry;
    MarvelSourceNewGuidOwner *guid_owner;
    const MarvelStage01NewspaperSceneOps *scene_ops;
    MarvelNewspaperParticleOwner particles;
    MarvelNewspaperParticleSourceOps particle_ops;
    MarvelLevel01BasicSpawnOps spawn_ops;
    MarvelStage01NewspaperMember members[MARVEL_NEWSPAPER_POOL_SIZE];
    /* Diagnostic only: last reached source boundary; never participates in admission. */
    uint32_t last_step,last_member;
    bool prepared,failed;
} MarvelStage01NewspaperSpawnOwner;
/* Keep actual source assets and source service backing alive. This is a
 * scoped exact Newspaper source receiver, not general pool growth or Tick. */
/* Actual source physical allocation identity and original base class
 * virtual roles. ParticleFX inherits Role, RemoteRole and IsDespawning,
 * each is a literal zero getter. No substitute network role. */
bool marvel_stage01_newspaper_read_allocation(void*,const MarvelStage01NewspaperMember*,uint64_t*);
bool marvel_stage01_newspaper_read_remote_role(void*,const MarvelStage01NewspaperMember*,int32_t*,bool*);
bool marvel_stage01_newspaper_spawn_prepare(MarvelStage01NewspaperSpawnOwner*,MarvelStage01SourceRegistry*,
    MarvelSourceNewGuidOwner*,const MarvelStage01NewspaperSceneOps*,MarvelRetainedAnimOwner*,
    MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t generation,uint64_t*serial);
const MarvelLevel01BasicSpawnOps *marvel_stage01_newspaper_spawn_ops(MarvelStage01NewspaperSpawnOwner*);
#endif
