#ifndef MARVEL_STAGE01_INSTANCED_GROUP_POOL_H
#define MARVEL_STAGE01_INSTANCED_GROUP_POOL_H
#include "marvel_stage01_live_actor_dispatch.h"
typedef struct MarvelStage01InstancedPoolOwner MarvelStage01InstancedPoolOwner;
typedef struct MarvelStage01InstancedPoolEntry MarvelStage01InstancedPoolEntry;
typedef struct MarvelStage01InstancedBody {
    MarvelStage01LiveCharacter *actor; /* independently allocated actual native class */
    MarvelStage01InstancedPoolEntry *pool;
    MarvelCookedGuid id;
    char name[64];
    uint64_t allocation_generation;
    int64_t disposed_time;
    MarvelSceneIdentity live_id;
    bool prepared,initialized,disposed_recorded,admission_registered;
} MarvelStage01InstancedBody;
typedef struct MarvelStage01InstancedPoolOps {
    void *ctx;
    /* Actual active source registry resolves a genuine placed template
     * source row; never clone a stock LvlEnemy class by its name. */
    bool (*read_active_template)(void *,const MarvelStage01RoomOwner *,MarvelCookedGuid,SceneObject **);
    bool (*new_original_guid)(void *,MarvelCookedGuid *);
    bool (*read_disposed_transition_time)(void *,const SceneObject *,int64_t *);
    /* Source original GameObjectData.Clone / SceneInstance construction
     * evidence for exact original template and physical allocation. */
    bool (*owns_clone_source)(void *,const MarvelStage01InstancedBody *,const MarvelStage01LiveCharacter *original);
    bool (*set_disposed)(void *,MarvelStage01InstancedBody *,bool);
    bool (*register_pending)(void *,MarvelStage01InstancedBody *,Scene *);
    bool (*register_spawned)(void *,MarvelStage01InstancedBody *,Scene *,MarvelSceneIdentity);
    bool (*rebind_spawned)(void *,MarvelStage01InstancedBody *,Scene *,MarvelSceneIdentity);
    bool (*unregister_spawned)(void *,MarvelStage01InstancedBody *,Scene *,MarvelSceneIdentity);
    bool (*load_and_just_spawned)(void *,MarvelStage01InstancedBody *);
    /* Actual source content-manager/pool lock/collision invalidation
     * transitions around AddPoolInternal, separate from native array. */
    bool (*begin_add_pool)(void *,const char *,bool persistent);
    bool (*finish_add_pool)(void *,const char *,const ScenePool *);
    bool (*owns_registered_pool)(void *,const char *,const ScenePool *,bool persistent);
    bool (*retire_clone)(void *,MarvelStage01InstancedBody *);
    void (*fault)(void *);
    /* Optional synchronous proof for one actual detached original
     * clone constructor + Init + disposal. Per-visit source ownership
     * remains required; this is never a persistent positive cache. */
    bool (*begin_clone_init_proof)(void*,const MarvelStage01InstancedBody*,const MarvelStage01LiveCharacter*);
    bool (*end_clone_init_proof)(void*,const MarvelStage01InstancedBody*,const MarvelStage01LiveCharacter*);
    void (*cancel_clone_init_proof)(void*);
} MarvelStage01InstancedPoolOps;
struct MarvelStage01InstancedPoolEntry {
    MarvelStage01InstancedPoolOwner *owner;
    const MarvelStage01ActorJoin *join;
    const LvlObject *row;
    MarvelStage01LiveCharacter *template_actor;
    MarvelCookedGuid template_guid;
    char key[64];
    ScenePool *native;
    MarvelStage01InstancedBody **bodies;
    SceneObject **objects;
    size_t count,capacity,max_count;
    bool open,registered;
};
struct MarvelStage01InstancedPoolOwner {
    MarvelStage01RoomOwner *room;
    MarvelStage01LiveFactoryOwner *factory;
    const MarvelStage01InstancedPoolOps *ops;
    MarvelStage01LiveCharacterPoolProof clone_proof;
    MarvelStage01InstancedPoolEntry *rows;
    size_t count,capacity,body_count;
    uint64_t *allocation_serial;
    bool prepared,failed;
    volatile uint32_t *progress;
};
typedef struct MarvelStage01BossPoolPlanRow {
    size_t source_ordinal;
    MarvelCookedGuid guid;
    size_t final_count;
} MarvelStage01BossPoolPlanRow;
/* Exact original ordered source group request/growth plan. Pure source
 * verification, no native allocations or pool registrations. */
bool marvel_stage01_boss_pool_plan(const MarvelStage01TypedCatalog *,size_t boss_ordinal,
    MarvelStage01BossPoolPlanRow out[6],size_t *total);
bool marvel_stage01_instanced_pool_prepare(MarvelStage01InstancedPoolOwner *,MarvelStage01RoomOwner *,
    MarvelStage01LiveFactoryOwner *,const MarvelStage01InstancedPoolOps *,
    MarvelStage01InstancedPoolEntry *,size_t,uint64_t *);
bool marvel_stage01_instanced_pool_add_group(MarvelStage01InstancedPoolOwner *,const MarvelStage01TypedGroup *,int);
bool marvel_stage01_instanced_pool_owns_group(const MarvelStage01InstancedPoolOwner *,const MarvelStage01TypedGroup *,int);
bool marvel_stage01_instanced_pool_guid_exists(const MarvelStage01InstancedPoolOwner *,MarvelCookedGuid,bool *);
bool marvel_stage01_instanced_pool_boss_ready(const MarvelStage01InstancedPoolOwner *,size_t boss_ordinal);
/* Real SpawnSceneInstance uses oldest DisposedTime (ties first source
 * slot), not stock first free; every actual admission gets new lifetime. */
bool marvel_stage01_instanced_pool_spawn(MarvelStage01InstancedPoolOwner *,MarvelCookedGuid,Vec3,SceneObject **);
bool marvel_stage01_instanced_pool_unspawn(MarvelStage01InstancedPoolOwner *,SceneObject *);
bool marvel_stage01_instanced_pool_owns_actor(const MarvelStage01InstancedPoolOwner *,const SceneObject *,MarvelStage01LiveCharacter **);
bool marvel_stage01_instanced_pool_dispose(MarvelStage01InstancedPoolOwner *,
    bool (*native_teardown_complete)(void *,const MarvelStage01InstancedPoolOwner *),void *);
#endif
