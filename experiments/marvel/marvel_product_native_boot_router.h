#ifndef MARVEL_PRODUCT_NATIVE_BOOT_ROUTER_H
#define MARVEL_PRODUCT_NATIVE_BOOT_ROUTER_H
#include "marvel_product_native_outer_frame.h"
#include "marvel_product_frontend_disc_provider.h"
#include "marvel_product_main_boot_owner.h"
#include "marvel_original_product_audio_app_root.h"
/* Sole real NativeBootRuntimeOps route. Actual root-owned remaining source
 * phase leaves are explicit and mandatory, not fake boot progress. Native
 * outer/fixed/worker clocks, resource caches, renderer, normal Main,
 * local network and message bus use existing real owners directly. */
typedef struct MarvelProductNativeBootSource {
    void*ctx;
    bool (*owns_application)(void*,const MarvelStage01ProductApplicationOwner*);
    bool (*before_actual_load)(void*,const MarvelBootContextRequest*);
    bool (*tick_debug_prefix)(void*,float);
    bool (*tick_loading_overlays)(void*,float);
    bool (*tick_popup_gates)(void*,float,MarvelBootContextTickGates*);
    bool (*tick_dlc)(void*,float);
    bool (*pause_context)(void*);
    bool (*loading_animation_visible)(void*,bool);
    bool (*tick_cutscene_finished)(void*,uint64_t,bool*);
    bool (*reload_actual_asset_packs)(void*);
    bool (*set_received_game_sync)(void*,bool);
    bool (*prepare_actual_logo_content)(void*,MarvelStage01NativeLogoContent*,uint64_t);
    bool (*prepare_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t);
    bool (*owns_actual_video_source)(void*,const MarvelStage01OriginalVideoSourceLease*,uint64_t);
    bool (*retire_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t,uint64_t);
    bool (*finish_source_load)(void*,uint64_t,const MarvelBootContextRequest*);
    bool (*display_shader)(void*,uint64_t,bool);
    bool (*video_sampler)(void*,uint64_t,bool);
    bool (*save_loading)(void*,bool*);
    bool (*read_original_button_type)(void*,unsigned,const TmnxOriginalPadSample*,unsigned*,bool*);
} MarvelProductNativeBootSource;
typedef struct MarvelProductNativeBootRouter {
    const MarvelProductNativeBootSource *source;
    MarvelStage01ProductApplicationOwner *app;
    MarvelProductNativeOuterFrame *outer;
    MarvelProductBootRenderRegistration *render;
    MarvelProductBootWorkerOwner *workers;
    MarvelProductFrontendDiscProvider *disc;
    MarvelProductLocalServices *local;
    MarvelProductLocalNetwork *network;
    MarvelOriginalProductMessageSystem *messages;
    MarvelOriginalProductAudioAppRoot *audio;
    MarvelProductMainBootOwner *main;
    MarvelStage01NativeBootRuntimeOps ops;
    uint64_t current_worker,worker_enters,worker_suspends,worker_resumes,load_finishes,context_retires;
    SDL_threadID worker_thread;
    const char *worker_source_culture;
    bool prepared,worker_entered,worker_suspended,worker_affinity_skipped;
} MarvelProductNativeBootRouter;
/* Can prepare after constructor, before actual prepare_native_boot. Same
 * stable owners may be configured by AppOwner's post-ctor source callback.
 * Actual reached operations fully validate live ownership. */
bool marvel_product_native_boot_router_prepare(MarvelProductNativeBootRouter*,const MarvelProductNativeBootSource*,
    MarvelStage01ProductApplicationOwner*,MarvelProductNativeOuterFrame*,MarvelProductBootRenderRegistration*,MarvelProductBootWorkerOwner*,
    MarvelProductFrontendDiscProvider*,MarvelProductLocalServices*,MarvelProductLocalNetwork*,MarvelOriginalProductMessageSystem*,
    MarvelOriginalProductAudioAppRoot*,MarvelProductMainBootOwner*);
const MarvelStage01NativeBootRuntimeOps *marvel_product_native_boot_router_ops(const MarvelProductNativeBootRouter*);
#endif
