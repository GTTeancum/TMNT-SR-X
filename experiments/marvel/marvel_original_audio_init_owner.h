#ifndef MARVEL_ORIGINAL_AUDIO_INIT_OWNER_H
#define MARVEL_ORIGINAL_AUDIO_INIT_OWNER_H
#include "marvel_original_audio_description_source.h"
#include "marvel_original_frontend_audio_owner.h"
#include "cooked_boot_settings.h"
#include <stdatomic.h>
typedef enum {MARVEL_SOURCE_AUDIO_PLAYING=0,MARVEL_SOURCE_AUDIO_STOPPED=2} MarvelSourceAudioPlaybackState;
typedef struct {
    MarvelCookedBytes source_name,source_character_name,source_bubble_loc;
    bool game_sound_instance,parse_info_complete;
    uint32_t ordinal;
    int32_t category_index,native_handle;
    uint32_t callback_mask; /* original nonmusic callback2080 */
    float duration,chance,cooldown,parameter_value;
    atomic_uint chance_bits,cooldown_bits; /* audio worker settings publication */
    int32_t parameter_slot;
    uint32_t state; /* actual native logical source instance state */
    float cooldown_timer;
    bool initialized,settings_written,is_music,is_vo,is_loop,physical_requested,play_called_this_update,paused_on_start,onplay_pending;
} MarvelOriginalAudioSourceInstance;
typedef struct {
    MarvelOriginalAudioSourceParameter source;
    float value;
} MarvelOriginalAudioSourceGlobal;
typedef struct MarvelOriginalAudioInitOwner MarvelOriginalAudioInitOwner;
typedef struct {
    void *ctx;
    /* Actual Engine/ContextManager singleton and original worker Init
     * occurrence; no diagnostic caller can publish a normal source bit. */
    /* Optional preallocated native source resource storage before actual
     * original lazy AudioManager singleton ctor. Source calls still
     * require owns_actual_source_manager after true ctor/type selection. */
    bool (*owns_prepared_storage)(void*,const MarvelOriginalAudioInitOwner*,uint64_t,MarvelCookedBytes);
    bool (*owns_actual_source_manager)(void*,const MarvelOriginalAudioInitOwner*,uint64_t,MarvelCookedBytes);
    bool (*owns_actual_init_visit)(void*,const MarvelOriginalAudioInitOwner*);
    /* Actual backend creation (native frontend scalar endpoint preparation),
     * not permission to fabricate FMOD handles or mark silent ready. */
    /* Original Audio/SoundsSettings LoadContent after bank source Init. */
    bool (*load_actual_sound_settings)(void*,const MarvelOriginalAudioInitOwner*,MarvelCookedBytes);
    bool (*prepare_actual_endpoint)(void*,MarvelOriginalAudioInitOwner*,MarvelOriginalFrontendAudio*);
    bool (*owns_actual_endpoint)(void*,const MarvelOriginalAudioInitOwner*,const MarvelOriginalFrontendAudio*);
    /* Actual original setter occurrence. If a source physical event
     * uses an unimplemented parameter graph, callback must reject. */
    bool (*owns_actual_global_write)(void*,const MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioSourceParameter*,float,bool initial_volume);
    /* Actual reached physical playback state, never derived from
     * static duration or future event plan. */
    /* Product GameContextManager.Init selects GameSoundEventInstance
     * before AudioManager.Init. Actual derived ParseInfo runs after
     * original base event Init and before category append. Optional
     * only for explicit isolated base service diagnostic. */
    bool (*init_actual_game_sound_instance)(void*,const MarvelOriginalAudioInitOwner*,MarvelOriginalAudioSourceInstance*);
    bool (*read_actual_playback_state)(void*,const MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioSourceInstance*,uint32_t*);
} MarvelOriginalAudioInitOps;
struct MarvelOriginalAudioInitOwner {
    const MarvelOriginalAudioDescriptionSource *descriptions;
    MarvelOriginalFrontendAudio *frontend;
    const MarvelOriginalAudioInitOps *ops;
    MarvelCookedBytes engine_source;
    MarvelCookedBootEngineSettings engine;
    uint64_t generation;
    MarvelOriginalAudioSourceInstance *instances;
    size_t capacity,created,sfx,music,callbacks,settings_rows,settings_writes,parameter_rows,bank_visits,game_instances,bubble_instances;
    MarvelOriginalAudioSourceGlobal globals[8];
    size_t global_count,initial_volume_writes;
    MarvelOriginalAudioVolumes volumes;
    /* Audio.Init runs the actual source worker while initial Logo may
     * read the currently appended SFX prefix. Publish only completed
     * individual native logical source instances, not whole-catalog
     * presence, and keep the shared physical endpoint distinct. */
    atomic_uint published_events,published_sfx,published_music,endpoint_ready,source_initialized,manager_ready,failed_ready,game_active;
    bool prepared,initializing,initialized,failed;
};
/* Source AudioManagerBase ctor. Caller allocates stable actual native
 * event instance storage, original voice/DSP backend separate. */
