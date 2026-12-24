#ifndef MARVEL_STAGE01_SOURCE_AUDIO_GUEST_PREFLIGHT_H
#define MARVEL_STAGE01_SOURCE_AUDIO_GUEST_PREFLIGHT_H
#include "owned-load-local/marvel_stage01_source_admission.h"
#include "marvel_original_audio_guest_probe.h"
typedef struct {
    void*ctx;
    bool (*owns_exclusive_boot_audio_scope)(void*,const MarvelStage01SourceAdmission*,const MarvelOriginalAudioCatalog*);
    bool (*wait_actual_guest)(void*);
    volatile uint32_t*progress;
    volatile uint32_t*detail_progress; /* optional six words */
} MarvelStage01SourceAudioGuestOps;
typedef struct {
    uint32_t step;
    MarvelOriginalAudioVolumes original_diagnostic_volumes;
    MarvelOriginalAudioGuestProbeRecord playback;
    bool source_qualified,accepted;
} MarvelStage01SourceAudioGuestRecord;
bool marvel_stage01_source_audio_guest_preflight(MarvelStage01SourceAudioGuestRecord*,
    const MarvelStage01SourceAdmission*,const MarvelOriginalAudioCatalog*,const MarvelStage01SourceAudioGuestOps*,
    const char*approved_scalar_sha,const char*approved_layer_sha,uint32_t max_polls);
#endif
