#ifndef MARVEL_ATTACK_FX_RUNTIME_H
#define MARVEL_ATTACK_FX_RUNTIME_H
#include "marvel_attack_fx_assets.h"
#include "marvel_native_attack_owner.h"
#include "marvel_stage01_native_animated_base.h"
typedef struct MarvelAttackFXRuntime MarvelAttackFXRuntime;
typedef struct MarvelAttackFXRuntimeBody {
    MarvelStage01NativeAnimatedBase base;
    MarvelStage01NativeAnimatedInput input;
    const MarvelStage01AttackFXPoolResource *resource;
    FX *fx;
    int start_clip,end_clip; /* actual original AnimationID.Source binding */
    bool source_bound;
} MarvelAttackFXRuntimeBody;

typedef struct MarvelAttackFXRuntimeMessageSystem {
    void *ctx;
    /* Original AnimationMessageSystem actual user-level service routes.
     * Service may be not yet available during detached FX.Init; a reached
     * message must fail closed rather than be reported delivered. */
    bool (*can_deliver)(void *,const FX *,const AnimSet *,uint32_t,int32_t,const char *);
    bool (*deliver)(void *,FX *,const AnimSet *,uint32_t,int32_t,const char *);
} MarvelAttackFXRuntimeMessageSystem;
struct MarvelAttackFXRuntime {
    MarvelAttackFXAssets assets;
    MarvelStage01AttackFXPoolOwner pools;
    MarvelStage01AttackFXPoolOps pool_ops;
    MarvelStage01NativeAnimatedOps animated_ops;
    MarvelNativeAttackOwnerOps attack_ops;
    MarvelNativeAttackOwner attack;
    MarvelAttackFXRuntimeBody body[MARVEL_ATTACK_FX_ASSET_COUNT][16];
    const MarvelStage01AttackFXPool *registered[MARVEL_ATTACK_FX_ASSET_COUNT];
    uint64_t registered_generation[MARVEL_ATTACK_FX_ASSET_COUNT],next_generation;
    uint8_t attack_sha[32],settings_sha[32];
    const MarvelAttackFXRuntimeMessageSystem *message_system;
    const MarvelAttackFXImmutableSourceOps *immutable_source;
    uint64_t source_generation;
    size_t registered_count,add_visits,character_add_visits;
    bool failed,prepared;
};
/* Actual global session source/native owner: full ordered AttackList and
 * same accepted GameSettings bytes, verified generated FX source/artifact
 * receipt. All source spans stay alive and immutable through owner life.
 * Receipt and source inputs are actual product-resolved, not embedded. */
bool marvel_attack_fx_runtime_prepare(MarvelAttackFXRuntime *,MarvelCookedBytes attacks,
    MarvelCookedBytes settings,MarvelCookedBytes bundle,uint64_t actual_content_generation,
    const MarvelAttackFXRuntimeMessageSystem *);
/* Optional genuine retained XISO/source ContentManager owner. Bind before
 * original Init. Old strict SHA rechecks remain if no immutable owner. */
bool marvel_attack_fx_runtime_bind_immutable_source(MarvelAttackFXRuntime*,const MarvelAttackFXImmutableSourceOps*);
bool marvel_attack_fx_runtime_load(MarvelAttackFXRuntime *,MarvelCookedBytes key,
    MarvelCookedBytes actor,MarvelCookedBytes animator);
/* Executes actual original global AttackList.Init and native FX Init
 * with all 48 distinct eager native class bodies, exact three global
 * pools and 43 ordered AddPool visits. No effect spawn/render/combat. */
bool marvel_attack_fx_runtime_init(MarvelAttackFXRuntime *);
bool marvel_attack_fx_runtime_still_live(MarvelAttackFXRuntime *);
/* Additional original Character.Init HealthRegen pool (5 persistent).
 * Calls actual identical global manager; does not alter AttackList.Init
 * visit count. Distinct ParticleFX SpawnBin uses a separate class owner. */
bool marvel_attack_fx_runtime_add_character_pool(MarvelAttackFXRuntime *,MarvelCookedBytes,int32_t,bool);
bool marvel_attack_fx_runtime_owns_character_pool(MarvelAttackFXRuntime *,MarvelCookedBytes,int32_t,bool);
const MarvelNativeAttackOwner *marvel_attack_fx_runtime_attack_owner(MarvelAttackFXRuntime *);
/* Eager pool proof does not authorize later native stock FX Reset or
 * Tick. Room source owner must use original lifecycle before attaching
 * these pools to an active scene. Release only while all detached. */
bool marvel_attack_fx_runtime_release_detached(MarvelAttackFXRuntime *);
#endif
