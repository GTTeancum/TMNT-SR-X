#ifndef MARVEL_ORIGINAL_AUDIO_GUEST_PROBE_H
#define MARVEL_ORIGINAL_AUDIO_GUEST_PROBE_H
#include "marvel_original_audio_scoped_music.h"
#include "marvel_original_audio_smart_random.h"
/* Explicit isolated native source audio playback proof. Uses original event
 * waveforms, exact source scalar routes, original playlist/curve and
 * native actual endpoint output. Does NOT qualify title input, legal,
 * actual source game occurrence, or entire FMOD DSP. */
typedef struct {
    void *ctx;
    bool (*owns_exclusive_diagnostic_audio)(void*,uint64_t);
    bool (*read_source_diagnostic_volumes)(void*,MarvelOriginalAudioVolumes*);
    bool (*wait_actual_guest)(void*);
    volatile uint32_t *progress;
    volatile uint32_t *detail_progress; /* optional six actual reached substage words */
} MarvelOriginalAudioGuestProbeOps;
typedef struct {
    uint32_t step,polls,voices,finished,chosen_laugh,music_stage,pcm_stage,layer_stage,layer_pcm_stage,layer_row,layer_channel;
    uint64_t source_music_frames,source_music_wraps,source_layer_frames[4],actual_output_frames,actual_audible_frames;
    uint32_t callbacks,physical_opens,peak_voices;
    bool diagnostic_only,actual_native_playback,scalar_only,retired;
} MarvelOriginalAudioGuestProbeRecord;
bool marvel_original_audio_guest_probe(MarvelOriginalAudioGuestProbeRecord*,const MarvelOriginalAudioCatalog*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalLayerCatalog*,const MarvelOriginalAudioGuestProbeOps*,uint32_t max_polls);
#endif
