#ifndef MARVEL_STAGE01_NEWSPAPER_PRODUCT_OWNER_H
#define MARVEL_STAGE01_NEWSPAPER_PRODUCT_OWNER_H
#include "marvel_stage01_newspaper_spawn_owner.h"
#include "marvel_level01_newspaper_receiver_bridge.h"
#include "marvel_original_global_pool_runtime.h"
typedef struct {
    MarvelStage01NewspaperSpawnOwner spawn;
    MarvelLevel01NewspaperReceiverBridge receiver;
    MarvelStage01NewspaperSceneOps scene_ops;
    MarvelLevel01NewspaperReceiverOps receiver_ops;
    MarvelStage01ProductCommonOwner *common;
    MarvelOriginalGlobalPoolRuntime *pools;
    MarvelProductPoolScope add_scope;
    void *asset_ctx;
    bool (*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t);
    bool prepared,failed;
} MarvelStage01NewspaperProductOwner;
/* Actual source room or explicitly authenticated local Scene proof. Both
 * require same retained original source, actual GameObjectPoolDictionary,
 * true common source MessageSystem and actual source camera visibility. */
bool marvel_stage01_newspaper_product_prepare(MarvelStage01NewspaperProductOwner*,MarvelStage01SourceRegistry*,
    MarvelStage01ProductCommonOwner*,MarvelOriginalGlobalPoolRuntime*,MarvelSourceNewGuidOwner*,
    MarvelRetainedAnimOwner*,MarvelCookedBytes actor,MarvelCookedBytes project,uint64_t generation,uint64_t*serial,
    void*asset_ctx,bool(*owns_asset)(void*,MarvelCookedBytes,MarvelCookedBytes,uint64_t),
    void*camera_owner,bool(*actual_scene_visible_rect)(void*,const Scene*,Rect,bool*));
const MarvelLevel01BasicSpawnOps*marvel_stage01_newspaper_product_spawn_ops(MarvelStage01NewspaperProductOwner*);
/* Exact scoped transient source identity proof after reverse Reset. */
bool marvel_stage01_newspaper_product_verify_repeat_detached(const MarvelStage01NewspaperProductOwner*,volatile uint32_t*);
bool marvel_stage01_newspaper_product_verify_spawn_observed(const MarvelStage01NewspaperProductOwner*,size_t*,volatile uint32_t*);
bool marvel_stage01_newspaper_product_verify_spawn(const MarvelStage01NewspaperProductOwner*,size_t*actual_spawned);
/* Successful isolated local scope teardown only: source SetDisposed(true)
 * unlinks actual receiver/Scene/Creator, records actual time, removes
 * physical native member and revokes lifetime, retires the isolated
 * persistent pool from the real dictionary. Never use to clear product. */
bool marvel_stage01_newspaper_product_retire_local(MarvelStage01NewspaperProductOwner*);
bool marvel_stage01_newspaper_product_rebind_current(MarvelStage01NewspaperProductOwner*,const MarvelStage01SourceRegistryRow*);
bool marvel_stage01_newspaper_product_unspawn(MarvelStage01NewspaperProductOwner*,SceneObject*);
#endif
