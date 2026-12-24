#ifndef MARVEL_ORIGINAL_AUDIO_SCOPED_SFX_H
#define MARVEL_ORIGINAL_AUDIO_SCOPED_SFX_H
#include "marvel_original_audio_scalar_mix.h"
#include "marvel_original_audio_voice_curve.h"
#include "ndsp_xbox.h"
/* Actual source simple finite sound occurrence; scoped native PCM + exact
 * source time-lock/property curve and VCA scalar. Not complete FMOD DSP or
 * original AudioManager replacement. Owner may coexist with real music. */
typedef struct {
    void *ctx;
    bool (*observed_actual_play_sound)(void*,const MarvelOriginalAudioEvent*,int32_t source_player);
    bool (*before_source_start)(void*,const MarvelOriginalAudioEvent*,int32_t);
    bool (*after_source_start)(void*,const MarvelOriginalAudioEvent*,int32_t,uint32_t source_duration_frames);
    bool (*read_actual_source_volumes)(void*,MarvelOriginalAudioVolumes*);
    bool (*claim_voice)(void*,uint64_t,int*);
    bool (*owns_voice)(void*,uint64_t,int);
    void (*release_voice)(void*,uint64_t,int);
} MarvelOriginalScopedSfxOps;
typedef struct {
    const MarvelOriginalAudioCatalog*catalog;
    const MarvelOriginalAudioScalarMix*scalar;
    const MarvelOriginalVoiceCurves*curves;
    const MarvelOriginalScopedSfxOps*ops;
    MarvelOriginalAudioEvent event;
    MarvelOriginalAudioPlan plan;
    MarvelOriginalAudioVariant variant;
    MarvelOriginalAudioCurve curve;
    MarvelOriginalPcmOps pcm_ops;
    MarvelOriginalPcmStream stream;
    int channel;
    int32_t player;
    bool claimed,active,failed;
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
    bool logo_release_pending,logo_release_scheduled;
    TmnxSourcePCMRelease release;
#endif
} MarvelOriginalScopedSfx;
typedef struct {
    int32_t opaque_event;
    uint8_t event_guid[16];
    uint32_t physical_first,physical_end,actual_cursor,source_duration_frames;
    uint64_t completed_source_frames;
    bool playing,curve_applied,scalar_only,source_release_scheduled,source_release_completed;
} MarvelOriginalScopedSfxRecord;
bool marvel_original_scoped_sfx_start(MarvelOriginalScopedSfx*,const MarvelOriginalAudioCatalog*,const MarvelOriginalAudioScalarMix*,const MarvelOriginalVoiceCurves*,
    const MarvelOriginalScopedSfxOps*,MarvelCookedBytes exact_source_name,int32_t player);
bool marvel_original_scoped_sfx_tick(MarvelOriginalScopedSfx*,MarvelOriginalScopedSfxRecord*);
#ifdef TMNX_MARVEL_SOURCE_DSP_RELEASE
bool marvel_original_scoped_sfx_logo_release_request(MarvelOriginalScopedSfx*,int32_t original_source_index);
bool marvel_original_scoped_sfx_logo_release_update(MarvelOriginalScopedSfx*,uint64_t actual_source_dsp_update_clock);
#endif
bool marvel_original_scoped_sfx_close(MarvelOriginalScopedSfx*);
#endif
