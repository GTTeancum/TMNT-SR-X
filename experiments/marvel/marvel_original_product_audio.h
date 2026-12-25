#ifndef MARVEL_ORIGINAL_PRODUCT_AUDIO_H
#define MARVEL_ORIGINAL_PRODUCT_AUDIO_H
#include "marvel_original_audio_product_preload.h"
#include "marvel_original_audio_outer_tick.h"
#include "marvel_original_game_sound_instance.h"
#include "marvel_stage01_product_global_services.h"
#include "marvel_stage01_native_boot_runtime.h"
/* Actual global source audio. Native metadata storage prequalified,
 * original lazy manager and GameSoundEventInstance selected at actual
 * GameContextManager.Init; actual AudioManager.Init worker and endpoint. */
typedef struct {
    unsigned id;
    MarvelCookedBytes sound,character,loc;
    float original_duration;
    uint32_t source_event_ordinal;
} MarvelOriginalAudioSourceMessage;
typedef struct {
    void *ctx;
    bool (*owns_actual_boot_epoch)(void*,const MarvelProductGlobalServices*,uint64_t);
    bool (*owns_actual_audio_class_selection)(void*,const MarvelProductGlobalServices*,uint64_t);
    bool (*owns_actual_native_endpoint)(void*,uint64_t);
    bool (*owns_actual_manifest)(void*,const char*,MarvelCookedBytes,uint64_t);
    bool (*reached_menu_request)(void*,const char*,bool,MarvelCookedBytes);
    bool (*reached_cinematic_request)(void*,MarvelCookedBytes,bool,bool,bool,int32_t);
    bool (*reached_music_stop)(void*,uint64_t,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,float);
    bool (*reached_music_replacement)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,MarvelCookedBytes,float,uint64_t*);
    bool (*qualify_music_replacement)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes,float);
    /* Actual source MessageSystem, sender null, network flags false. */
    bool (*send_actual_audio_message)(void*,const MarvelOriginalAudioSourceMessage*);
    bool (*owns_outer_visit)(void*,uint64_t,float,bool,bool);
    bool (*attempt_actual_root_bus)(void*,bool,bool,float);
    bool (*stop_actual_unreplayed_loop)(void*,const MarvelOriginalAudioSourceInstance*);
    bool (*owns_actual_scalar_update)(void*,uint64_t);
    bool (*owns_actual_global_parameter)(void*,const MarvelOriginalAudioSourceParameter*,float,bool);
} MarvelOriginalProductAudioOps;
typedef struct {uint8_t sha[7][32],sound_settings_sha[32];} MarvelOriginalProductAudioConfig;
typedef struct MarvelOriginalProductAudio {
    MarvelProductGlobalServices *globals;MarvelSourcePreloadOwner *workers;
    MarvelStage01NativeBootRuntime *boot;
    MarvelOriginalProductAudioOps ops;MarvelOriginalProductAudioConfig config;
    MarvelCookedBytes manifest[7],source_settings;
    uint32_t *event_offsets;uint8_t *settings_storage;
    MarvelOriginalAudioCatalog catalog;MarvelOriginalAudioScalarMix mix;
    MarvelOriginalLayerCatalog layers;MarvelOriginalVoiceCurves curves;
    MarvelOriginalAudioIdentityOrder identities;MarvelOriginalAudioDescriptionSource descriptions;
    MarvelOriginalLogoOrder logo_order;
    MarvelOriginalAudioSourceInstance *instances;
    MarvelOriginalAudioInitOwner manager;MarvelOriginalFrontendAudio frontend;
    MarvelOriginalAudioInitOps init_ops;MarvelOriginalFrontendAudioOps frontend_ops;
    MarvelOriginalGameSoundInstanceOps game_ops;MarvelOriginalAudioProductPreload preload;
    MarvelOriginalAudioOuterTick outer;MarvelOriginalAudioOuterOps outer_ops;
    uint64_t generation,identity,event_class_identity;uint32_t pending_source_ordinal;
    size_t sound_messages,bubble_messages;
    bool prepared,failed,activated,source_class_selected,actual_settings_loaded,message_pending;
} MarvelOriginalProductAudio;
bool marvel_original_product_audio_current_config(MarvelOriginalProductAudioConfig*);
bool marvel_original_product_audio_prepare(MarvelOriginalProductAudio*,MarvelProductGlobalServices*,MarvelSourcePreloadOwner*,
    const MarvelOriginalProductAudioConfig*,MarvelOriginalProductAudioOps);
bool marvel_original_product_audio_bind_boot(MarvelOriginalProductAudio*,MarvelStage01NativeBootRuntime*);
bool marvel_original_product_audio_select_class(void*,uint64_t*);
bool marvel_original_product_audio_owns_class(void*,uint64_t);
bool marvel_original_product_audio_init_worker(void*,uint64_t*);
bool marvel_original_product_audio_owns_worker(void*,uint64_t);
bool marvel_original_product_audio_outer_tick(void*,uint64_t,float,bool,bool);
#endif
