#ifndef MARVEL_PACK_PROVENANCE_H
#define MARVEL_PACK_PROVENANCE_H

#include "animdata.h"
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

/* Optional selected profile's in-process proof, not a hash or wire ABI.
 * verify must compare externally trusted expected digest/asset provenance
 * with the exact bytes supplied here, and return its opaque verified key.
 * Main/game thread only; no re-entry into loader, profile configuration,
 * filesystem or render APIs and no retaining any borrowed pointer. */
typedef bool (*MarvelVerifyNativePack)(void *ctx, uint64_t manifest_epoch,
    const char *logical_path, const char *resolved_file,
    const void *resident_bytes, size_t resident_size, uint64_t *verified_manifest_key);
typedef struct {
    MarvelVerifyNativePack verify;
    void *ctx;
    uint64_t manifest_epoch;
} MarvelPackVerifier;

typedef struct {
    uint32_t slot;
    uint64_t load_generation, manifest_epoch;
} MarvelPackLease;
typedef struct {
    MarvelPackLease lease;
    uint64_t verified_manifest_key;
    /* Exact accepted byte span that the verifier and native parser saw. */
    size_t resident_size;
    const AnimSet *set;
    const char *logical_path, *resolved_file;
} MarvelPackBorrow;

#ifdef TMNX_MARVEL_PACK_PROVENANCE
/* Call once during true profile selection, before relevant existing loads.
 * Setting/replacing/clearing revokes all prior proof, not native assets. */
void marvelNativeConfigurePackProof(const MarvelPackVerifier *);
/* 'current' must be the result of the actual current dataSet binding, not a
 * stale or copied SheetSet. For later use retain only the returned token. */
bool marvelNativeObservePack(const AnimSet *current, MarvelPackBorrow *out);
/* Read-only validation, not a pin. Use output synchronously before loader,
 * profile, or room lifetime changes. No implied sheet residency. */
bool marvelNativeBorrowPack(MarvelPackLease, MarvelPackBorrow *out);
#endif
#endif
