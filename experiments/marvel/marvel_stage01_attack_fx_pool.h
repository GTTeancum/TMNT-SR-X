#ifndef MARVEL_STAGE01_ATTACK_FX_POOL_H
#define MARVEL_STAGE01_ATTACK_FX_POOL_H
#include "marvel_stage01_attack_fx_input.h"
#include "marvel_native_anim_backing.h"
#include "fx.h"

typedef struct MarvelStage01AttackFXPoolResource {
    const MarvelStage01AttackFXInput *input;
    const AnimSet *native_anim;
    const char *actual_native_key;
    const MarvelNativeAnimBackingExpected *expected_backing;
    size_t actual_blob_bytes;
    uint64_t source_owner,resource,retained_lease,parse_generation;
} MarvelStage01AttackFXPoolResource;
typedef struct MarvelStage01AttackFXPool {
    MarvelStage01AttackFXPoolResource resource;
    LvlFX data;
    LvlObject *objects;
    FX *bodies;
    SceneObject **members;
    ScenePool native_pool;
    char key[64];
    uint64_t pool_generation;
    int32_t allocated_count;
    bool persistent;
} MarvelStage01AttackFXPool;
typedef struct MarvelStage01AttackFXPoolOps {
    void *ctx;
    bool (*read_actual_resource)(void *,MarvelCookedBytes actor_key,MarvelStage01AttackFXPoolResource *);
    bool (*owns_current_resource)(void *,const MarvelStage01AttackFXPoolResource *);
    /* FX.Init original source IDs and AnimatedGameObject lifecycle,
     * actual v4 event/audio and authored orientation/color/audibility;
     * complete detached class Init, no eager Reset/animation play. */
    bool (*complete_original_fx_init)(void *,const MarvelStage01AttackFXPoolResource *,FX *);
    /* Real independent global pool manager registration; must be atomic
     * if false, and retain actual members/allocations if true. */
    bool (*register_global_pool)(void *,const MarvelStage01AttackFXPool *,uint64_t *generation);
    bool (*owns_registered_pool)(void *,const MarvelStage01AttackFXPool *);
    bool (*confirmed_unregistered_pool)(void *,const MarvelStage01AttackFXPool *);
} MarvelStage01AttackFXPoolOps;
typedef struct MarvelStage01AttackFXPoolOwner {
    const MarvelStage01AttackFXPoolOps *ops;
    MarvelStage01AttackFXPool pools[4];size_t count;
} MarvelStage01AttackFXPoolOwner;
/* Adapter for the actual AttackList.Init source AddPool path. Source
 * evidence #12987: existing same key count>=requested returns without
 * duplicate; original initial allocation creates 16 pooled disposed,
 * inactive named bodies and registers once. No fake owner. */
bool marvel_stage01_attack_fx_pool_add(MarvelStage01AttackFXPoolOwner *,
    MarvelCookedBytes key,int32_t size,bool persistent);
bool marvel_stage01_attack_fx_pool_owns(MarvelStage01AttackFXPoolOwner *,
    MarvelCookedBytes key,int32_t size,bool persistent);
/* Actual global owner must unregister before free; no Scene ownership
 * assumption. Never dispose a still-registered pool through this helper. */
bool marvel_stage01_attack_fx_pool_release_unregistered(MarvelStage01AttackFXPoolOwner *);
#endif
