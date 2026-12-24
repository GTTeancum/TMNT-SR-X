#ifndef MARVEL_STAGE01_INSTANCED_POOL_REGISTRY_BRIDGE_H
#define MARVEL_STAGE01_INSTANCED_POOL_REGISTRY_BRIDGE_H
#include "marvel_stage01_source_registry.h"
#include "marvel_source_identity_time.h"
typedef struct MarvelStage01InstancedPoolServices {
    void *ctx;
    bool (*external_guid_exists)(void *,MarvelCookedGuid,bool *);
    bool (*begin_source_add_pool)(void *,const char *,bool);
    bool (*finish_source_add_pool)(void *,const char *,const ScenePool *);
    bool (*owns_source_pool)(void *,const char *,const ScenePool *,bool);
    bool (*load_and_just_spawned)(void *,MarvelStage01InstancedBody *);
    bool (*retire_source_clone)(void *,MarvelStage01InstancedBody *);
    void (*fault)(void *);
} MarvelStage01InstancedPoolServices;
typedef struct MarvelStage01CloneInitProof {
    const MarvelStage01InstancedBody *body;
    const MarvelStage01LiveCharacter *source;
    const MarvelStage01SourceRegistryRow *source_row;
    const SceneNativeMembership *membership;
    const Scene *scene;
    uint64_t registry_generation,native_serial,incarnation,allocation;
    MarvelSceneIdentity source_member;
    size_t registry_count,native_index,native_count;
    bool active,fast;
} MarvelStage01CloneInitProof;
typedef struct MarvelStage01InstancedPoolRegistryBridge {
    MarvelStage01SourceRegistry *registry;
    MarvelStage01InstancedPoolOwner *pools;
    const MarvelStage01InstancedPoolServices *services;
    MarvelSourceNewGuidOwner guids;
    MarvelStage01InstancedPoolOps ops;
    MarvelStage01CloneInitProof clone_init;
    bool configured,failed;
} MarvelStage01InstancedPoolRegistryBridge;
bool marvel_stage01_instanced_pool_registry_bridge_prepare(MarvelStage01InstancedPoolRegistryBridge *,
    MarvelStage01SourceRegistry *,MarvelStage01InstancedPoolOwner *,const MarvelStage01InstancedPoolServices *,
    uint64_t source_session,uint64_t *durable_guid_serial);
#endif
