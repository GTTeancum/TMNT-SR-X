#ifndef MARVEL_PRODUCT_CHARACTER_WORKER_SERVICE_H
#define MARVEL_PRODUCT_CHARACTER_WORKER_SERVICE_H
#include "marvel_product_common_precontext.h"
#include "marvel_product_character_preload_runtime.h"
#include "marvel_product_character_attach_players.h"
/* Actual single Stage01 product source CharacterManager worker storage.
 * GlobalServices/PreloadLeaves reference this same stable session. The
 * caller allocates this service once, not a separate H60 diagnostic. */
typedef struct MarvelProductCharacterWorkerExternal {
    const MarvelProductCommonHooks *lifecycle; /* actual animation/message/entered-context owner */
    void *ctx;
    /* Any independently registered actual later class domain, never
     * infer absence once a source pool/scene outside known initial domains
     * is present. Actual known initial global pools handled directly. */
    bool (*guid_other_pool)(void*,const ScenePool*,uint64_t,MarvelCookedGuid,bool*);
    bool (*guid_current_scene)(void*,const Scene*,MarvelCookedGuid,bool*);
    bool (*owns_reached_draw)(void*,const MarvelStage01BodyInput*,const AnimSet*,unsigned,unsigned);
    bool (*owns_admitted_rocket)(void*,const MarvelLooseParticlePoolOwner*,const MarvelParticleFXNative*,const Scene*);
    bool (*prepare_actual_body_resources)(void*);
 bool (*unlink_global_original_messages)(void*,MarvelStage01DetachedBody*,bool ctor);
    void (*fault)(void*,const char*);
    bool (*owns_initial_unselected_player)(void*,const MarvelSourcePlayerManager*,const MarvelSourcePlayer*);
    const MarvelLooseParticleIdentityOps *rocket_identity; /* genuine source ctor/disposed visits */
} MarvelProductCharacterWorkerExternal;
typedef struct MarvelProductCharacterWorkerService {
    const MarvelProductCharacterWorkerExternal *external;
    MarvelProductCommonPrecontext precontext;
    MarvelStage01ProductCommonOwner common;
    MarvelProductHeroPreloadSession session;
    MarvelProductCharacterPreloadRuntime runtime;
    MarvelProductCommonHooks hooks;
    MarvelProductCharacterPreloadRuntimeOps ops;
    MarvelStage01CommonRuntimeActor *common_rows;
    MarvelProductCommonLink *links;
    MarvelGameInfoHitOwner *hits;
    MarvelFallenHeroPoolOwner *fallen;
    size_t common_capacity,link_capacity;
    MarvelStage01DetachedBody *difficulty_body; /* synchronous actual Player.Init -> CombatRing source read */
    bool prepared,rocket_bound;
} MarvelProductCharacterWorkerService;
bool marvel_product_character_worker_service_prepare(MarvelProductCharacterWorkerService*,const MarvelProductCharacterWorkerExternal*,
   MarvelProductGlobalServices*,MarvelProductBootWorkerOwner*,MarvelStage01NativeBootRuntime*,MarvelProductContextState*,
   MarvelProductCollisionFlagOwner*,MarvelProductLocalNetwork*,MarvelProductBootRenderer*,MarvelProductPreloadLeaves*,
   MarvelOriginalGlobalPoolRuntime*,MarvelGameInfoHitOwner*,MarvelFallenHeroPoolOwner*);
bool marvel_product_character_worker_service_setup(void*,MarvelProductCharacterSetup*);
bool marvel_product_character_worker_service_complete(void*,MarvelProductCharacterSetup*,uint64_t*);
bool marvel_product_character_worker_service_owns_complete(void*,const MarvelProductCharacterSetup*,uint64_t);
bool marvel_product_character_worker_service_attach_players(MarvelProductCharacterWorkerService*);
bool marvel_product_character_worker_service_owns_rocket_pool(void*,const ScenePool*,uint64_t);
bool marvel_product_character_worker_service_guid_peer(void*,MarvelCookedGuid,bool*);
bool marvel_product_character_worker_service_owns_difficulty_read(MarvelProductCharacterWorkerService*);
#endif
