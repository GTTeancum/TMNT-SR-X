#ifndef MARVEL_PRODUCT_PRELOAD_ASSEMBLY_H
#define MARVEL_PRODUCT_PRELOAD_ASSEMBLY_H
#include "marvel_product_character_worker_service.h"
#include "marvel_product_attack_load_owner.h"
#include "marvel_product_attack_allocation_flags.h"
#include "marvel_product_boot_overlays.h"
#include "marvel_original_product_audio_app.h"
/* Actual normal startup composition. Root's same original ctor objects
 * are borrowed; neither a diagnostic source worker nor another singleton
 * is created. This reservation executes after Paris ctor, before StartInit. */
typedef struct MarvelProductPreloadAssembly MarvelProductPreloadAssembly;
typedef struct MarvelProductPreloadAssemblyOps {
 void *ctx;
 const MarvelProductBootWorkerOwnerOps *workers;
 const MarvelProductCharacterWorkerExternal *characters;
 const MarvelAttackFXRuntimeMessageSystem *fx_messages;
 const MarvelFallenHeroPoolSourceOps *fallen_source;
 const MarvelLooseParticleIdentityOps *hit_identity;
 bool (*unlink_fx_global_messages)(void*,const MarvelAttackFXRuntime*,const MarvelStage01AttackFXPoolResource*,FX*,uint64_t,bool ctor);
 bool (*owns_admitted_hit)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 bool (*read_spawn_published)(void*,bool*);
 bool (*owns_reflection_manifest)(void*,MarvelCookedBytes,uint64_t);
 /* Legitimate reached global source route after actual process handoff. */
 bool (*owns_other_pool)(void*,const ScenePool*,uint64_t);
} MarvelProductPreloadAssemblyOps;
typedef struct MarvelProductPreloadAssembly {
 const MarvelProductPreloadAssemblyOps *source;
 MarvelProductGlobalServices *globals;
 MarvelProductBootWorkerOwner *workers;
 MarvelProductPreloadLeaves *leaves;
 MarvelProductContextState *context;
 MarvelProductAttackLoadOwner *attack;
 MarvelNativeSpawnSequenceOwner *spawn;
 MarvelOriginalProductAudioApp *audio;
 MarvelProductCharacterWorkerService characters;
 MarvelOriginalGlobalPoolRuntime global;
 MarvelProductPoolLock lock;
 MarvelProductCollisionFlagOwner collision;
 MarvelAttackFXRuntime ordinary;
 MarvelGameInfoHitOwner hits;
 MarvelFallenHeroPoolOwner fallen;
 MarvelProductAttackAllocationFlags attack_flags;
 MarvelProductAttackAllocationOps attack_flags_ops;
 MarvelAttackFXRuntimeGlobalPools fx_pools;
 MarvelAttackFXImmutableSourceOps immutable;
 MarvelAttackFXReachedSourceLoader fx_loader;
 MarvelAttackFXRuntimeIdentityOps fx_identity;
 MarvelProductAttackLoadOps attack_ops;
 MarvelProductPreloadLeavesOps leaves_ops;
 MarvelOriginalAttackSetupOps setup_ops;
 const MarvelOriginalAttackSetupReceipt *setup_receipt;
 MarvelProductSourceReflectionCache reflection;
 MarvelSourceNewGuidOwner hit_guid;
 MarvelFallenHeroPoolSourceOps fallen_ops;
 uint64_t attack_id,json_id,setup_id;
 const void *json_dictionary;
 const MarvelGameInfoPreloadVisit *game_visit;
 MarvelCookedBytes reached_pool_asset;
 SDL_threadID game_thread;
 unsigned prepare_step; /* actual reservation operation being attempted; diagnostic only */
 SDL_TLSID asset_tls; /* exact synchronous source request on this native thread */
 bool scope,old_invalid,old_global,global_restored,prepared,failed;
} MarvelProductPreloadAssembly;
bool marvel_product_preload_assembly_prepare(MarvelProductPreloadAssembly*,const MarvelProductPreloadAssemblyOps*,
 MarvelProductGlobalServices*,MarvelProductBootWorkerOwner*,MarvelProductPreloadLeaves*,MarvelProductContextState*,
 MarvelStage01NativeBootRuntime*,MarvelProductBootRenderer*,MarvelProductLocalNetwork*,MarvelProductAttackLoadOwner*,
 MarvelNativeSpawnSequenceOwner*,MarvelOriginalProductAudioApp*,MarvelCookedBytes mfxb,MarvelCookedBytes reflection,
 const uint8_t reflection_sha[32]);
/* Actual source cache authorization for exact currently reached worker key.
 * Root's global cache callback composes this with its separate Main leaves. */
bool marvel_product_preload_assembly_owns_reached_asset(MarvelProductPreloadAssembly*,uint64_t,MarvelCookedBytes);
bool marvel_product_preload_assembly_owns_native_asset_visit(MarvelProductPreloadAssembly*,uint64_t,MarvelCookedBytes,bool paged);
bool marvel_product_preload_assembly_current_worker(MarvelProductPreloadAssembly*,uint64_t);
bool marvel_product_preload_assembly_read_game_asset(MarvelProductPreloadAssembly*,MarvelCookedBytes,size_t,MarvelCookedBytes*);
const MarvelRetainedAnimAsset *marvel_product_preload_assembly_load_game_anim(MarvelProductPreloadAssembly*,MarvelCookedBytes);
bool marvel_product_preload_assembly_owns_global_write(MarvelProductPreloadAssembly*,bool);
#endif
