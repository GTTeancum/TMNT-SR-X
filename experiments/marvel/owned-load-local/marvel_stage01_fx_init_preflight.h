#ifndef MARVEL_STAGE01_FX_INIT_PREFLIGHT_H
#define MARVEL_STAGE01_FX_INIT_PREFLIGHT_H
#include "marvel_stage01_attack_preflight.h"
#include "marvel_attack_fx_runtime.h"

typedef struct {
    MarvelAttackFXRuntime *runtime;
    MarvelCookedBytes receipt,actor[4],animator[4];
#ifdef MARVEL_IMMUTABLE_ORIGINAL_FX_SOURCE_BUILD
    const MarvelStage01SourceAdmission *source_authority;
    MarvelCookedBytes actual_attack_source,actual_settings_source;
    MarvelAttackFXImmutableSourceOps immutable_ops;
#endif
    uint8_t actor_storage[4][8192],animator_storage[4][8192];
    uint32_t step,loaded_resources,registered_pools,add_visits,detached_bodies;
    uint64_t source_generation;
    bool init_live;
#ifdef MARVEL_CHARACTER_FX_GATE_BUILD
    uint32_t character_step,character_registered,character_bodies,character_add_visits;
    bool character_pool_live;
#endif
} MarvelStage01FXInitPreflight;

/* Actual eager original AttackList.Init and global FX class/animator
 * pools. Reuse already accepted original source bytes, retire only the
 * earlier uninitialized identity projection. No Scene or FX Reset/tick. */
bool marvel_stage01_fx_init_preflight(MarvelStage01FXInitPreflight *,
    MarvelStage01AttackPreflight *,const MarvelStage01SourceAdmission *,
    uint64_t *source_serial,uint8_t *stream,size_t stream_capacity,char *path,size_t path_capacity);
#endif
