#ifndef MARVEL_STAGE01_SPAWNER_EAGER_RUNTIME_H
#define MARVEL_STAGE01_SPAWNER_EAGER_RUNTIME_H
#include "marvel_stage01_live_spawner.h"
#include "marvel_stage01_class_local_scope.h"
#include "marvel_retained_anim_owner.h"
typedef struct {
    void*ctx;
    bool (*bind_animated)(void*,MarvelStage01LiveSpawner*);
    bool (*owns_animated)(void*,const MarvelStage01LiveSpawner*);
} MarvelStage01SpawnerEagerHooks;
typedef struct {
    MarvelStage01LiveSpawner*spawner;
    const MarvelStage01TypedActor*source;
    uint64_t allocation;
    MarvelSceneIdentity member;
    const MarvelRetainedAnimAsset*primary;
    MarvelRetainedAnimView overlay_view;
    int32_t overlay_source_palette;
    const char*states[4];
    uint8_t state_count;
    bool overlay_initialized,fsm_initialized;
} MarvelStage01SpawnerEagerEntry;
typedef struct {
    MarvelStage01ClassLocalScope*scope; /* genuine class-only scope or NULL for product */
    MarvelStage01RoomOwner*room;
    MarvelStage01SourceRegistry*registry;
    MarvelStage01ProductCommonOwner*common;
    const MarvelStage01SpawnerEagerHooks*hooks;
    MarvelStage01LiveSpawnerOps ops;
    MarvelStage01SpawnerEagerEntry entries[11];
    size_t count;
    uint64_t*serial;
    bool prepared,failed;
} MarvelStage01SpawnerEagerRuntime;
bool marvel_stage01_spawner_eager_prepare(MarvelStage01SpawnerEagerRuntime*,MarvelStage01ClassLocalScope*,const MarvelStage01SpawnerEagerHooks*,uint64_t*);
bool marvel_stage01_spawner_eager_prepare_product(MarvelStage01SpawnerEagerRuntime*,MarvelStage01ProductCommonOwner*,
    MarvelStage01SourceRegistry*,const MarvelStage01SpawnerEagerHooks*,uint64_t*);
#endif
