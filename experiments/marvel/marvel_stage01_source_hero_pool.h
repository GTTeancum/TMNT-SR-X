#ifndef MARVEL_STAGE01_SOURCE_HERO_POOL_H
#define MARVEL_STAGE01_SOURCE_HERO_POOL_H
#include "marvel_stage01_source_hero_plan.h"
typedef struct MarvelSourceHeroPoolSlot {
    MarvelStage01SourceHeroPlan plan;
    ScenePool pool;
    char key[256];
    size_t capacity;
    int32_t registered_max;
    bool persistent,registered;
} MarvelSourceHeroPoolSlot;
typedef struct MarvelSourceHeroPoolOwner {
    MarvelSourceHeroRuntime *runtime;
    MarvelStage01BodyOwner *assets;
    MarvelSourceHeroPoolSlot slots[2];
    MarvelStage01NativePoolProofOps proof;
    MarvelStage01NativePoolRegistry registry;
    void *thread_ctx;
    bool (*owns_source_game_thread)(void *);
    unsigned lock_depth;
    bool prepared,failed;
    volatile uint32_t *diagnostic_stage;
} MarvelSourceHeroPoolOwner;
bool marvel_source_hero_pool_prepare(MarvelSourceHeroPoolOwner *,MarvelSourceHeroRuntime *,MarvelStage01BodyOwner *,
    MarvelStage01PoolTemplateRow *,size_t,MarvelStage01PoolBodyRow *,size_t,void *,bool(*)(void*));
bool marvel_source_hero_pool_add_template(MarvelSourceHeroPoolOwner *,uint64_t character_info,uint64_t template_id);
bool marvel_source_hero_pool_max(void *,uint64_t,bool *,int32_t *);
bool marvel_source_hero_pool_count(void *,uint64_t template_id,size_t *);
bool marvel_source_hero_pool_enter(void *);
bool marvel_source_hero_pool_leave(void *);
bool marvel_source_hero_pool_grow(void *,uint64_t,int32_t,bool,bool);
#endif
