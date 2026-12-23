#ifndef MARVEL_ORIGINAL_AUDIO_SMART_RANDOM_H
#define MARVEL_ORIGINAL_AUDIO_SMART_RANDOM_H
#include "marvel_original_audio_layers.h"
#include "random.h"
/* Independent source-audio randomness; not gameplay ParisMath RNG.
 * Actual authored equal-weight source SmartRandom (shuffle) documented
 * behavior: random order, equal frequency, no immediate repeat for >=3.
 * First source occurrence selects uniformly from all four actual rows.
 * We do not claim the proprietary FMOD random generator bit sequence. */
typedef struct {
    const MarvelOriginalLayerCatalog *catalog;
    uint8_t event[16],playlist[16];
    unsigned count;
    uint32_t used;
    int last;
    Random independent;
    uint64_t generation,visits;
    bool prepared;
} MarvelOriginalSmartRandom;
/* Actual source session owns catalog and initializes this separate audio
 * generator from actual native operating system/time entropy. No hardcoded
 * source choice. Keep state live between repeated event occurrences. */
bool marvel_original_audio_smart_random_prepare(MarvelOriginalSmartRandom*,const MarvelOriginalLayerCatalog*,MarvelCookedBytes exact_name);
bool marvel_original_audio_smart_random_choose(MarvelOriginalSmartRandom*,const MarvelOriginalLayerPlan*,unsigned*);
#endif
