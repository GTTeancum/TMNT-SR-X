#ifndef MARVEL_ORIGINAL_PRODUCT_AUDIO_APP_ROOT_H
#define MARVEL_ORIGINAL_PRODUCT_AUDIO_APP_ROOT_H
#include "marvel_original_product_audio_app.h"
#include "marvel_original_product_message_system.h"
#include "marvel_product_global_provider.h"

/* Normal source application AudioManager registration, after the genuine
 * Paris constructor using its existing MessageSystem and exact root owners.
 * This is not AIN1 and does not launch a separate audio worker or endpoint.
 * GameContextManager.Init performs the original actual class assignment,
 * then the actual source preloader owns AudioManager.Init. */
typedef struct MarvelOriginalProductAudioAppRoot {
    MarvelStage01ProductApplicationOwner *app;
    MarvelProductGlobalProvider *provider;
    MarvelOriginalProductAudioApp *audio_app;
    MarvelOriginalProductAudio *audio;
    MarvelOriginalProductMessageSystem *messages;
    MarvelProductParisTick *paris;
    const MarvelOriginalGameSoundInstanceOps *actual_game_sound_factory;
    MarvelOriginalProductAudioConfig config;
    const char *source_class;
    unsigned source_class_type_def,source_context_init_method;
    uint64_t generation,messages_identity,class_identity,first_source_manager;
    bool prepared,class_assigned,failed,context_prefix_storage,boot_config_bound;
} MarvelOriginalProductAudioAppRoot;

/* Invoke inside actual AppOwner.prepare_boot_after_constructor, with the
 * already configured actual MainFlow, actual ParisTick storage, and actual
 * BootRuntimeConfig. Application owner itself subsequently binds existing
 * MessageSystem/Audio to the same BootRuntime. */
bool marvel_original_product_audio_app_root_prepare(MarvelOriginalProductAudioAppRoot*,MarvelStage01ProductApplicationOwner*,
    MarvelProductParisTick*,const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
/* Actual original Initialize ContextManager prefix after genuine Renderer
 * prefix, no BootRuntime/endpoint or MainMenu tree constructed yet. */
bool marvel_original_product_audio_app_root_prepare_context_prefix(MarvelOriginalProductAudioAppRoot*,MarvelStage01ProductApplicationOwner*,MarvelProductParisTick*);
bool marvel_original_product_audio_app_root_resume_context_prefix(MarvelOriginalProductAudioAppRoot*,
 const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
/* Actual current package only, from the same early prefix-created
 * logical owner. This authenticates the current logo/video manifests
 * through the original content loaders at each reached visit; no second
 * owner or SDL endpoint is opened here. */
bool marvel_original_product_audio_app_root_current_boot_config(MarvelOriginalProductAudioAppRoot*,MarvelStage01NativeBootRuntimeConfig*);
/* Use during actual AppOwner.prepare_boot_after_constructor, before binding
 * provider source/BootRuntime and after preparing the same MainFlow. Validates
 * the source caller passed the identical current approved package. */
bool marvel_original_product_audio_app_root_resume_current(MarvelOriginalProductAudioAppRoot*,
 const MarvelProductGlobalServices*,const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
typedef struct MarvelOriginalProductAudioBootReceipt {
    uint64_t source_class,manager,worker,worker_completion;
    uint32_t published_source_events,outer_source_updates;
    bool endpoint_ready,source_initialized,worker_finished,worker_source_complete,physical_endpoint,failed;
} MarvelOriginalProductAudioBootReceipt;
/* Snapshot actual source state from normal root only, never a source
 * preload claim. Worker completion is read only after actual SDL worker
 * publishes its terminal state. */
bool marvel_original_product_audio_app_root_boot_receipt(MarvelOriginalProductAudioAppRoot*,MarvelOriginalProductAudioBootReceipt*);
/* Exact root leaf adapters for parent context-owning callbacks. */
bool marvel_original_product_audio_app_root_worker_init(void*,uint64_t*);
bool marvel_original_product_audio_app_root_worker_owns(void*,uint64_t);
bool marvel_original_product_audio_app_root_menu_music(void*,const char*);
bool marvel_original_product_audio_app_root_menu_sound(void*,const char*);
/* Original SoundID.GetIndex -> actual current SFX.IsLoop, even pre-Init. */
bool marvel_original_product_audio_app_root_read_sound_looped(void*,MarvelCookedBytes,bool*);
bool marvel_original_product_audio_app_root_fade_music(void*,float);
bool marvel_original_product_audio_app_root_outer_tick(void*,uint64_t,float,bool,bool);
bool marvel_original_product_audio_app_root_derived_tick(void*,uint64_t,float,const MarvelProductMultiDashOwner*);
bool marvel_original_product_audio_app_root_video_mix(void*,bool*,float*,float*,float*);
bool marvel_original_product_audio_app_root_language0(void*);
bool marvel_original_product_audio_app_root_boot_done14(void*);
bool marvel_original_product_audio_app_root_saving_hud0(void*,const MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
bool marvel_original_product_audio_app_root_owns_saving_hud0(void*,const MarvelProductBootOverlays*,const MarvelBootOverlayTree*);
bool marvel_original_product_audio_app_root_player_2_1(void*,const MarvelProductPlayerSaveRegistry*,const MarvelSourcePlayerManager*,uint64_t);
bool marvel_original_product_audio_app_root_owns_player_2_1(void*,const MarvelProductPlayerSaveRegistry*,const MarvelSourcePlayerManager*,uint64_t);
#endif
