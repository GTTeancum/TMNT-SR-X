#ifndef MARVEL_ORIGINAL_AUDIO_ENCOUNTER_PROJECTION_H
#define MARVEL_ORIGINAL_AUDIO_ENCOUNTER_PROJECTION_H
#include "marvel_original_audio_event_catalog.h"
/* Exact first original Bug event property owner, with separately supplied
 * real audio-runtime uniform draws. Do not consume Scene/game Random.
 * Original source graph property ranges are proved; native waveform seek
 * quantizes to a bounded sample frame (not proprietary FMOD PRNG/rounding). */
typedef struct {
    const MarvelOriginalAudioCatalog*catalog;
    void*ctx;
    bool (*owns_source_audio_rng)(void*,uint64_t);
    bool (*source_audio_unit)(void*,float*);
} MarvelOriginalEncounterProjection;
bool marvel_original_encounter_projection_route(const MarvelOriginalEncounterProjection*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*);
bool marvel_original_encounter_projection_modulation(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,const MarvelOriginalAudioVariant*,uint32_t*,float*);
/* Actual independent source CharacterSelect preview route, never admitted
 * by the Enemy scoped route. */
bool marvel_original_preview_projection_route(const MarvelOriginalEncounterProjection*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*);
bool marvel_original_preview_projection_modulation(void*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,const MarvelOriginalAudioVariant*,uint32_t*,float*);
#endif
