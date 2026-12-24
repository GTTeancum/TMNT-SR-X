#ifndef MARVEL_ORIGINAL_FRONTEND_AUDIO_OWNER_H
#define MARVEL_ORIGINAL_FRONTEND_AUDIO_OWNER_H
#include "cooked_boot_settings.h"
#include "marvel_original_audio_scoped_music.h"
#include "marvel_original_audio_layers.h"
#include "marvel_original_audio_smart_random.h"
#include "marvel_original_audio_scoped_sfx.h"
#include "marvel_original_logo_order.h"
/* Shared native scoped SOURCE audio owner for actual frontend/cinematic
 * occurrence. Real native endpoint, source event lookup, actual source
 * volume and callback owners. No stock sound fallback or full FMOD DSP
 * parity claim. Source title/Press event can coexist with live music. */
enum {MARVEL_FRONTEND_AUDIO_SLOTS=12,MARVEL_FRONTEND_SOURCE_LAYER_SAMPLES=32,MARVEL_FRONTEND_SOURCE_LAYER_BYTES=4*1024*1024};
typedef struct {
    void *ctx;
    bool (*owns_audio_session)(void*,uint64_t);
    bool (*owns_menu_source)(void*,MarvelCookedBytes,uint64_t);
    bool (*owns_native_endpoint)(void*,uint64_t);
    bool (*read_actual_source_volumes)(void*,MarvelOriginalAudioVolumes*);
    /* Actual current source frontend action/occurrence. Must verify the
     * reached typed source setting in the actual native Context/flow. */
    bool (*reached_menu_request)(void*,const char*setting,bool music,MarvelCookedBytes exact_event);
    /* Actual current typed cinematic/Scene sound/music occurrence. */
    bool (*reached_cinematic_request)(void*,MarvelCookedBytes name,bool music,bool loop,bool resume,int32_t player);
    /* Actual source LogoScreen current context/fade/timer/skip occurrence.
     * source_index is original Master order, never an opaque native handle. */
    bool (*reached_logo_request)(void*,uint64_t,const char*,bool stop,int32_t player,bool fade,int32_t source_index);
    /* Actual source allow-fadeout release owner for a still-playing event.
     * Must prove/perform original release, not immediate clear or no-op.
     * Absent callback guards early/active original logo stop. */
    /* Source AudioManager.Update reached after Stop state4; proves actual
     * scalar mixer clock and original unmodulated release completion. */
    bool (*reached_logo_release_update)(void*,uint64_t actual_context,uint64_t source_update_clock);
    /* Actual original StopMusic(float) occurrence (source ultimately
     * calls Stop(true), logical current song null immediately). Scope
     * callback must qualify actual original unmodulated scalar graph. */
    bool (*reached_music_stop)(void*,uint64_t,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,float);
    bool (*reached_music_release_update)(void*,uint64_t,uint64_t);
    bool (*begin_logo_release)(void*,uint64_t,const MarvelOriginalAudioEvent*,int32_t source_index,MarvelOriginalScopedSfx*);
    /* Real original source SoundEventInstance callbacks/MessageSystem
     * type25 and source OnPlay including VO loc/speech. */
    bool (*before_source_sound)(void*,const MarvelOriginalAudioEvent*,int32_t);
    bool (*after_source_sound)(void*,const MarvelOriginalAudioEvent*,int32_t,uint32_t source_duration);
    /* Reached source PlayMusic different-song calls actual StopMusic(.2).
     * True only after source release/stop owner qualifies this scalar scope
     * (no fake fade timer for unknown event DSP tail). */
    bool (*qualify_music_replacement)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes,float original_stop_argument);
    /* Exact reached internal PlayMusic -> StopMusic(.2) event, with
     * genuine source requesting context. Old stable voice release and
     * new stable voice may coexist. No third concurrent song supported. */
    bool (*reached_music_replacement)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,MarvelCookedBytes,float,uint64_t*);
    /* Real source music-specific marker + message/callback owner. The
     * scalar diagnostic may omit both, never the actual product route. */
    bool (*before_source_music)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes);
    bool (*after_source_music)(void*,const MarvelOriginalAudioEvent*,MarvelCookedBytes,uint32_t);
} MarvelOriginalFrontendAudioOps;
typedef struct {
    int32_t handle;
    MarvelOriginalLayeredScope*layer;
    MarvelOriginalScopedSfx*simple;
    bool playing;
    uint64_t logo_stop_context; /* exact source occurrence retained through next outer update */
} MarvelOriginalFrontendSoundSlot;
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    const MarvelOriginalAudioScalarMix *mix;
    const MarvelOriginalLayerCatalog *layers;
    const MarvelOriginalVoiceCurves *curves;
    const MarvelOriginalFrontendAudioOps *ops;
    MarvelCookedBytes menu_source;
    MarvelCookedBootMenuSettings menu;
    MarvelOriginalScopedMusic music,music_alt; /* stable native queue addresses, never copied while live */
    MarvelOriginalScopedMusic *current_music,*retiring_music;
    MarvelOriginalPcmFileLease music_files[4];
    size_t music_file_count;
    MarvelOriginalScopedMusicOps music_ops;
    MarvelOriginalLayerOps layer_ops;
    MarvelOriginalScopedSfxOps sfx_ops;
    MarvelOriginalSmartRandom title_random;
    MarvelOriginalFrontendSoundSlot sounds[MARVEL_FRONTEND_AUDIO_SLOTS];
    uint32_t voice_mask;
    uint64_t music_stop_context; /* original logical StopMusic; physical release may remain */
    /* Actual source layered UI sample data admitted before music starts;
     * no synchronous rehash of source files while another voice runs. */
    MarvelOriginalPcmResident layer_samples[MARVEL_FRONTEND_SOURCE_LAYER_SAMPLES];
    size_t layer_sample_count,layer_sample_bytes;
    MarvelCookedBytes pending;
    int32_t pending_player;
    bool pending_music,pending_loop,pending_resume,pending_live,backend,prepared,failed;
} MarvelOriginalFrontendAudio;
typedef struct {
    MarvelOriginalScopedMusicRecord music,retiring_music;
    size_t live_sound_events,live_sfx_voices;
    uint64_t completed_music_frames;
    bool music_live,retiring_music_live,scalar_only;
} MarvelOriginalFrontendAudioRecord;
bool marvel_original_frontend_audio_prepare(MarvelOriginalFrontendAudio*,const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioScalarMix*,
    const MarvelOriginalLayerCatalog*,const MarvelOriginalVoiceCurves*,MarvelCookedBytes menu,const MarvelOriginalFrontendAudioOps*);
