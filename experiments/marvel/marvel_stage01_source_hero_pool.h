#ifndef MARVEL_STAGE01_SOURCE_HERO_POOL_H
#define MARVEL_STAGE01_SOURCE_HERO_POOL_H
#include "marvel_stage01_source_hero_plan.h"
#include "marvel_original_global_pool_runtime.h"
typedef struct MarvelSourceHeroPoolSlot {
    MarvelStage01SourceHeroPlan plan;
    ScenePool pool;
    char key[256];
    size_t capacity;
    int32_t registered_max;
    uint64_t global_generation;
    bool persistent,registered,growing;
} MarvelSourceHeroPoolSlot;
typedef struct MarvelSourceHeroPoolOwner {
    MarvelSourceHeroRuntime *runtime;
    MarvelStage01BodyOwner *assets;
    MarvelSourceHeroPoolSlot *slots;size_t slot_capacity;
    MarvelStage01NativePoolProofOps proof;
    MarvelStage01NativePoolRegistry registry;
    void *thread_ctx;
    bool (*owns_source_game_thread)(void *);
    unsigned lock_depth;
    MarvelOriginalGlobalPoolRuntime *global;
    uint64_t *global_serial;
    /* Borrowed only for one synchronous actual native body publish/read;
     * no open scope across a body, frame, or source mutation. */
    const MarvelNativeBodyPoolReadBatch *publish_batch;
    const Player *publish_body;
    uint64_t publish_generation;
    const ScenePool *qualified_pool;
    ScenePool qualified_pool_shape;
    uint64_t qualified_pool_generation;
    bool prepared,failed;
    volatile uint32_t *diagnostic_stage;
    /* Actual normal worker AddPool outer scope owns original prior flags. */
    MarvelProductPoolScope *preload_source_scope;
} MarvelSourceHeroPoolOwner;
bool marvel_source_hero_pool_prepare(MarvelSourceHeroPoolOwner *,MarvelSourceHeroRuntime *,MarvelStage01BodyOwner *,
    MarvelStage01PoolTemplateRow *,size_t,MarvelStage01PoolBodyRow *,size_t,void *,bool(*)(void*));
/* Combined source room uses the SAME actual global pool dictionary as
 * FX/SceneInstance. Explicit attach before any source pool allocation. */
bool marvel_source_hero_pool_bind_global(MarvelSourceHeroPoolOwner*,MarvelOriginalGlobalPoolRuntime*,uint64_t*);
bool marvel_source_hero_pool_owns_global(void*,const ScenePool*,uint64_t);
/* Exact single-body source registry read; complete current global pool
 * and typed source lease at both boundaries, every actual body and
 * original source disposed-time/ownership callback retained. */
bool marvel_source_hero_pool_disposed_time(void*,const Player*,int64_t*);
bool marvel_source_hero_pool_owns_body(MarvelSourceHeroPoolOwner*,const MarvelStage01PlacementPool*,const Player*);
bool marvel_source_hero_pool_own_guid_exists(void*,MarvelCookedGuid,bool*);
/* Actual source CharacterManager.PreloadActors call, distinct from later missing SpawnObject pool5.
 * Original worker exact row/template and Engine.MaxPlayers owner independently authenticated. */
bool marvel_source_hero_pool_preload_character(MarvelSourceHeroPoolOwner*,uint64_t character,uint64_t template_id,
    int32_t,bool,void*,bool(*)(void*,uint64_t,uint64_t,int32_t,bool));
bool marvel_source_hero_pool_add_template(MarvelSourceHeroPoolOwner *,uint64_t character_info,uint64_t template_id);
bool marvel_source_hero_pool_max(void *,uint64_t,bool *,int32_t *);
bool marvel_source_hero_pool_count(void *,uint64_t template_id,size_t *);
bool marvel_source_hero_pool_enter(void *);
bool marvel_source_hero_pool_leave(void *);
bool marvel_source_hero_pool_grow(void *,uint64_t,int32_t,bool,bool);
#endif
