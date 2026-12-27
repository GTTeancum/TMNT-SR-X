#ifndef MARVEL_STAGE01_PRODUCT_GLOBAL_SERVICES_H
#define MARVEL_STAGE01_PRODUCT_GLOBAL_SERVICES_H
#include <stdatomic.h>
#include "marvel_stage01_product_global_data.h"
#include "marvel_product_frontend_content_owner.h"
#include "marvel_stage01_source_preload_worker.h"
#include "marvel_product_local_services.h"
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
struct MarvelProductBootOverlays;
struct MarvelProductAchievementOwner;
struct MarvelStage01ProductChallengeOwner;
struct MarvelProductStageDataRuntime;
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
    /* Actual native ContextManager.Init prefix two real render targets
     * and logical viewport. Overlay source owner then does typed menus. */
    /* Derived GameContextManager.Init actual source GameSoundEventInstance
     * class selection precedes base targets. After base overlays, actual
     * four shader loads/CRT data/MultiDash Init+Reset must complete. */
    bool (*game_context_init_audio_event_class)(void*,uint64_t*);
    bool (*context_manager_init_render_targets)(void*,uint64_t*);
    bool (*owns_context_manager_init_render_targets)(void*,uint64_t);
    bool (*game_context_init_tail)(void*,uint64_t*);
    bool (*owns_game_context_init)(void*,uint64_t audio_class,uint64_t tail);
} MarvelProductGlobalServicesOps;
typedef struct MarvelProductGlobalServices {
    const MarvelProductGlobalServicesOps *ops;
    MarvelStage01ProductGlobalData *data;
    const MarvelStage01ProductGlobalDataOps *data_ops;
    MarvelStage01ProductGlobalContent *content;
    MarvelProductFrontendContentOwner *frontend;
    MarvelSourcePreloadOwner *preload;
    MarvelProductLocalServices *local;
    struct MarvelProductBootOverlays *overlays;
    struct MarvelProductAchievementOwner *achievements;
    struct MarvelStage01ProductChallengeOwner *stage_challenges;
    struct MarvelProductStageDataRuntime *stage_data_runtime;
#ifdef TMNX_MARVEL_PROLOGUE_SOURCE_CONTEXT
    struct MarvelProductProcessCtor *binary_process;
#ifdef TMNX_MARVEL_BINARY_READER_SOURCE
    struct MarvelOriginalBinaryReaders *binary_readers;
#endif
#endif
    struct MarvelProductSourceSingletons *source_singletons;
    struct MarvelProductAttackLoadOwner *attack_load;
    struct MarvelProductDebugOwner *debug;
    struct MarvelProductAnimationMessageOwner *animation_message;
    const struct MarvelProductAnimationMessageOwnerOps *animation_message_ops;
    bool (*read_actual_animation_message_singleton)(void*,uint64_t*);
    const MarvelFrontendFontManifestSpec *font_specs,*debug_font_spec;
    size_t font_count,font_cache;
    MarvelSourceGlobalBootOps boot_ops;
    MarvelCookedBytes engine,game;
    uint64_t generation,storage,*serial;
    uint64_t ctor[MARVEL_CTOR_COUNT],receipt[MARVEL_GLOBAL_BOOT_COUNT],renderer_prefix,renderer_tail,buttons;
    uint64_t character_singleton,character_init,context_targets,context_audio_class,context_tail;
    /* Original single source ctor publishes immutable catalog. A true
     * post-publication getter need not contend on durable identity lock. */
    atomic_bool character_read_published;
    MarvelProductCtorStep ctor_current;
    MarvelSourceGlobalBootStep current;
    SDL_mutex *character_lock;
    size_t start_prefix_debug_packs;
    bool start_prefix_packs;
    bool initialize_renderer_prefix_complete,initialize_context_prefix_complete,start_prefix_complete,prepared,constructor_live,constructed,step_live;
    atomic_bool failed; /* sticky across actual Game/Character source threads */
} MarvelProductGlobalServices;
bool marvel_product_global_services_prepare(MarvelProductGlobalServices*,const MarvelProductGlobalServicesOps*,
    MarvelStage01ProductGlobalData*,const MarvelStage01ProductGlobalDataOps*,MarvelStage01ProductGlobalContent*,
    MarvelProductFrontendContentOwner*,MarvelSourcePreloadOwner*,const MarvelFrontendFontManifestSpec*,size_t,size_t,
    uint64_t generation,uint64_t storage,uint64_t*);
bool marvel_product_global_services_construct(MarvelProductGlobalServices*);
/* Actual local source platform owner must be bound before source global
 * StartInit begins. Remaining external desktop services stay guarded. */
bool marvel_product_global_services_commit_renderer_prefix(MarvelProductGlobalServices*,const MarvelSourceGlobalBootOrder*);
bool marvel_product_global_services_commit_start_prefix(MarvelProductGlobalServices*,const MarvelSourceGlobalBootOrder*);
bool marvel_product_global_services_commit_context_prefix(MarvelProductGlobalServices*,const MarvelSourceGlobalBootOrder*);
bool marvel_product_global_services_bind_context_prefix(MarvelProductGlobalServices*,struct MarvelProductBootOverlays*);
bool marvel_product_global_services_bind_local(MarvelProductGlobalServices*,MarvelProductLocalServices*);
bool marvel_product_global_services_bind_source_extras(MarvelProductGlobalServices*,struct MarvelProductBootOverlays*,struct MarvelProductAchievementOwner*);
bool marvel_product_global_services_bind_singletons(MarvelProductGlobalServices*,struct MarvelProductSourceSingletons*);
bool marvel_product_global_services_bind_attack_load(MarvelProductGlobalServices*,struct MarvelProductAttackLoadOwner*);
bool marvel_product_global_services_bind_debug_animation(MarvelProductGlobalServices*,struct MarvelProductDebugOwner*,
    struct MarvelProductAnimationMessageOwner*,const struct MarvelProductAnimationMessageOwnerOps*,bool(*)(void*,uint64_t*));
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
bool marvel_product_global_services_bind_debug_font(MarvelProductGlobalServices*,const MarvelFrontendFontManifestSpec*);
bool marvel_product_global_services_save_complete(MarvelProductGlobalServices*);
/* Actual original StageList.Setup source owner, including only the
   mandatory retained GameStageData child Init/Setup lifecycle. */
bool marvel_product_global_services_bind_stage_data_runtime(MarvelProductGlobalServices*,struct MarvelStage01ProductChallengeOwner*,struct MarvelProductStageDataRuntime*);
#endif
