#ifndef MARVEL_ORIGINAL_AUDIO_MANAGER_H
#define MARVEL_ORIGINAL_AUDIO_MANAGER_H
#include "marvel_original_audio_event_catalog.h"
#include "animdata.h"
typedef struct MarvelOriginalAudioManager MarvelOriginalAudioManager;
typedef struct {
    void*ctx;
    bool (*owns_manager)(void*,const MarvelOriginalAudioManager*);
    bool (*owns_shared_endpoint)(void*,uint64_t); /* actual other source AudioManager owns endpoint */
    /* Actual same source bus/VCA/DSP + property controller graph and
     * actual retained native resource. For unsupported effects/automation
     * return false: a static dB gain is NOT whole FMOD mixer parity. */
    bool (*owns_event_route)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*);
    /* Actual audio subsystem shuffle/random draws, not a gameplay RNG
     * substitute. Integer bounded inclusive for source SmartRandom;
     * actual internal source random modulation remains a separate visit. */
    bool (*random_index)(void*,unsigned,unsigned*);
    /* SoundEventInstance chance uses the actual ParisMath game RNG. */
    bool (*game_random_unit)(void*,float*);
    /* Source random-property evaluator: exact certified source fields and
     * mapping determine initial seek/pitch adjustments. If automation bit1
     * (VO curve), source property control stays in read_live_mix. */
    bool (*resolve_source_modulation)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,
        const MarvelOriginalAudioVariant*,uint32_t*first,float*pitch_semitones);
    /* Complete actual current source global mixer/VCA, effect and dynamic
     * gain owner; returned gains exclude independently verified static
     * source bus+instrument dB, which this manager applies. */
    bool (*read_live_mix)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,
        const MarvelOriginalAudioVariant*,const MarvelOriginalPcmStream*,float release_remaining,float release_total,float*left,float*right);
    /* Actual source per-frame authored property controller (e.g. VO
     * timeline curve); process this exact selected PCM block with source
     * sample clock. Never replace it with an approximate tick fade. */
    bool (*transform_source_pcm)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,
        const MarvelOriginalAudioVariant*,uint32_t sample_first,uint8_t*,uint32_t frames,unsigned channels);
    bool (*begin_stop)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,bool allow_fade,
        float requested_music_fade,float*actual_release_seconds);
    /* Original MessageSystem type25 before EventInstance.start; after
     * OnPlay source GameSoundEventInstance may emit speech bubble type29.
     * Duration from actual source event/variant, not placeholder timer. */
    bool (*before_start)(void*,const MarvelOriginalAudioEvent*,int32_t player);
    bool (*after_start)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,int32_t player,uint32_t source_clock_frames);
    bool (*claim_voice)(void*,uint64_t,int*);
    bool (*owns_voice)(void*,uint64_t,int);
    void (*release_voice)(void*,uint64_t,int);
} MarvelOriginalAudioManagerOps;
typedef struct {
    MarvelOriginalAudioEvent event;
    MarvelOriginalAudioPlan plan;
    MarvelOriginalAudioVariant variant;
    MarvelOriginalPcmStream stream;
    MarvelOriginalPcmOps pcm_ops;
    MarvelOriginalAudioManager*manager;
    float cooldown,release_remaining,release_total;
    uint32_t played_mask;
    int channel,last_variant;
    bool configured,renewed,playing,stopping;
} MarvelOriginalAudioState;
struct MarvelOriginalAudioManager {
    const MarvelOriginalAudioCatalog*catalog;
    const MarvelOriginalAudioManagerOps*ops;
    MarvelOriginalAudioState *states;
    size_t capacity,count;
    int32_t current_music,single_source_handle; /* optional independently qualified scoped event */
    char current_music_name[128];
    bool started,failed,hooks_bound,requested_music_loop,shared_endpoint;
};
bool marvel_original_audio_manager_init(MarvelOriginalAudioManager*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioManagerOps*,MarvelOriginalAudioState*,size_t);
bool marvel_original_audio_manager_init_shared(MarvelOriginalAudioManager*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioManagerOps*,MarvelOriginalAudioState*,size_t);
/* A separately retained actual single event source owner can avoid
 * allocating a native stream per unrelated catalog plan. Full manager
 * and source global catalog remain unchanged. */
bool marvel_original_audio_manager_init_shared_event(MarvelOriginalAudioManager*,const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioManagerOps*,MarvelOriginalAudioState*,size_t,int32_t exact_handle);
/* Install actual same manager for original v4 animation sound events.
 * Source controller operations below use the exact same native handles. */
bool marvel_original_audio_bind_hooks(MarvelOriginalAudioManager*);
bool marvel_original_audio_manager_ready(void*);
bool marvel_original_audio_sound_ready(MarvelOriginalAudioManager*,MarvelCookedBytes);
/* Exact v4 source audio qualification after live actor/Animator origin owner validates. */
bool marvel_original_audio_qualify_animation_sound(void*,const char*);
bool marvel_original_audio_sound_index(void*,MarvelCookedBytes,int32_t*);
bool marvel_original_audio_sound_looped(void*,MarvelCookedBytes,bool*);
bool marvel_original_audio_play_index(void*,int32_t,int32_t);
bool marvel_original_audio_play_sound(void*,MarvelCookedBytes,int32_t);
bool marvel_original_audio_play_loop(void*,int32_t);
bool marvel_original_audio_index_playing(void*,int32_t,bool*);
bool marvel_original_audio_sound_playing(void*,MarvelCookedBytes,bool*);
bool marvel_original_audio_play_music(void*,MarvelCookedBytes,bool,bool,float);
bool marvel_original_audio_music_playing(void*,bool*);
bool marvel_original_audio_stop_music(void*,float);
bool marvel_original_audio_update(MarvelOriginalAudioManager*,float,bool source_check_loops);
void marvel_original_audio_retire(MarvelOriginalAudioManager*);
#endif
