#ifndef MARVEL_STAGE01_PRODUCT_HERO_PRELOAD_SESSION_H
#define MARVEL_STAGE01_PRODUCT_HERO_PRELOAD_SESSION_H
#include "marvel_stage01_product_global_data.h"
#include "marvel_stage01_source_preload_worker.h"
#include "marvel_product_character_pool_bridge.h"
#include "marvel_stage01_native_hero_rocket_bridge.h"
/* Actual original CharacterManager worker and same genuine production global
 * owner. Isolated guest tests may call this actual source method under its
 * real worker scope, never publish Story/selected player or claim full Boot. */
enum {MARVEL_SOURCE_HERO_PRELOAD_CLASSES=15,MARVEL_SOURCE_HERO_PRELOAD_BODIES=60};
typedef struct MarvelProductHeroPreloadOps {
 void *ctx;
 bool (*owns_actual_character_worker)(void*,const MarvelSourcePreloadWorker*,const MarvelStage01ProductGlobalData*);
 bool (*owns_actual_game_thread)(void*); /* later actual native gameplay thread, not current worker */
 bool (*read_original_difficulty)(void*,int32_t*);
 bool (*read_actual_renderer_size)(void*,float*,float*);
 bool (*guid_exists_other_global)(void*,MarvelCookedGuid,bool*); /* excludes this Hero/Rocket domain */
 /* Real same process global other-pool class dispatch installation. The
  * callback must install this actual source Rocket owner, not receipt-only. */
 bool (*attach_actual_rocket_owner)(void*,MarvelOriginalGlobalPoolRuntime*,MarvelRocketParticleOwner*);
 bool (*owns_reached_draw)(void*,const MarvelStage01BodyInput*,const AnimSet*,unsigned,unsigned);
 bool (*owns_admitted_rocket)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
 void (*fault)(void*,const char*);
 /* For normal actual catalog-only worker: metadata source does not need
  * AttackList, CommonRuntime, GrabMenu or actor pools. At first real
  * PreloadActors.AddPool authenticate reached global Load/Init and
  * prepare actual common owner. Never wait on an invented worker order. */
 const MarvelProductCommonHooks *worker_common_hooks;
 bool (*prepare_reached_common)(void*,MarvelStage01ProductCommonOwner*);
 bool (*prepare_reached_body_resources)(void*);
 bool (*unlink_global_original_messages)(void*,MarvelStage01DetachedBody*,bool ctor); /* actual first source AddPool before class metadata */
 bool (*next_identity)(void*,uint64_t*); /* actual shared source identity mutex */
} MarvelProductHeroPreloadOps;
typedef struct MarvelNativeHeroSourceID {
 const MarvelCookedRoleField *typed;
 const MarvelCharacterPaletteSourceRow *source;
 const AnimSet *native;
 const void *actual_instance;
 int32_t cached_clip;
 bool source_assigned,cache_invalidated,property_changed;
} MarvelNativeHeroSourceID;
typedef struct MarvelNativeHeroCharacterRecord {
 const MarvelStage01CharacterInfo *character;
 const MarvelCharacterPaletteSourceRow *palette;
 const MarvelRetainedAnimAsset *native_asset;
 uint64_t actual_character_id;
 MarvelCookedBytes internal_id;
 MarvelNativeHeroSourceID animation[MARVEL_CHARACTER_SOURCE_ANIM_IDS];
 const MarvelCookedRoleField *rank_palette;
 uint64_t rank_source_id;
 bool native_initialized,rank_assigned,internal_assigned;
} MarvelNativeHeroCharacterRecord;
typedef struct MarvelNativeHeroTemplateRecord {
 const MarvelStage01CharacterInfo *character;
 uint64_t template_id;
 MarvelCookedBytes raw;
 char source_path[192];
 bool ready;
} MarvelNativeHeroTemplateRecord;
typedef struct MarvelProductHeroPreloadReceipt {
 size_t metadata_classes,template_count,body_count,initialized,disposed,inactive,physical_states,actual_rocket_pools,actual_rocket_bodies;
 unsigned per_class[MARVEL_SOURCE_HERO_PRELOAD_CLASSES],per_class_states[MARVEL_SOURCE_HERO_PRELOAD_CLASSES];
 size_t paged_primary,strict_primary,source_content_bytes,global_unlinks,ctor_disposed_time_reads;
 uint64_t source_generation,worker_id;
 bool completed;
} MarvelProductHeroPreloadReceipt;
typedef struct MarvelProductHeroPreloadSession {
 const MarvelProductHeroPreloadOps *ops;const MarvelSourcePreloadWorker *worker;
 MarvelStage01ProductGlobalData *data;MarvelProductFrontendContentOwner *frontend;
 MarvelStage01ProductCommonOwner *common;MarvelOriginalGlobalPoolRuntime *global;
 MarvelStage01BodyOwner assets;MarvelGrabMenuRuntime grab;MarvelRocketParticleOwner rocket;MarvelNativeHeroRocketBridge rocket_bridge;
 MarvelSourceNewGuidOwner rocket_guid;
 MarvelCharacterPaletteOwner palettes;MarvelCharacterPaletteSourceOps palette_ops;
 MarvelProductCharacterSetup setup;MarvelProductCharacterSetupOps setup_ops;
 MarvelProductCharacterPoolBridge bridge;MarvelProductCharacterPoolBridgeOps bridge_ops;
 MarvelStage01BodyOwnerSourceOps body_source;
 MarvelSourceHeroRuntime runtime;MarvelSourceHeroRuntimeHooks runtime_hooks;
 MarvelStage01NativeBodyOwner bodies;MarvelSourceHeroPoolOwner pools;
 MarvelStage01DetachedBody **body_rows;MarvelSourceHeroRuntimeEntry *runtime_rows;
 MarvelStage01PoolTemplateRow template_rows[MARVEL_SOURCE_HERO_PRELOAD_CLASSES];MarvelStage01PoolBodyRow *pool_rows;
 MarvelNativeHeroCharacterRecord records[MARVEL_SOURCE_HERO_PRELOAD_CLASSES];
 MarvelNativeHeroTemplateRecord templates[MARVEL_SOURCE_HERO_PRELOAD_CLASSES];
 size_t capacity;uint64_t *serial;
 bool prepared,running,finished,failed,content_scope,old_global,catalog_only,player_manager_attached,binding_player_manager,body_owners_ready;
 MarvelCookedBytes reached_asset_key; uint8_t reached_asset_mode; /* synchronous reached source content request */
 volatile uint32_t *progress; /* optional stage/class/allocation/source-native substep */
 MarvelProductHeroPreloadReceipt receipt;
} MarvelProductHeroPreloadSession;
/* Caller authenticates actual source GlobalContent/ContextManager worker,
 * original GameInfo/AttackList/Particle source owner and same source master.
 * This method creates actual class metadata/BodyOwner and 60 physical source
 * bodies in the same real dictionary, not a diagnostic PlayerManager. */
