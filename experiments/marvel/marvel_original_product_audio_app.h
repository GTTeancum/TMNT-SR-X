#ifndef MARVEL_ORIGINAL_PRODUCT_AUDIO_APP_H
#define MARVEL_ORIGINAL_PRODUCT_AUDIO_APP_H
#include "marvel_original_product_audio.h"
#include "marvel_original_boot_audio_messages.h"
#include "marvel_stage01_product_application_owner.h"
#include "marvel_stage01_product_paris_tick.h"
#include "marvel_product_multidash_owner.h"
/* Concrete normal product audio service composition. Source AppOwner, shared
 * global manager, true SDL preloader, native logical endpoint and exact
 * original outer scheduler must all be the same live product. No independent
 * AIN1 diagnostic promoted to normal startup. Unsupported later source
 * event/DSP requests remain explicit guards. */
typedef struct {
 void *ctx;
 /* Actual source creation/assignment of GameSoundEventInstance in the
  * current derived GameContextManager.Init before base Init. */
 bool (*owns_actual_event_class)(void*,const MarvelProductGlobalServices*,uint64_t);
 /* Actual nonboot current Context source request, only when reached. */
 bool (*reached_cinematic_request)(void*,MarvelCookedBytes,bool,bool,bool,int32_t);
 bool (*reached_music_stop)(void*,uint64_t,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,float);
 bool (*reached_music_replacement)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,MarvelCookedBytes,float,uint64_t*);
 bool (*qualify_music_replacement)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes,float);
 /* Same original MessageSystem singleton from early Save9 and
  * real LinkMessage, for all original source audio sends. */
 bool (*send_actual_global_audio_message)(void*,const MarvelOriginalAudioSourceMessage*);
 bool (*send_actual_postboot_audio_message)(void*,const MarvelOriginalAudioSourceMessage*);
 bool (*stop_actual_unreplayed_loop)(void*,const MarvelOriginalAudioSourceInstance*);
 bool (*owns_actual_noninitial_parameter)(void*,const MarvelOriginalAudioSourceParameter*,float);
} MarvelOriginalProductAudioAppOps;
typedef struct MarvelOriginalProductAudioApp {
 MarvelStage01ProductApplicationOwner *app;
 MarvelProductGlobalServices *globals;
 MarvelProductParisTick *paris;
 MarvelOriginalProductAudio *audio;
 MarvelOriginalBootAudioMessages global_messages;
 MarvelOriginalAudioContextSoundProperties sound_properties;
 const MarvelProductMultiDashOwner *derived_dash;
 uint64_t derived_visit;
 float derived_dt;
 MarvelOriginalBootAudioMessageOps actual_message_ops;
 MarvelOriginalProductAudioAppOps source;
 MarvelOriginalProductAudioConfig package;
 SDL_mutex *physical_source_lock; /* serialize actual source Loader music and outer mixer operations */
 uint64_t generation,menu_occurrences,last_outer,root_bus_attempts,root_bus_writes,root_bus_unavailable,scalar_updates,boot_null_music_stops,menu_unpublished_music,menu_unpublished_sfx,initial_music_volume_visits,initial_music_volume_song_writes,source_music_volume_updates;
 bool source_current_song_loop,music_volume_inflight,music_volume_initial;
 bool prepared,menu_bound,messages_bound,failed,context_prefix_storage,boot_config_bound;
} MarvelOriginalProductAudioApp;
/* Call from actual AppOwner prepare_boot_after_constructor, before actual
 * native BootRuntime prepare. The AppOwner later binds same audio eagerly
 * prepared storage to the actual boot (not a separate source singleton). */
bool marvel_original_product_audio_app_prepare(MarvelOriginalProductAudioApp*,MarvelStage01ProductApplicationOwner*,MarvelProductParisTick*,
 MarvelOriginalProductAudio*,const MarvelOriginalProductAudioConfig*,MarvelOriginalProductAudioAppOps,
 const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
/* Source-only actual original Initialize context-prefix storage after the
 * real Renderer.Init prefix. No BootRuntime or actual MainFlow/worker is
 * manufactured. Later bind same source manager once to actual boot config. */
bool marvel_original_product_audio_app_prepare_context_prefix(MarvelOriginalProductAudioApp*,MarvelStage01ProductApplicationOwner*,
 MarvelProductParisTick*,MarvelOriginalProductAudio*,const MarvelOriginalProductAudioConfig*,MarvelOriginalProductAudioAppOps);
bool marvel_original_product_audio_app_resume_context_prefix(MarvelOriginalProductAudioApp*,
 const MarvelStage01NativeBootRuntimeConfig*,MarvelStage01NativeBootRuntimeConfig*);
/* Before actual original Main.Reset title music source claim, not a
 * preview/context guess. May be prepared before first actual Flow entry. */
bool marvel_original_product_audio_app_bind_menu(MarvelOriginalProductAudioApp*);
/* At actual MessageSystem source constructor/first source global owner,
 * before source registration and actual first audio cue. */
bool marvel_original_product_audio_app_bind_messages(MarvelOriginalProductAudioApp*,uint64_t,MarvelOriginalBootAudioMessageOps);
/* Native actual GlobalServices/PreloadLeaves/Paris source callbacks. */
bool marvel_original_product_audio_app_select_class(void*,uint64_t*);
bool marvel_original_product_audio_app_owns_class(void*,uint64_t);
bool marvel_original_product_audio_app_worker_init(void*,uint64_t*);
bool marvel_original_product_audio_app_worker_owns(void*,uint64_t);
bool marvel_original_product_audio_app_menu_music(void*,const char*);
bool marvel_original_product_audio_app_menu_sound(void*,const char*);
bool marvel_original_product_audio_app_boot_stop_music(void*,float);
/* Original derived GameContextManager.Tick, after real base and MultiDash. */
bool marvel_original_product_audio_app_derived_tick(void*,uint64_t,float,const MarvelProductMultiDashOwner*);
bool marvel_original_product_audio_app_outer_tick(void*,uint64_t,float,bool,bool);
#endif
