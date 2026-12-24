#ifndef MARVEL_ORIGINAL_AUDIO_INIT_GUEST_PROBE_H
#define MARVEL_ORIGINAL_AUDIO_INIT_GUEST_PROBE_H
#include "marvel_original_audio_init_owner.h"
/* Genuine native isolated service worker proof, not original Paris preload
 * registration/ordinary source occurrence. Exclusive native endpoint. */
typedef struct {
    void *ctx;
    bool (*owns_exclusive_scope)(void*,uint64_t,MarvelCookedBytes,MarvelCookedBytes);
    volatile uint32_t *progress;
} MarvelOriginalAudioInitGuestOps;
typedef struct {
    uint32_t step,created,sfx,music,callbacks,settings_rows,settings_writes,initial_globals,bank_visits,parameters,worker_id;
    int32_t logo_before,logo_after;
    uint32_t physical_opens,output_callbacks,active_voices,source_samples,source_bytes;
    bool actual_worker_joined,actual_endpoint,actual_no_play,retired,diagnostic_only;
} MarvelOriginalAudioInitGuestRecord;
bool marvel_original_audio_init_guest_probe(MarvelOriginalAudioInitGuestRecord*,const MarvelOriginalAudioDescriptionSource*,
    const MarvelOriginalAudioScalarMix*,const MarvelOriginalLayerCatalog*,const MarvelOriginalVoiceCurves*,
    MarvelCookedBytes engine,MarvelCookedBytes menu,const MarvelOriginalAudioInitGuestOps*);
#endif
