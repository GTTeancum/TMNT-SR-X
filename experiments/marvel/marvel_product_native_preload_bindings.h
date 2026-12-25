#ifndef MARVEL_PRODUCT_NATIVE_PRELOAD_BINDINGS_H
#define MARVEL_PRODUCT_NATIVE_PRELOAD_BINDINGS_H
#include "marvel_product_preload_assembly.h"
#include "marvel_product_process_ctor.h"
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_global_provider.h"
#include "marvel_original_product_message_system.h"
/* Root bridge: all reached precontext source callbacks are concrete. A
 * separately authenticated future room owner may provide only its reached
 * later runtime callbacks; absent postboot handlers return false. */
typedef struct MarvelProductNativePreloadFutureOps {
 void *ctx;
 const MarvelProductCommonHooks *common;
 const MarvelAttackFXRuntimeMessageSystem *fx;
 bool (*owns_other_pool)(void*,const ScenePool*,uint64_t);
 bool (*guid_other_pool)(void*,const ScenePool*,uint64_t,MarvelCookedGuid,bool*);
 bool (*guid_scene)(void*,const Scene*,MarvelCookedGuid,bool*);
 bool (*owns_draw)(void*,const MarvelStage01BodyInput*,const AnimSet*,unsigned,unsigned);
 bool (*owns_admitted_hit)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 bool (*owns_admitted_rocket)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 bool (*unlink_hero)(void*,MarvelStage01DetachedBody*,bool);
 void (*fault)(void*,const char*);
 bool (*owns_initial_unselected_player)(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
} MarvelProductNativePreloadFutureOps;
typedef struct MarvelProductNativePreloadBindings {
 MarvelProductPreloadAssembly assembly;
 const MarvelProductNativePreloadFutureOps *future;
 MarvelProductProcessCtor *process;
 MarvelProductFrontendDiscProvider *disc;
 MarvelProductGlobalProvider *provider;
 MarvelOriginalProductMessageSystem *messages;
 MarvelProductBootWorkerOwnerOps worker_ops;
 MarvelProductCharacterWorkerExternal character_ops;
 MarvelProductCommonHooks common_ops;
 MarvelAttackFXRuntimeMessageSystem fx_ops;
 MarvelFallenHeroPoolSourceOps fallen_ops;
 MarvelLooseParticleIdentityOps particle_identity;
 MarvelProductPreloadAssemblyOps assembly_ops;
 MarvelCookedBytes fx_manifest,reflection_manifest;
 uint64_t template_ids[15],generation,inventory_visits,fallen_unlinks,hero_unlinks,fx_unlinks,hit_unlinks,rocket_unlinks;
 SDL_atomic_t failed;
 _Atomic(const char *) first_fault;
 SDL_atomic_t first_fault_claimed;
 char first_fault_text[128];
 bool prepared;
} MarvelProductNativePreloadBindings;
/* Call after real Paris constructor, before GlobalProvider.bind_source.
 * Root supplies same actual PCT/PIR owner objects, not copies. Reads only
 * native conversion receipts from actual mounted disc; no source pool body
 * or original worker starts before actual StartInit source step. */
bool marvel_product_native_preload_bindings_prepare(MarvelProductNativePreloadBindings*,const MarvelProductNativePreloadFutureOps*,
 MarvelProductProcessCtor*,MarvelProductFrontendDiscProvider*,MarvelProductGlobalProvider*,MarvelOriginalProductMessageSystem*,
 MarvelProductBootWorkerOwner*,MarvelProductPreloadLeaves*,MarvelProductLocalNetwork*,MarvelOriginalProductAudioApp*);
/* Root's process callback (normal actual after-ctor) and global raw cache
 * should route this actual source worker/Load path, not use generic key
 * allowlist. Root's separate global startup leaves keep their own proof. */
bool marvel_product_native_preload_owns_global_write(void*,bool);
bool marvel_product_native_preload_owns_global_load(void*,uint64_t,MarvelCookedBytes);
bool marvel_product_native_preload_owns_worker(void*,uint64_t);
bool marvel_product_native_preload_read_route(void*,const MarvelProductContentContext*,MarvelCookedBytes,MarvelProductFrontendLoadRoute*);
bool marvel_product_native_preload_owns_native_load(void*,const MarvelProductAnimatorSource*,bool paged);
bool marvel_product_native_preload_owns_existing(void*,const MarvelProductAnimatorSource*,const MarvelRetainedAnimAsset*);
bool marvel_product_native_preload_resolve_template(void*,uint64_t,MarvelCookedBytes,bool beyond,uint64_t*);
bool marvel_product_native_preload_attach_players(void*,const MarvelProductGlobalServices*);
typedef struct MarvelProductNativePreloadReceipt {
 uint32_t preload_bits,source_pools,ordinary_pools,ordinary_bodies,hit_pools,hit_bodies,fallen_bodies;
 uint32_t hero_bodies,hero_classes,hero_states,rocket_bodies;
 uint32_t attack_init_pool_visits,attack_setup_rows,attack_setup_steps,attack_setup_pool_visits;
 uint32_t hero_unlinks,fx_unlinks,fallen_unlinks,hit_unlinks,rocket_unlinks,initial_participants;
 bool actual_player_manager_bound,complete;
} MarvelProductNativePreloadReceipt;
/* Read only after genuine normal FinishInit/early PlayerManager binding,
 * before any actual player join. Every original worker completion and
 * current global physical pool ownership is requalified, no synthetic
 * diagnostic marker. */
bool marvel_product_native_preload_read_initial_receipt(MarvelProductNativePreloadBindings*,MarvelProductNativePreloadReceipt*);
#endif
