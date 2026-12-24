#ifndef MARVEL_ORIGINAL_ENCOUNTER_AUDIO_RUNTIME_H
#define MARVEL_ORIGINAL_ENCOUNTER_AUDIO_RUNTIME_H
#include "marvel_original_audio_manager.h"
#include "marvel_original_audio_encounter_projection.h"
#include "marvel_original_audio_scalar_mix.h"
/* First actual original encounter sound routes. Borrow the actual source
 * AudioManager's shared native endpoint, never open a second device.
 * Real current actor/cinematic event and source notification owner
 * required before playback; a source Loading qualification is NOT Play. */
typedef struct {
    void*ctx;
    bool (*owns_live_audio_session)(void*,uint64_t);
    bool (*owns_live_native_endpoint)(void*,uint64_t);
    bool (*reached_source_event)(void*,const void*actual_actor,const MarvelOriginalAudioEvent*,int32_t);
    bool (*reached_source_tick)(void*,float,bool);
    bool (*read_volumes)(void*,MarvelOriginalAudioVolumes*);
    /* Caller owns the actual reached event's source bus/property graph;
     * unsupported active EQ/DSP remains guarded. Scalar test scope is
     * explicit, not qualification for full original FMOD behavior. */
    bool (*owns_actual_event_mix)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*);
    bool (*audio_random_index)(void*,unsigned,unsigned*);
    bool (*audio_random_unit)(void*,float*);
    bool (*source_game_random_unit)(void*,float*);
    bool (*before_sound)(void*,const MarvelOriginalAudioEvent*,int32_t);
    bool (*after_sound)(void*,const MarvelOriginalAudioEvent*,int32_t,uint32_t);
    bool (*qualify_stop)(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,bool,float,float*);
    bool (*claim_voice)(void*,uint64_t,int*);
    bool (*owns_voice)(void*,uint64_t,int);
    void (*release_voice)(void*,uint64_t,int);
} MarvelOriginalEncounterAudioOps;
typedef struct {
    const MarvelOriginalAudioCatalog*catalog;const MarvelOriginalAudioScalarMix*mix;
    const MarvelOriginalEncounterAudioOps*ops;MarvelOriginalEncounterProjection projection;
    MarvelOriginalAudioManager manager;MarvelOriginalAudioManagerOps manager_ops;
    MarvelOriginalAudioState*states;size_t state_capacity;
    int32_t pending_event,pending_player;const void*pending_actor;
    uint64_t source_occurrences;bool preview_only,prepared,failed;
} MarvelOriginalEncounterAudioRuntime;
bool marvel_original_encounter_audio_prepare(MarvelOriginalEncounterAudioRuntime*,const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioScalarMix*,
    const MarvelOriginalEncounterAudioOps*,MarvelOriginalAudioState*,size_t);
/* Separate authentic source CharacterSelect owner. Uses exact same
 * scalar native audio manager implementation and real source current
 * Animator/control event proof, never source Enemy route. */
bool marvel_original_preview_audio_prepare(MarvelOriginalEncounterAudioRuntime*,const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioScalarMix*,
    const MarvelOriginalEncounterAudioOps*,MarvelOriginalAudioState*,size_t);
bool marvel_original_encounter_audio_play(MarvelOriginalEncounterAudioRuntime*,const void*actual_actor,MarvelCookedBytes exact_source_event,int32_t);
bool marvel_original_encounter_audio_tick(MarvelOriginalEncounterAudioRuntime*,float actual_dt,bool actual_source_check_loops);
bool marvel_original_encounter_audio_retire(MarvelOriginalEncounterAudioRuntime*);
#endif
