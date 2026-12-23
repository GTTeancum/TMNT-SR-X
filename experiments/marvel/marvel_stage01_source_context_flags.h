#ifndef MARVEL_STAGE01_SOURCE_CONTEXT_FLAGS_H
#define MARVEL_STAGE01_SOURCE_CONTEXT_FLAGS_H
#include "marvel_stage01_product_common_owner.h"
#include "marvel_stage01_live_subtype.h"
/* Actual original GameInfo singleton/CustomGameConfig active profile owner
 * for real product source context. Scoped CLASS_PROOF has separately
 * authenticated initial ctor GameInfo mode0, not a selected Story session. */
typedef struct MarvelSourceClassContextOps {
    void *ctx;
    bool (*read_game_mode)(void *,uint64_t source_generation,int32_t *actual_mode);
    bool (*read_active_custom_profile)(void *,uint64_t source_generation,int32_t source_flag,bool *);
    /* Only if a physical native AutoScrollController is actually visited.
     * Authenticate same source class and current original Scene owner. */
    bool (*owns_autoscroll)(void *,const Scene *,const SceneObject *);
} MarvelSourceClassContextOps;
typedef struct MarvelSourceClassContext {
    MarvelStage01ProductCommonOwner *product;
    const MarvelSourceClassContextOps *ops;
    uint64_t source_generation;
    int32_t double_hp_multiplier;
    bool prepared;
} MarvelSourceClassContext;
bool marvel_source_class_context_prepare(MarvelSourceClassContext *,MarvelStage01ProductCommonOwner *,
    const MarvelSourceClassContextOps *);
/* Original CustomGameConfig.IsActive returns false immediately unless
 * actual GameInfo.GameMode == 1. A genuine scoped new GameInfo ctor uses
 * CLR default mode0; never read a guessed custom/Story profile. */
bool marvel_source_class_context_custom_active(MarvelSourceClassContext *,int32_t,bool *);
bool marvel_source_class_read_tougher_enemies(void *,const MarvelStage01SubtypeActor *,bool *,int *);
bool marvel_source_class_read_enemy_passive_speed(void *,const MarvelStage01SubtypeActor *,bool *);
bool marvel_source_class_read_autoscroll_level(void *,const MarvelStage01SubtypeActor *,bool *);
#endif
