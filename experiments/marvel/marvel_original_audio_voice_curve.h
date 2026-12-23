#ifndef MARVEL_ORIGINAL_AUDIO_VOICE_CURVE_H
#define MARVEL_ORIGINAL_AUDIO_VOICE_CURVE_H
#include "marvel_original_audio_event_catalog.h"
#include "marvel_original_audio_curve.h"
/* Exact same source event route + single timed VO instrument, source curve
 * manifest accepted by actual converter authority. No implicit fallback to
 * unity or whole sample, no source bus DSP/actual AudioManager claim. */
typedef struct {
    const MarvelOriginalAudioCatalog *catalog;
    MarvelCookedBytes manifest;
    size_t count;
    bool accepted;
} MarvelOriginalVoiceCurves;
bool marvel_original_voice_curves_admit(MarvelOriginalVoiceCurves*,const MarvelOriginalAudioCatalog*,MarvelCookedBytes,
    bool(*verify_source_package)(void*,uint64_t,MarvelCookedBytes),void*);
bool marvel_original_voice_curve_bind(const MarvelOriginalVoiceCurves*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,
    const MarvelOriginalAudioVariant*,MarvelOriginalAudioCurve*);
/* Source timed VO fade uses timeline clock, not raw sample offset; actual
 * Beast/Beetle source may trim physical first samples. Native PCM callback
 * passes physical source first, and this function subtracts authored trim.
 * Scalar PCM transform only, full original FMOD bus chain separate. */
bool marvel_original_voice_curve_transform(const MarvelOriginalVoiceCurves*,const MarvelOriginalAudioEvent*,const MarvelOriginalAudioPlan*,
    const MarvelOriginalAudioVariant*,uint32_t physical_first,uint8_t*,uint32_t frames,unsigned channels);
#endif
