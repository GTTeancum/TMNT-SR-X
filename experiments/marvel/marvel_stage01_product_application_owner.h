#ifndef MARVEL_STAGE01_PRODUCT_APPLICATION_OWNER_H
#define MARVEL_STAGE01_PRODUCT_APPLICATION_OWNER_H
#include "marvel_original_audio_init_owner.h"
#include "marvel_stage01_native_boot_runtime.h"
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_product_stage_frame.h"
#include "marvel_stage01_source_story_frontend.h"
#include "marvel_stage01_source_frontend_flow.h"
#include "marvel_original_product_audio.h"
#include "marvel_product_global_provider.h"
#include "marvel_product_boot_worker_owner.h"
#include "marvel_product_original_type_registry.h"
#include "marvel_product_multidash_owner.h"
typedef struct MarvelOriginalProductMessageSystem MarvelOriginalProductMessageSystem;
typedef struct MarvelOriginalProductAudioApp MarvelOriginalProductAudioApp;
/* Real backend registration seam for outer original Paris.Tick. Native
 * BootRuntime/GlobalServices are the actual same process; after the real
 * Main fade completion it hands off the same native current Context.
 * No test input, EULA acceptance or participant mutation is here. */
typedef struct MarvelStage01ProductApplicationSourceOps {
    void*ctx;
    bool(*owns_actual_application)(void*,uint64_t);
    /* Actual process source NativeContext registry and current source
       context lifecycle leaves, not a fabricated pointer or typed ID. */
    MarvelNYNativeContextOps context;
    bool(*enter_actual_frontend)(void*,MarvelNYNativeContextKind,MarvelStage01Id,MarvelStage01Id);
    bool(*owns_actual_fixed_context_visit)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
    bool(*tick_actual_frontend)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
    bool(*tick_actual_illustration_prefix)(void*,const MarvelNYNativeCurrentContext*,uint64_t,float);
    /* Actual post-boot ContextManager source prefix/loader/fade/popup/gate
       and tail owner. At reached source current context dispatch call
       ...dispatch_current below; do not tick a second time. */
    bool(*tick_postboot_manager)(void*,MarvelNYNativeContextOwner*,uint64_t,float);
    /* Same actual MainMenu source Flow initialized inside boot Reset. */
    MarvelFrontendFlow *actual_main_flow;
    MarvelOriginalProductAudio *actual_product_audio;
    /* Same actual Max source global provider (ops installed before
       GlobalServices.prepare). Constructor and source registration each
       occur once in original order, no parallel singleton registry. */
    MarvelProductGlobalProvider *actual_global_provider;
    /* Original ContextManager owns these same workers/leaves; callback
       prepares them once after the real global constructor. */
    MarvelProductBootWorkerOwner *actual_boot_workers;
    MarvelProductPreloadLeaves *actual_preload_leaves;
    MarvelProductOriginalTypeRegistry *actual_type_registry;
    MarvelOriginalProductMessageSystem *actual_message_system;
    MarvelOriginalProductAudioApp *actual_audio_app;
    MarvelProductMultiDashOwner *actual_multidash;
    /* Bind actual original local platform and source extras BEFORE the
       source global ctor leaves; construct once. The actual AudioInit
       owner/catalog is available only AFTER source global construction. */
    bool(*prepare_global_source_bindings)(void*,MarvelProductGlobalServices*);
    bool(*prepare_boot_after_constructor)(void*,const MarvelProductGlobalServices*,
       const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
    /* Native source Hero metadata binding to actual SAME early
     * PlayerManager after genuine FinishInit preload63 and LoadAllSaves.
     * A reference join only, no source user/hero selection. */
    bool (*bind_actual_preloaded_players)(void*,const MarvelProductGlobalServices*);
} MarvelStage01ProductApplicationSourceOps;
typedef struct MarvelStage01ProductApplicationOwner {
    MarvelProductGlobalServices*globals;
    MarvelStage01NativeBootRuntime*boot;
    MarvelNYNativeContextOwner*contexts;
    MarvelNYStoryStartup*story;
    MarvelNYStoryOps*story_ops;
    MarvelNYStoryBuffers*story_buffers;
    MarvelSourceStoryFrontend*frontend;
    MarvelStage01ProductStageContextOwner*stage;
    MarvelStage01ProductStageFrame*stage_frame;
    const MarvelStage01ProductApplicationSourceOps*source;
    MarvelStage01NativeBootRuntimeOps boot_ops;
    MarvelStage01NativeBootRuntimeConfig boot_config;
    MarvelNYNativeContextOps context_ops;
    uint64_t generation,*serial,last_context,last_dispatch;
    bool prepared,constructor_complete,boot_prepared,preloaded_players_bound,postboot_bound,handed_off,in_context_visit,failed;
} MarvelStage01ProductApplicationOwner;
/* Genuine original Paris constructor prefix can be reached independently of
 * later normal boot/Stage. Same retained source application/global/provider
 * and actual BootRuntime storage; no fabricated Story/Stage callbacks. */
bool marvel_stage01_product_application_construct_original(MarvelStage01ProductApplicationOwner*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,const MarvelStage01ProductApplicationSourceOps*,uint64_t*);
/* Exact actual original Paris.Initialize prefix through Renderer.Init
 * from same constructor-complete root before later Context/StartInit.
 * Actual renderer/native local source provider must already be prepared. */
bool marvel_stage01_product_application_initialize_renderer_prefix(MarvelStage01ProductApplicationOwner*);
/* Actual normal Logo/Video/Main boot can prepare before later Story/Stage
 * source providers are ready. The actual same Main remains under the native
 * boot context owner until explicit genuine postboot binding. */
bool marvel_stage01_product_application_initialize_context_prefix(MarvelStage01ProductApplicationOwner*);
bool marvel_stage01_product_application_startinit_fonts_prefix(MarvelStage01ProductApplicationOwner*);
bool marvel_stage01_product_application_prepare_native_boot(MarvelStage01ProductApplicationOwner*,
    const MarvelStage01NativeBootRuntimeOps*,const MarvelStage01NativeBootRuntimeConfig*);
bool marvel_stage01_product_application_bind_postboot_context(MarvelStage01ProductApplicationOwner*,MarvelNYNativeContextOwner*,MarvelNYStoryStartup*,
    MarvelNYStoryOps*,MarvelNYStoryBuffers*,MarvelSourceStoryFrontend*,MarvelStage01ProductStageContextOwner*,MarvelStage01ProductStageFrame*);
bool marvel_stage01_product_application_prepare_after_constructor(MarvelStage01ProductApplicationOwner*,
    const MarvelStage01NativeBootRuntimeOps*,const MarvelStage01NativeBootRuntimeConfig*,MarvelNYNativeContextOwner*,MarvelNYStoryStartup*,
    MarvelNYStoryOps*,MarvelNYStoryBuffers*,MarvelSourceStoryFrontend*,MarvelStage01ProductStageContextOwner*,MarvelStage01ProductStageFrame*);
/* Complete ordinary source path composes same two stages exactly once. */
bool marvel_stage01_product_application_prepare(MarvelStage01ProductApplicationOwner*,MarvelProductGlobalServices*,MarvelStage01NativeBootRuntime*,
    const MarvelStage01NativeBootRuntimeOps*,const MarvelStage01NativeBootRuntimeConfig*,MarvelNYNativeContextOwner*,MarvelNYStoryStartup*,
    MarvelNYStoryOps*,MarvelNYStoryBuffers*,MarvelSourceStoryFrontend*,MarvelStage01ProductStageContextOwner*,MarvelStage01ProductStageFrame*,
    const MarvelStage01ProductApplicationSourceOps*,uint64_t*);
bool marvel_stage01_product_application_read_init(void*,bool*,bool*);
bool marvel_stage01_product_application_start_init(void*);
bool marvel_stage01_product_application_finish_init(void*);
bool marvel_stage01_product_application_context_tick(MarvelStage01ProductApplicationOwner*,uint64_t,float);
bool marvel_stage01_product_application_dispatch_current(MarvelStage01ProductApplicationOwner*,uint64_t,float);
bool marvel_stage01_product_application_request_story(MarvelStage01ProductApplicationOwner*,const MarvelNYStorySwitch*,MarvelStage01Id*);
bool marvel_stage01_product_application_owns_entered(MarvelStage01ProductApplicationOwner*,MarvelNYStoryContext,MarvelStage01Id,MarvelStage01Id);
bool marvel_stage01_product_application_stage_loading_done(MarvelStage01ProductApplicationOwner*);
#endif
