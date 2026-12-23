#ifndef MARVEL_COOKED_DEFLATE_H
#define MARVEL_COOKED_DEFLATE_H
#include "cooked_scene_read.h"

typedef enum MarvelCookedInflateStatus {
    MARVEL_COOKED_INFLATE_OK,MARVEL_COOKED_INFLATE_INPUT,
    MARVEL_COOKED_INFLATE_LIMIT,MARVEL_COOKED_INFLATE_INVALID,
    MARVEL_COOKED_INFLATE_BACKEND
} MarvelCookedInflateStatus;
typedef bool (*MarvelCookedPull)(void *,void *into,size_t capacity,size_t *count);
/* Reader returns zero only on EOF. Callers give the owned decompressed-byte
 * storage and explicit budget; no temp directory or copied media required.
 * Uses standard raw DEFLATE, not a key, wrapper bypass or asset conversion. */
MarvelCookedInflateStatus marvel_cooked_inflate(MarvelCookedPull,void *,
                                                uint8_t *out,size_t capacity,
                                                uint8_t *staging,size_t staging_bytes,
                                                MarvelCookedBytes *decoded);
typedef enum {
    MARVEL_INFLATE_REASON_ARGUMENT,
    MARVEL_INFLATE_REASON_INIT,
    MARVEL_INFLATE_REASON_READ,
    MARVEL_INFLATE_REASON_LIMIT,
    MARVEL_INFLATE_REASON_BUFFERED_TRAIL,
    MARVEL_INFLATE_REASON_PROBE_READ,
    MARVEL_INFLATE_REASON_PROBE_TRAIL,
    MARVEL_INFLATE_REASON_EMPTY,
    MARVEL_INFLATE_REASON_ZLIB,
    MARVEL_INFLATE_REASON_STALLED,
    MARVEL_INFLATE_REASON_COMPLETE
} MarvelCookedInflateReason;

typedef struct {
    MarvelCookedInflateReason reason;
    bool has_zlib_result;
    int zlib_result;
    size_t produced_in_budget, buffered_compressed;
} MarvelCookedInflateObservation;

/* Optional passive diagnostics, no payload or new acceptance. Observation
 * storage must be writable and disjoint from every input, buffer or output. */
MarvelCookedInflateStatus marvel_cooked_inflate_observed(MarvelCookedPull,void *,
                                                uint8_t *out,size_t capacity,
                                                uint8_t *staging,size_t staging_bytes,
                                                MarvelCookedBytes *decoded,
                                                MarvelCookedInflateObservation *observation);
#endif
