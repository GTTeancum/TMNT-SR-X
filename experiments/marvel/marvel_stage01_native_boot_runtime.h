#ifndef MARVEL_STAGE01_NATIVE_BOOT_RUNTIME_H
#define MARVEL_STAGE01_NATIVE_BOOT_RUNTIME_H
#include "marvel_stage01_source_global_boot_order.h"
#include "marvel_stage01_native_boot_registry.h"
#include "marvel_stage01_native_boot_load_worker.h"
#include "marvel_stage01_native_boot_input.h"
#include "marvel_stage01_native_boot_audio_bridge.h"
#include "marvel_stage01_native_logo_content.h"
#include <SDL_mutex.h>
#include "marvel_ny_native_context_owner.h"
/* Original native pre-title boot runtime composition. Actual source global
 * service owners/platform/render/native mutable MainMenu implementation
 * remain required; no diagnostic scene/readonly title is accepted. */
typedef struct MarvelStage01NativeBootRuntimeOps {
    void *ctx;
    /* Exact original individual service operations & live global source
     * ownership. INITIAL_CONTEXT visit is owned by composite below. */
    MarvelSourceGlobalBootOps global;
    /* Exact actual source external operations, not optional no-ops. */
    bool (*fade_music)(void*,float);
    bool (*tick_debug_prefix)(void*,float);
    bool (*tick_loading_overlays)(void*,float);
    bool (*tick_popup_gates)(void*,float,MarvelBootContextTickGates*);
    bool (*tick_dlc)(void*,float);
    bool (*pause_context)(void*);
    bool (*owns_frame)(void*,uint64_t,float);
    bool (*loading_animation_visible)(void*,bool);
    bool (*send_message14)(void*);
    bool (*tick_cutscene_finished)(void*,uint64_t,bool*);
    bool (*network_set_channel)(void*,unsigned);
    /* Exact original LoadContext worker prelude/tail, actual content and
     * global preload/network/asset-pack owners. Source typed locale en-US,
     * thread type2 and real _suspendGlobalLoading bit, no fake readiness. */
    bool (*before_actual_load)(void*,const MarvelBootContextRequest*);
    bool (*source_worker_enter)(void*,uint64_t worker);
    bool (*suspend_global_loading)(void*,bool source_value);
    bool (*reload_asset_packs_if_needed)(void*);
    bool (*set_received_game_sync)(void*,bool source_value);
    bool (*create_context_content)(void*,const MarvelBootContextRequest*);
    /* Genuine product shared source Logo resource owner metadata only.
       Legacy independent native media scope retains its existing path. */
    bool (*prepare_actual_logo_content)(void*,MarvelStage01NativeLogoContent*,uint64_t);
    bool (*prepare_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t);
    bool (*owns_actual_video_source)(void*,const MarvelStage01OriginalVideoSourceLease*,uint64_t);
    bool (*retire_actual_video_source)(void*,MarvelStage01OpeningVideoProofOwner*,uint64_t,uint64_t completed_frame);
    bool (*finish_source_load)(void*,uint64_t actual_context,const MarvelBootContextRequest*);
    bool (*display_shader)(void*,uint64_t,bool);
    bool (*video_sampler)(void*,uint64_t,bool);
    bool (*save_loading)(void*,bool*);
    bool (*video_mix)(void*,bool*,float*,float*,float*);
    bool (*read_original_button_type)(void*,unsigned,const TmnxOriginalPadSample*,unsigned*,bool*);
    /* Native GPU source frame and actual original ContentManager retirement. */
    bool (*owns_texture_update)(void*,uint64_t);
    bool (*owns_texture_retired)(void*,uint64_t);
    bool (*logo_geometry)(void*,uint64_t,MarvelStage01NativeLogoGeometry*);
    bool (*video_geometry)(void*,uint64_t,float*,float*);
    bool (*draw_context_clear)(void*,uint64_t,const uint8_t[4]);
    bool (*read_completed_frame)(void*,uint64_t*);
    bool (*owns_logo_content_retired)(void*,const MarvelStage01NativeLogoContent*,uint64_t);
    bool (*context_content_retired)(void*,MarvelSourceBootKind,uint64_t,const void*);
    /* Actual native mutable MainMenu ContextInfo source owner. */
    bool (*allocate_main)(void*,const void**);
    bool (*enter_main)(void*,uint64_t,uint64_t,MarvelCookedBytes,const void*,MarvelStage01NativeBootRegistry*);
    bool (*owns_main_ready)(void*,uint64_t,const void*);
    bool (*main_fade_in)(void*,uint64_t,const void*);
    bool (*main_tick)(void*,uint64_t,uint64_t,float,const void*);
    bool (*main_draw)(void*,uint64_t,const void*);
} MarvelStage01NativeBootRuntimeOps;
typedef struct MarvelStage01NativeBootRuntimeConfig {
    const char *logo_anim_manifest,*logo_texture_manifest,*video_manifest;
    uint8_t logo_anim_sha[32],logo_texture_sha[32],video_sha[32];
    MarvelOriginalFrontendAudio *audio;
    MarvelOriginalAudioInitOwner *audio_init;
    const MarvelOriginalLogoOrder *logo_order;
} MarvelStage01NativeBootRuntimeConfig;
typedef struct MarvelStage01NativeBootRuntime {
    const MarvelStage01NativeBootRuntimeOps *ops;
    MarvelStage01NativeBootRuntimeConfig config;
    MarvelSourceGlobalBootOrder global;
    MarvelSourceGlobalBootOps global_ops;
    MarvelBootContextManager manager;
    MarvelBootContextManagerOps manager_ops;
    MarvelStage01NativeBootSession session;
    MarvelStage01NativeBootAuthority authority;
    MarvelSourceBootFrontendOps source_ops;
    MarvelStage01NativeBootRegistry registry;
    MarvelStage01NativeBootRegistryOps registry_ops;
    MarvelStage01NativeBootLoadWorker worker;
    MarvelStage01NativeBootLoadOps worker_ops;
    MarvelStage01NativeBootInput input;
    MarvelStage01NativeBootInputOps input_ops;
    MarvelStage01NativeBootAudioBridge audio;
    MarvelStage01NativeLogoContent logo_content;
    MarvelStage01OpeningVideoProofOwner video_proof;
    MarvelStage01NativeLogoVisualOps logo_ops;
    MarvelStage01NativeOpeningVideoOps video_ops;
    uint64_t generation,*serial,initial_ticket;
    SDL_mutex *fade_mutex;
    struct MarvelProductContextState *source_context_state;
    SDL_atomic_t failed;
    /* Readonly diagnostic last reached original LoadContext operation;
       atomic publication by actual worker, no lifecycle authority. */
    SDL_atomic_t source_loader_progress;
    /* Exact diagnostic inside original LoadContext wait, source
       context/worker proof and actual Pool preload bit4 getter. */
    SDL_atomic_t source_loader_wait_gate;
    SDL_atomic_t source_loader_inner_gate; /* exact phase10 first failed predicate */
    bool prepared,queued,handed_off;
} MarvelStage01NativeBootRuntime;
/* Exact currently independently approved source-native package digests.
 * Caller supplies real shared source AudioManager endpoint/MLGO owner;
 * helper does not init or claim either. Other exact approved conversion
 * generations can explicitly supply their own config. */
