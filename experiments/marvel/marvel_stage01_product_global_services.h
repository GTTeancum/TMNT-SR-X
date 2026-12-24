#ifndef MARVEL_STAGE01_PRODUCT_GLOBAL_SERVICES_H
#define MARVEL_STAGE01_PRODUCT_GLOBAL_SERVICES_H
#include "marvel_stage01_product_global_data.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_stage01_source_preload_worker.h"
/* Actual native global service source composition. The existing source
 * GlobalBootOrder/BootRuntime owns ordering; this connects concrete source
 * content/data/preloader modules, not a blanket callback receipt. Source
 * platform/services not yet implemented remain external mandatory owners. */
typedef enum MarvelProductCtorStep {
    MARVEL_CTOR_PARIS_ENGINE,MARVEL_CTOR_PROJECT_CULTURE_EXIT,
    MARVEL_CTOR_GLOBAL_CONTENT_CONTEXT,MARVEL_CTOR_DEBUG_SETTINGS,
    MARVEL_CTOR_ENGINE_SETTINGS,MARVEL_CTOR_GAME_SETTINGS,MARVEL_CTOR_MENU_SETTINGS,
    MARVEL_CTOR_CUTSCENE_DEFAULT_CONTEXT,MARVEL_CTOR_EPIC_INIT,
    MARVEL_CTOR_INPUT_MANAGER,MARVEL_CTOR_ACTION_MANAGER,MARVEL_CTOR_ACTION_LOAD,
    MARVEL_CTOR_ACTION_INIT,MARVEL_CTOR_ACTION_RESET,MARVEL_CTOR_INPUT_INIT,
    MARVEL_CTOR_SAVE_SYSTEM_INIT,MARVEL_CTOR_UGC_SAVE_REQUEST,
    MARVEL_CTOR_SETTINGS_SAVE_REQUEST,MARVEL_CTOR_BLOCK_SAVE_LOAD,
    MARVEL_CTOR_RENDERER_CREATE,MARVEL_CTOR_RENDERER_FLAGS,
    MARVEL_CTOR_PLAYER_TYPES,MARVEL_CTOR_SCENE_TYPES,MARVEL_CTOR_COUNT
} MarvelProductCtorStep;
typedef struct MarvelProductGlobalServicesOps {
    void *ctx;
    bool (*owns_epoch)(void*,uint64_t);
    /* Original constructor leaf, including real platform/source objects,
     * existing source SaveSystem blocking load and exact type registry.
     * Settings singleton visits get retained actual typed source bytes. */
    bool (*ctor_visit)(void*,MarvelProductCtorStep,MarvelCookedBytes,uint64_t*);
    bool (*owns_ctor)(void*,MarvelProductCtorStep,uint64_t);
    /* Actual SettingsSaveGame retained object after original blocking
     * load, including source Settings.cfg absence and exact defaults. */
    bool (*read_settings_identity)(void*,uint64_t*);
    /* Exact nondelegated source external service visits; real ownership.
     * No unsupported service may report successful source placeholder. */
    bool (*visit_external)(void*,MarvelSourceGlobalBootStep,uint64_t*);
    bool (*owns_external)(void*,MarvelSourceGlobalBootStep,uint64_t);
    /* Renderer.Init prefix source CreatePixelTexture + RenderTargetUsage,
     * then concrete ButtonRender.Init below, then remaining real source
     * renderer initialization (RenderPriorityManager, SpriteBatch...). */
    bool (*renderer_init_prefix)(void*,uint64_t*);
    bool (*renderer_init_tail)(void*,uint64_t*);
    bool (*owns_renderer_init)(void*,uint64_t prefix,uint64_t tail,uint64_t buttons);
    /* Original CharacterManager.GetSingleton constructor may first be
     * reached by the custom preload thread before Main StartInit tail.
     * This callback qualifies actual native manager identity, not a
     * class diagnostic. Native manager/catalog content is a single owner. */
    bool (*character_singleton)(void*,uint64_t *actual);
    /* Actual PlayerManager.GetSingleton source instance, not a new
     * title-specific participant manager. */
    bool (*player_singleton)(void*,uint64_t *actual);
    bool (*character_noneditor_init)(void*,uint64_t actual,uint64_t*);
    bool (*owns_character_init)(void*,uint64_t actual,uint64_t receipt);
    bool (*read_boot_branches)(void*,bool*,size_t*);
    bool (*read_asset_pack_enabled)(void*,bool*);
} MarvelProductGlobalServicesOps;
typedef struct MarvelProductGlobalServices {
    const MarvelProductGlobalServicesOps *ops;
    MarvelStage01ProductGlobalData *data;
    const MarvelStage01ProductGlobalDataOps *data_ops;
    MarvelStage01ProductGlobalContent *content;
    MarvelProductFrontendContentOwner *frontend;
    MarvelSourcePreloadOwner *preload;
    const MarvelFrontendFontManifestSpec *font_specs;
    size_t font_count,font_cache;
    MarvelSourceGlobalBootOps boot_ops;
    MarvelCookedBytes engine,game;
    uint64_t generation,storage,*serial;
    uint64_t ctor[MARVEL_CTOR_COUNT],receipt[MARVEL_GLOBAL_BOOT_COUNT],renderer_prefix,renderer_tail,buttons;
    uint64_t character_singleton,character_init;
    MarvelProductCtorStep ctor_current;
    MarvelSourceGlobalBootStep current;
    SDL_mutex *character_lock;
    bool prepared,constructor_live,constructed,step_live,failed;
} MarvelProductGlobalServices;
bool marvel_product_global_services_prepare(MarvelProductGlobalServices*,const MarvelProductGlobalServicesOps*,
    MarvelStage01ProductGlobalData*,const MarvelStage01ProductGlobalDataOps*,MarvelStage01ProductGlobalContent*,
    MarvelProductFrontendContentOwner*,MarvelSourcePreloadOwner*,const MarvelFrontendFontManifestSpec*,size_t,size_t,
    uint64_t generation,uint64_t storage,uint64_t*);
bool marvel_product_global_services_construct(MarvelProductGlobalServices*);
bool marvel_product_global_services_character_singleton(MarvelProductGlobalServices*);
bool marvel_product_global_services_player_singleton(MarvelProductGlobalServices*);
/* Source actual global identity serial allocations from concurrent
 * worker leaves also acquire this same native lock. Never hold across a
 * source wait for another worker or singleton. */
bool marvel_product_global_services_identity_begin(MarvelProductGlobalServices*);
bool marvel_product_global_services_identity_end(MarvelProductGlobalServices*);
bool marvel_product_global_services_ctor_current(const MarvelProductGlobalServices*,MarvelProductCtorStep);
bool marvel_product_global_services_step_current(const MarvelProductGlobalServices*,MarvelSourceGlobalBootStep);
bool marvel_product_global_services_resource_current(void*,MarvelProductResourceStep);
bool marvel_product_global_services_save_complete(MarvelProductGlobalServices*);
#endif
