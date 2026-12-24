#ifndef MARVEL_ORIGINAL_AUDIO_PRODUCT_PRELOAD_H
#define MARVEL_ORIGINAL_AUDIO_PRODUCT_PRELOAD_H
#include "marvel_original_audio_init_owner.h"
#include "marvel_stage01_source_preload_worker.h"
typedef struct {
    MarvelOriginalAudioInitOwner *audio;
    MarvelSourcePreloadOwner *workers;
    void *ctx;
    /* Actual current global AudioManager singleton identity; source
     * constructor occurrence owned by product global services. */
    bool (*read_actual_manager_identity)(void*,const MarvelOriginalAudioInitOwner*,uint64_t*);
    uint64_t completion,actual_worker;
    bool prepared;
} MarvelOriginalAudioProductPreload;
bool marvel_original_audio_product_preload_prepare(MarvelOriginalAudioProductPreload*,MarvelOriginalAudioInitOwner*,MarvelSourcePreloadOwner*,
    void*,bool(*)(void*,const MarvelOriginalAudioInitOwner*,uint64_t*));
/* Direct actual worker predicate for MarvelOriginalAudioInitOps;
 * allows no independent diagnostic or unrelated source worker. */
bool marvel_original_audio_product_preload_current(void*,const MarvelOriginalAudioInitOwner*);
/* Direct Max MarvelProductPreloadLeavesOps.audio_init / owns_audio_init. */
bool marvel_original_audio_product_preload_init(void*,uint64_t*);
bool marvel_original_audio_product_preload_owns(void*,uint64_t);
#endif