bool marvel_stage01_native_boot_current_config(MarvelStage01NativeBootRuntimeConfig*,MarvelOriginalAudioInitOwner*,const MarvelOriginalLogoOrder*);
bool marvel_stage01_native_boot_runtime_prepare(MarvelStage01NativeBootRuntime*,const MarvelStage01NativeBootRuntimeOps*,
    const MarvelStage01NativeBootRuntimeConfig*,MarvelCookedBytes actual_engine,MarvelCookedBytes actual_game,uint64_t generation,uint64_t *durable_serial);
bool marvel_stage01_native_boot_runtime_start(MarvelStage01NativeBootRuntime*);
bool marvel_stage01_native_boot_runtime_finish_init(MarvelStage01NativeBootRuntime*,bool*);
bool marvel_stage01_native_boot_runtime_tick(MarvelStage01NativeBootRuntime*,uint64_t actual_visit,float dt);
/* Actual registered source context draw only; outer product renderer owns
 * source loading overlays/ContextManager FadeFX and actual render order. */
bool marvel_stage01_native_boot_runtime_draw_context(MarvelStage01NativeBootRuntime*);
/* At actual original MainMenu loaded/fade complete edge only, transfer
 * exclusive native ContextFade ownership to actual registered Story
 * frontend owner. Does not press title, select roster or accept consent. */
bool marvel_stage01_native_boot_runtime_handoff_main(MarvelStage01NativeBootRuntime*,MarvelNYNativeContextOwner*);
/* Failed source load may still have an actual native thread to join;
 * retire only its real completed worker, never synthesize success. */
bool marvel_stage01_native_boot_runtime_drain_failed(MarvelStage01NativeBootRuntime*);
/* Exact source global ContextManager FadeFX snapshot for outer native
 * renderer, synchronized against source Loader Init RequestFadeIn. */
typedef struct MarvelStage01NativeBootFadeSnapshot {unsigned state;float intensity;uint8_t rgba[4];} MarvelStage01NativeBootFadeSnapshot;
bool marvel_stage01_native_boot_runtime_read_fade(MarvelStage01NativeBootRuntime*,MarvelStage01NativeBootFadeSnapshot*);
/* Forward actual Wave FrontendAudioOps.reached_logo_request to this. */
bool marvel_stage01_native_boot_runtime_reached_logo(void*,uint64_t,const char*,bool,int32_t,bool,int32_t);
#endif
