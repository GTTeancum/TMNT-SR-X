#ifndef MARVEL_STAGE01_NATIVE_BOOT_SESSION_H
#define MARVEL_STAGE01_NATIVE_BOOT_SESSION_H
#include "marvel_stage01_native_logo_visual.h"
#include "marvel_stage01_native_opening_video.h"
#include "cooked_cutscene_actions_live.h"
/* Genuine source pre-input ContextManager bridge. The actual product
 * ContextManager owner still owns its global preload, resource registry,
 * queued fade and DoneLoading/message14. This bridge cannot declare
 * an unentered scoped video/logo/title screen to be a real context. */
typedef struct MarvelStage01NativeBootAuthority {
    void *ctx;
    bool (*owns_actual_global_boot)(void*,const MarvelSourceBootFrontendFields*,MarvelCookedBytes actual_engine,uint64_t generation);
    bool (*owns_initial_logo_entry)(void*,uint64_t actual,uint64_t original_source_ticket);
    bool (*owns_reached_transition)(void*,MarvelSourceBootKind from,uint64_t old_context,MarvelSourceBootKind to,uint64_t actual,uint64_t ticket);
    bool (*owns_actual_tick)(void*,uint64_t context,uint64_t visit,float dt);
    /* Original Context.Render DrawBox at actual source clear color, in
     * the actual current native render frame. No generated screenshot. */
    bool (*draw_original_context_base)(void*,uint64_t context,const uint8_t rgba[4]);
    /* Actual original full MainMenu.Init/Reset/registration, distinct
     * from readonly title artwork; no automatic title press or consent. */
    bool (*enter_actual_main_menu)(void*,uint64_t actual,uint64_t original_ticket,MarvelCookedBytes original_type);
} MarvelStage01NativeBootAuthority;
typedef struct MarvelStage01NativeBootSession {
    const MarvelStage01NativeBootAuthority *authority;
    const MarvelSourceBootFrontendOps *context_ops; /* actual original ContextManager/source global operations */
    MarvelSourceBootFrontendOps source_ops;
    const MarvelSourceBootFrontendFields *fields;
    MarvelCookedBytes engine;
    uint64_t generation,context,last_visit,logo_context,video_context;
    MarvelSourceLogoOwner logo;
    MarvelSourceOpeningVideoOwner opening;
    MarvelStage01NativeLogoVisual *logo_visual;
    MarvelStage01NativeOpeningVideo video;
    const MarvelStage01OriginalVideoSourceLease *video_source;
    const MarvelStage01NativeOpeningVideoOps *video_ops;
    MarvelOriginalFrontendAudio *audio_endpoint;
    const MarvelOriginalVideoAudioOps *video_audio_ops;
    MarvelNYCutFadeFX video_fade;
    float video_factor;
    MarvelSourceBootKind kind;
    /* In-flight exact reached source calls for independent actual audio
     * owner to authenticate (no arbitrary UI sound/playback request). */
    const char *logo_sound;
    bool logo_sound_playing,logo_sound_in_flight;
    unsigned media_call; /* 1 gain,2 mute,3 play,4 stop,5 dispose */
    float media_gain;
    bool media_mute,prepared,failed,logo_retired,video_retired,main_entered;
} MarvelStage01NativeBootSession;
bool marvel_stage01_native_boot_session_prepare(MarvelStage01NativeBootSession *,
    const MarvelStage01NativeBootAuthority *,const MarvelSourceBootFrontendOps *,
    const MarvelSourceBootFrontendFields *,MarvelCookedBytes engine,uint64_t source_generation);
bool marvel_stage01_native_boot_session_enter_logo(MarvelStage01NativeBootSession *,MarvelStage01NativeLogoVisual *,uint64_t actual_context,uint64_t original_source_ticket);
bool marvel_stage01_native_boot_session_tick(MarvelStage01NativeBootSession *,uint64_t actual_visit,float dt);
bool marvel_stage01_native_boot_session_draw(MarvelStage01NativeBootSession *);
bool marvel_stage01_native_boot_session_retire_logo(MarvelStage01NativeBootSession *);
bool marvel_stage01_native_boot_session_enter_video(MarvelStage01NativeBootSession *,const MarvelStage01OriginalVideoSourceLease *,
    const MarvelStage01NativeOpeningVideoOps *,MarvelOriginalFrontendAudio *,const MarvelOriginalVideoAudioOps *,uint64_t actual_context,uint64_t ticket);
bool marvel_stage01_native_boot_session_retire_video(MarvelStage01NativeBootSession *);
bool marvel_stage01_native_boot_session_enter_main(MarvelStage01NativeBootSession *,uint64_t actual_context,uint64_t ticket);
#endif
