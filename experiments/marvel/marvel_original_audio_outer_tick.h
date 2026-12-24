#ifndef MARVEL_ORIGINAL_AUDIO_OUTER_TICK_H
#define MARVEL_ORIGINAL_AUDIO_OUTER_TICK_H
#include "marvel_original_frontend_audio_owner.h"
#include "marvel_original_encounter_audio_runtime.h"
#include "marvel_original_audio_init_owner.h"
/* Actual source Paris.Tick outer AudioManager.Tick occurrence only, not
 * a fixed Context step or an independent diagnostic timer. The retained
 * source-global owner supplies original AudioManagerBase state and
 * original initialized FMOD scalar endpoint. */
typedef struct {
    void *ctx;
    bool (*owns_outer_visit)(void*,uint64_t,float,bool,bool);
    bool (*read_actual_manager)(void*,bool*initialized,bool*game_active);
    bool (*write_original_game_active)(void*,bool);
    /* Actual root bus volume source command, only when Game.IsActive
     * changes. Source AppVolume is exact 1/0. */
    bool (*set_original_root_bus_volume)(void*,float);
    /* Real original StudioSystem.update occurrence after all source
     * SoundEventInstance.Tick visits and root bus application. */
    bool (*owns_studio_update)(void*,uint64_t);
    /* Original getBus("Bus:/") attempted on every outer tick, even
     * while bank initialization has not exposed a physical endpoint.
     * Report the genuine attempt/error and apply volume only if changed. */
    bool (*attempt_original_root_bus)(void*,bool endpoint_ready,bool changed,float);
    bool (*stop_actual_unreplayed_loop)(void*,const MarvelOriginalAudioSourceInstance*);
} MarvelOriginalAudioOuterOps;
typedef struct {
    MarvelOriginalFrontendAudio *frontend;
    MarvelOriginalAudioInitOwner *manager;
    MarvelOriginalEncounterAudioRuntime *scoped_events;
    const MarvelOriginalAudioOuterOps*ops;
    MarvelOriginalFrontendAudioRecord last;
    uint64_t outer,studio_updates,release_clock,release_context;
    bool prepared,failed,updating,studio_update_inflight;
} MarvelOriginalAudioOuterTick;
bool marvel_original_audio_outer_prepare(MarvelOriginalAudioOuterTick*,MarvelOriginalFrontendAudio*,MarvelOriginalEncounterAudioRuntime*,
    const MarvelOriginalAudioOuterOps*);
bool marvel_original_audio_outer_prepare_product(MarvelOriginalAudioOuterTick*,MarvelOriginalAudioInitOwner*,const MarvelOriginalAudioOuterOps*);
/* Adapt actual original Paris.Tick audio_tick callback; owner verifies
 * actual outer frame and actual source GameActive/FrameChanged. */
bool marvel_original_audio_outer_tick(void*,uint64_t,float,bool,bool);
/* Forward actual frontend ops release callback to the same live outer
 * source owner. Pending Stop retains actual origin context across a
 * source Context transition before source StudioSystem.update. */
bool marvel_original_audio_outer_reached_logo_release(void*,uint64_t,uint64_t);
bool marvel_original_audio_outer_reached_music_release(void*,uint64_t,uint64_t);
#endif
