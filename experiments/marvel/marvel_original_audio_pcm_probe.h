#ifndef MARVEL_ORIGINAL_AUDIO_PCM_PROBE_H
#define MARVEL_ORIGINAL_AUDIO_PCM_PROBE_H
#include "marvel_original_audio_event_catalog.h"
#include "ndsp_xbox.h"
typedef struct {
    uint8_t event_guid[16];
    uint32_t source_frames,pcm_frames,channels;
    float source_static_db;
    uint64_t audible_frames,output_frames;
    uint32_t callbacks,physical_opens;
    bool actual_source_pcm,completed;
} MarvelOriginalAudioPcmProbeRecord;
/* Scoped native source-waveform playback evidence, NOT production FMOD
 * route/effect/event parity. Actual isolated guest diagnostic owner must
 * hold exclusive audio backend and current source converter receipt. */
bool marvel_original_audio_pcm_probe(const MarvelOriginalAudioCatalog*,MarvelCookedBytes exact_name,
    uint32_t actual_max_polls,bool (*wait_actual_guest)(void*),void*,
    bool (*owns_exclusive_diagnostic_audio)(void*),
    MarvelOriginalAudioPcmProbeRecord*);
#endif
