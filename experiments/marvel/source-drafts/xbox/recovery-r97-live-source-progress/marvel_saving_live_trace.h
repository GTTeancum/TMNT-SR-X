#ifndef MARVEL_SAVING_LIVE_TRACE_H
#define MARVEL_SAVING_LIVE_TRACE_H
/* Passive source-thread progress. No extra source ownership/read/lock calls.
   Only a distinct opt-in diagnostic has these record words. */
#ifdef TMNX_MARVEL_SAVING_COLD_AUDIO_SOURCE
#include <stdint.h>
extern volatile uint32_t marvel_smoke_record[];
#define SVTRACE(slot,value) ((void)(marvel_smoke_record[(slot)]=(uint32_t)(value)))
#else
#define SVTRACE(slot,value) ((void)0)
#endif
#endif