bool marvel_product_hero_preload_prepare(MarvelProductHeroPreloadSession*,const MarvelProductHeroPreloadOps*,
    const MarvelSourcePreloadWorker*,MarvelStage01ProductGlobalData*,MarvelProductFrontendContentOwner*,
    MarvelStage01ProductCommonOwner*,MarvelOriginalGlobalPoolRuntime*,size_t capacity,uint64_t*);
/* Real normal original source CharacterManager.Setup: independent
 * canonical CharacterInfo, no PlayerManager prerequisite or early ctor. */
bool marvel_product_hero_preload_prepare_catalog(MarvelProductHeroPreloadSession*,const MarvelProductHeroPreloadOps*,
    const MarvelSourcePreloadWorker*,MarvelStage01ProductGlobalData*,MarvelProductFrontendContentOwner*,
    MarvelStage01ProductCommonOwner*,MarvelOriginalGlobalPoolRuntime*,size_t capacity,uint64_t*);
/* Actual later source PlayerManager catalog binding/empty constructor
 * proof, before its first genuine AddPlayer. No source body reinit. */
bool marvel_product_hero_preload_attach_player_manager(MarvelProductHeroPreloadSession*,MarvelSourcePlayerManager*,void*,
 bool(*owns_actual_constructor)(void*,const MarvelStage01BodyOwner*,const MarvelSourcePlayerManager*));
bool marvel_product_hero_preload_run(MarvelProductHeroPreloadSession*,MarvelProductHeroPreloadReceipt*);
/* Actual production preload leaf already invoked original Setup once. */
bool marvel_product_hero_preload_finish_actual_setup(MarvelProductHeroPreloadSession*,MarvelProductHeroPreloadReceipt*);
bool marvel_product_hero_preload_still_live(MarvelProductHeroPreloadSession*,MarvelProductHeroPreloadReceipt*);
bool marvel_product_hero_preload_owns_reached_asset(const MarvelProductHeroPreloadSession*,MarvelCookedBytes);
bool marvel_product_hero_preload_owns_native_asset_visit(const MarvelProductHeroPreloadSession*,MarvelCookedBytes,bool paged);
#endif

