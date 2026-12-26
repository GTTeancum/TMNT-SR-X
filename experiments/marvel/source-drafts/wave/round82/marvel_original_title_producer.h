#ifndef MARVEL_ORIGINAL_TITLE_PRODUCER_H
#define MARVEL_ORIGINAL_TITLE_PRODUCER_H
#include "marvel_original_frontend_audio_owner.h"
#include <SDL_atomic.h>
#include <SDL_mutex.h>
#include <SDL_thread.h>
/* Exact title physical producer; all ordinary fields are protected by the
 * SAME actual AudioApp physical_source_lock. Passive status/counters atomic
 * for native diagnostic reads. No source Game/Context tick on worker. */
enum { MARVEL_TITLE_PRODUCER_STARTING=1,MARVEL_TITLE_PRODUCER_RUNNING=2,
       MARVEL_TITLE_PRODUCER_STOPPING=3,MARVEL_TITLE_PRODUCER_JOINED=4,MARVEL_TITLE_PRODUCER_FAILED=5 };
typedef struct {
    SDL_mutex *lock;
    SDL_Thread *thread;
    SDL_threadID native_thread;
    MarvelOriginalFrontendAudio *frontend;
    MarvelOriginalScopedMusic *music;
    MarvelOriginalPcmTitlePin pin;
    uint64_t generation;
    SDL_atomic_t status,services,refills,stop,joined;
    bool joining;
} MarvelOriginalTitleProducer;
/* Caller holds actual App physical_source_lock; does not wait on worker.
 * Only after real original PressAnyButtonMusic Play publication. */
bool marvel_original_title_producer_start_locked(MarvelOriginalTitleProducer*,SDL_mutex*,MarvelOriginalFrontendAudio*,uint64_t);
/* Caller holds same lock. No wait, queue destruction or source Stop here. */
bool marvel_original_title_producer_stop_locked(MarvelOriginalTitleProducer*);
/* Caller MUST NOT hold lock. Joins actual stopped/failed producer, clears
 * stable pin and attached flag under lock, no queue clear or logical Stop. */
bool marvel_original_title_producer_join_stopped(MarvelOriginalTitleProducer*);
#endif
