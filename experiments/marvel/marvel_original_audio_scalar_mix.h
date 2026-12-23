#ifndef MARVEL_ORIGINAL_AUDIO_SCALAR_MIX_H
#define MARVEL_ORIGINAL_AUDIO_SCALAR_MIX_H
#include "marvel_original_audio_event_catalog.h"

/* Original effective global FMOD parameter values from actual source
 * AudioManager (Master, MUS with current cheat state, SFX, VO). Never
 * assume defaults if original SaveGame/settings owner already applied
 * a different value. AppVolume is the original actual game-active gate. */
typedef struct {float master,music,sfx,vo;bool game_active;} MarvelOriginalAudioVolumes;
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    MarvelCookedBytes manifest;
    uint32_t binding_offset[4],route_offset;
    uint64_t generation;
    bool accepted;
} MarvelOriginalAudioScalarMix;
typedef struct {
    float static_db,vca_db,scalar_gain,vca_gain;
    uint32_t vca_mask;
    /* Source scalar only: original EQ/filter/limiter, side-chain,
     * automation and complete source mixer remain distinct owner gates. */
    bool scalar_only;
} MarvelOriginalAudioScalarProjection;
bool marvel_original_audio_scalar_admit(MarvelOriginalAudioScalarMix*,const MarvelOriginalAudioCatalog*,
    MarvelCookedBytes,bool(*verify_source)(void*,uint64_t,MarvelCookedBytes),void*);
bool marvel_original_audio_scalar_project(const MarvelOriginalAudioScalarMix*,const MarvelOriginalAudioEvent*,
    const MarvelOriginalAudioPlan*,const MarvelOriginalAudioVolumes*,MarvelOriginalAudioScalarProjection*);
bool marvel_original_audio_scalar_route_gain(const MarvelOriginalAudioScalarMix*,uint32_t verified_source_mask,
    float verified_static_db,const MarvelOriginalAudioVolumes*,float*);
#endif