bool marvel_original_audio_init_prepare(MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioDescriptionSource*,
    MarvelOriginalFrontendAudio*,MarvelCookedBytes engine_source,MarvelOriginalAudioSourceInstance*,size_t,const MarvelOriginalAudioInitOps*);
bool marvel_original_audio_init_worker(void*);
bool marvel_original_audio_init_owns(void*);
bool marvel_original_audio_init_read_volumes(void*,MarvelOriginalAudioVolumes*);
bool marvel_original_audio_init_sfx(MarvelOriginalAudioInitOwner*,int32_t,const MarvelOriginalAudioSourceInstance**);
/* Source SoundID.GetIndex lookup of the genuine currently appended
 * list. -1 means current source prefix genuinely lacks name, including
 * before any Audio.Init source bank row. No fake global audio wait. */
bool marvel_original_audio_init_find_current_sfx(MarvelOriginalAudioInitOwner*,const char*,int32_t*);
bool marvel_original_audio_init_find_current_sfx_bytes(MarvelOriginalAudioInitOwner*,MarvelCookedBytes,int32_t*);
bool marvel_original_audio_init_current_sfx(MarvelOriginalAudioInitOwner*,int32_t,const MarvelOriginalAudioSourceInstance**);
bool marvel_original_audio_init_endpoint_ready(MarvelOriginalAudioInitOwner*);
bool marvel_original_audio_init_prefix_endpoint(MarvelOriginalAudioInitOwner*);
bool marvel_original_audio_init_read_play_settings(MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioSourceInstance*,float*,float*);
bool marvel_original_audio_init_owns_prepared(MarvelOriginalAudioInitOwner*);
bool marvel_original_audio_init_is_playing(MarvelOriginalAudioInitOwner*,int32_t,bool*);
/* Actual source playback occurrence after a real native event start.
 * Must be called by source Play/OnPlay owner, not a metadata preflight. */
bool marvel_original_audio_init_begin_actual_onplay(MarvelOriginalAudioInitOwner*,size_t,int32_t);
bool marvel_original_audio_init_finish_actual_onplay(MarvelOriginalAudioInitOwner*,size_t);
bool marvel_original_audio_init_mark_actual_playback(MarvelOriginalAudioInitOwner*,size_t source_ordinal,int32_t native_handle);
/* Original AudioManagerBase.Tick before the manager is initialized may
 * visit the currently published source list. Stop callback must perform
 * actual source allowfadeout, not clear the carrier. Main thread only. */
bool marvel_original_audio_init_read_manager(void*,bool*,bool*);
bool marvel_original_audio_init_write_game_active(void*,bool);
bool marvel_original_audio_init_tick_instances(MarvelOriginalAudioInitOwner*,float,bool,void*,bool(*)(void*,const MarvelOriginalAudioSourceInstance*));
bool marvel_original_audio_init_note_loop_play(MarvelOriginalAudioInitOwner*,size_t);
/* Direct same-endpoint native state reader for the source playback
 * callback. It uses physical voice/queue state, not source duration.
 * Scope caller must own actual event/Message25/OnPlay occurrence. */
bool marvel_original_audio_init_read_frontend_playback(void*,const MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioSourceInstance*,uint32_t*);
bool marvel_original_audio_init_mark_frontend_event(MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioEvent*);
/* Derived original GameContextManager.InitializeSoundProperties after
 * base Tick and actual MultiDash Tick. Exact String.Contains ordinal
 * VOBubble, same existing SFX instances, no invented physical playback. */
typedef struct {
    MarvelOriginalAudioInitOwner *audio;
    void *ctx;
    bool (*owns_actual_visit)(void*,const MarvelOriginalAudioInitOwner*,uint64_t);
    uint64_t actual_visit;size_t inspected,writes;
    bool initialized_sound_properties;
} MarvelOriginalAudioContextSoundProperties;
bool marvel_original_audio_context_sound_properties_tick(MarvelOriginalAudioContextSoundProperties*,uint64_t);
bool marvel_original_audio_init_global(MarvelOriginalAudioInitOwner*,MarvelCookedBytes,float);
#endif
