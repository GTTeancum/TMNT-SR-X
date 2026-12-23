#ifndef MARVEL_STAGE01_SOURCE_REGISTRY_H
#define MARVEL_STAGE01_SOURCE_REGISTRY_H
#include "marvel_stage01_instanced_group_pool.h"
typedef struct MarvelStage01SourceRegistryRow {
    MarvelCookedGuid id;
    const MarvelStage01TypedActor *source; /* immutable placed row or clone template */
    const LvlObject *native_row;
    SceneObject *body;
    MarvelSceneIdentity member_id;
    uint64_t registration_generation;
    const void *external_owner;
    bool (*owns_external)(const void *,const SceneObject *,MarvelCookedGuid,MarvelSceneIdentity);
    bool (*owns_pending)(const void *,const SceneObject *,MarvelCookedGuid);
    bool texture,pooled,external,pending;
} MarvelStage01SourceRegistryRow;
typedef struct MarvelStage01SourceRegistry {
    MarvelStage01RoomOwner *room;
    MarvelStage01SourceRegistryRow *rows;
    size_t capacity,count;
    uint64_t *serial,generation;
    bool prepared,failed;
    /* Exact actual Stage source texture owner, no synthetic SceneObject. */
    void *texture_ctx;
    bool (*owns_static_texture)(void *,const MarvelStage01RoomOwner *,size_t,const MarvelStage01TypedActor *);
} MarvelStage01SourceRegistry;
bool marvel_stage01_source_registry_prepare(MarvelStage01SourceRegistry *,MarvelStage01RoomOwner *,
    MarvelStage01SourceRegistryRow *,size_t,uint64_t *,void *,
    bool (*owns_static_texture)(void *,const MarvelStage01RoomOwner *,size_t,const MarvelStage01TypedActor *));
/* Original Scene2d.Init/Reset.ClearAll then GameObject2d.set_Scene on each
 * accepted authored row. Only first-room source reset before runtime births. */
bool marvel_stage01_source_registry_rebuild_authored(MarvelStage01SourceRegistry *);
bool marvel_stage01_source_registry_read(const MarvelStage01SourceRegistry *,MarvelCookedGuid,SceneObject **);
bool marvel_stage01_source_registry_find_body(const MarvelStage01SourceRegistry *,const SceneObject *,
    const MarvelStage01SourceRegistryRow **);
bool marvel_stage01_source_registry_register_clone(MarvelStage01SourceRegistry *,MarvelStage01InstancedBody *,Scene *,MarvelSceneIdentity);
bool marvel_stage01_source_registry_unregister_clone(MarvelStage01SourceRegistry *,MarvelStage01InstancedBody *,Scene *,MarvelSceneIdentity);
bool marvel_stage01_source_registry_owns_clone_source(const MarvelStage01SourceRegistry *,
    const MarvelStage01InstancedBody *,const MarvelStage01LiveCharacter *);
/* Genuine separately owned selected Hero/other dynamic native body.
 * Existing source registry lookup and current native incarnation still
 * required; no fabricated identity or generic proxy. */
/* Original first set_Scene occurs before physical append. This is an
 * authenticated synchronous registry identity, NOT a native member ID. */
bool marvel_stage01_source_registry_register_external_pending(MarvelStage01SourceRegistry *,MarvelCookedGuid,SceneObject *,
    const void *,bool (*owns_pending)(const void *,const SceneObject *,MarvelCookedGuid));
bool marvel_stage01_source_registry_unregister_external_pending(MarvelStage01SourceRegistry *,MarvelCookedGuid,SceneObject *);
bool marvel_stage01_source_registry_resolve_pending(const MarvelStage01SourceRegistry *,MarvelCookedGuid,const void *,SceneObject **);
bool marvel_stage01_source_registry_register_external(MarvelStage01SourceRegistry *,MarvelCookedGuid,SceneObject *,
    MarvelSceneIdentity,const void *,bool(*)(const void *,const SceneObject *,MarvelCookedGuid,MarvelSceneIdentity));
bool marvel_stage01_source_registry_unregister_external(MarvelStage01SourceRegistry *,MarvelCookedGuid,SceneObject *,MarvelSceneIdentity);
bool marvel_stage01_source_registry_guid_exists(const MarvelStage01SourceRegistry *,MarvelCookedGuid,bool *);
bool marvel_stage01_source_registry_ready(const MarvelStage01SourceRegistry *);
#endif
