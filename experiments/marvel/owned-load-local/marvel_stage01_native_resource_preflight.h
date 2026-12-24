#ifndef MARVEL_XBOX_STAGE01_NATIVE_RESOURCE_PREFLIGHT_H
#define MARVEL_XBOX_STAGE01_NATIVE_RESOURCE_PREFLIGHT_H
#include "anim.h"
#ifdef MARVEL_ROOM_RESOURCE_GATE_BUILD
enum { MARVEL_NATIVE_RESOURCE_SET_COUNT=28 };
#else
enum { MARVEL_NATIVE_RESOURCE_SET_COUNT=7 };
#endif
typedef struct {
    uint16_t version, clips, frames, sheets, rows;
    uint32_t messages, texture_bytes;
    bool live;
} MarvelNativeResourceObservation;
typedef struct {
    AnimSet sets[MARVEL_NATIVE_RESOURCE_SET_COUNT];
    size_t actual_blob_extent[MARVEL_NATIVE_RESOURCE_SET_COUNT];
    MarvelNativeResourceObservation observed[MARVEL_NATIVE_RESOURCE_SET_COUNT];
    unsigned loaded_sets, resident_sheets, failed_set;
    uint32_t texture_bytes;
    bool admitted; /* full original preflight accepted, historical after scoped retirement */
    bool all_resident;
    unsigned partial_retired;
} MarvelStage01NativeResourcePreflightProof;

/* Exact original converted body/shared-resource pack diagnostic. Retain
 * actual native animData+drawable texture backing, row 0 only as a valid
 * preflight view; this does not establish selected HeroInfo palette,
 * Animator handler delivery, actor lifecycle, rendering or room mount. */
bool marvel_stage01_native_resource_preflight(MarvelStage01NativeResourcePreflightProof *);
/* Share the native already-resident exact source material backing, after
 * independent exact canonical raw bytes/extent proof. No duplicate load. */
const AnimSet *marvel_stage01_native_resource_resolve(const MarvelStage01NativeResourcePreflightProof *,
    const char *canonical_key,const void *expected_blob,size_t expected_extent);
/* After actual Basic shell owner and all other preflight consumers are
 * retired, retain only the exact current canonical live material keys
 * independently qualified by the next retained source VisualPackage.
 * Historical admitted proof remains, individual resolve requires live row. */
bool marvel_stage01_native_resource_retain_exact_keys(MarvelStage01NativeResourcePreflightProof*,const char*const*,size_t);
void marvel_stage01_native_resource_retire(MarvelStage01NativeResourcePreflightProof *);
#endif
