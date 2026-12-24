#ifndef MARVEL_ORIGINAL_FRONTEND_OCCURRENCE_H
#define MARVEL_ORIGINAL_FRONTEND_OCCURRENCE_H
#include "marvel_stage01_source_frontend_flow.h"
#include "marvel_original_frontend_audio_owner.h"
/* Direct source callback gate shared with source AudioManager. Bind to
 * exact actual live product flow; it does not create source state or input. */
typedef struct {
    MarvelFrontendFlow *flow;
    MarvelOriginalFrontendAudio *audio;
    uint64_t last_occurrence;
} MarvelOriginalFrontendOccurrence;
bool marvel_original_frontend_occurrence_bind(MarvelOriginalFrontendOccurrence*,MarvelFrontendFlow*,MarvelOriginalFrontendAudio*);
bool marvel_original_frontend_occurrence_claim(void*,const char*,bool,MarvelCookedBytes);
#endif