/* Direct adapters for actual MarvelFrontendFlowOps. Caller forwards its
 * real broader context to this source-owned audio subobject. */
bool marvel_original_frontend_audio_setting(const MarvelOriginalFrontendAudio*,const char*,bool*,MarvelCookedBytes*);
bool marvel_original_frontend_audio_menu_music(void*,const char*exact_source_setting);
bool marvel_original_frontend_audio_menu_sound(void*,const char*exact_source_setting);
bool marvel_original_frontend_audio_cinematic_music(MarvelOriginalFrontendAudio*,MarvelCookedBytes exact_source_name,bool loop,bool resume);
bool marvel_original_frontend_audio_cinematic_sound(MarvelOriginalFrontendAudio*,MarvelCookedBytes exact_source_name,int32_t player);
bool marvel_original_frontend_audio_cinematic_sound_index(MarvelOriginalFrontendAudio*,int32_t opaque_handle,int32_t player);
bool marvel_original_frontend_audio_sound_looped(MarvelOriginalFrontendAudio*,MarvelCookedBytes,bool*);
bool marvel_original_frontend_audio_sound_playing(MarvelOriginalFrontendAudio*,MarvelCookedBytes,bool*);
bool marvel_original_frontend_audio_music_playing(MarvelOriginalFrontendAudio*,bool*);
const MarvelOriginalScopedMusic*marvel_original_frontend_audio_current_music(const MarvelOriginalFrontendAudio*);
bool marvel_original_frontend_audio_logo_play(MarvelOriginalFrontendAudio*,const MarvelOriginalLogoOrder*,uint64_t actual_context,const char*,int32_t player);
bool marvel_original_frontend_audio_logo_stop(MarvelOriginalFrontendAudio*,const MarvelOriginalLogoOrder*,uint64_t actual_context,const char*,bool fade);
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
bool marvel_original_frontend_audio_cinematic_stop_music(MarvelOriginalFrontendAudio*,uint64_t actual_context,float original_fade_argument);
bool marvel_original_frontend_audio_pending_music_context(const MarvelOriginalFrontendAudio*,uint64_t*,bool*);
bool marvel_original_frontend_audio_music_release_update(MarvelOriginalFrontendAudio*,uint64_t,uint64_t);
bool marvel_original_frontend_audio_pending_logo_context(const MarvelOriginalFrontendAudio*,uint64_t*,bool*);
bool marvel_original_frontend_audio_logo_release_update(MarvelOriginalFrontendAudio*,uint64_t actual_context,uint64_t actual_clock);
#endif
bool marvel_original_frontend_audio_sound_index(MarvelOriginalFrontendAudio*,MarvelCookedBytes,int32_t*);
bool marvel_original_frontend_audio_index_playing(MarvelOriginalFrontendAudio*,int32_t,bool*);
bool marvel_original_frontend_audio_tick(MarvelOriginalFrontendAudio*,MarvelOriginalFrontendAudioRecord*);
/* Actual same source endpoint and native voice leases for later context
 * event runtime. No ownership of frontend music channel2 transferred,
 * no second ndspInit/Exit. Source frontend owner must outlive borrower. */
bool marvel_original_frontend_audio_shared_endpoint(void*,uint64_t);
bool marvel_original_frontend_audio_shared_claim(void*,uint64_t,int*);
bool marvel_original_frontend_audio_shared_voice(void*,uint64_t,int);
void marvel_original_frontend_audio_shared_release(void*,uint64_t,int);
bool marvel_original_frontend_audio_retire(MarvelOriginalFrontendAudio*);
#endif
