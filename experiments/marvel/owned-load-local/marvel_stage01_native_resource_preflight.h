#ifndef MARVEL_XBOX_STAGE01_NATIVE_RESOURCE_PREFLIGHT_H
#define MARVEL_XBOX_STAGE01_NATIVE_RESOURCE_PREFLIGHT_H
#include "anim.h"
enum { MARVEL_NATIVE_RESOURCE_SET_COUNT=7 };
typedef struct {
    uint16_t version, clips, frames, sheets, rows;
    uint32_t messages, texture_bytes;
    bool live;
} MarvelNativeResourceObservation;
typedef struct {
    AnimSet sets[MARVEL_NATIVE_RESOURCE_SET_COUNT];
    MarvelNativeResourceObservation observed[MARVEL_NATIVE_RESOURCE_SET_COUNT];
    unsigned loaded_sets, resident_sheets, failed_set;
    uint32_t texture_bytes;
    bool admitted;
} MarvelStage01NativeResourceProof;

/* Exact original converted body/shared-resource pack diagnostic. Retain
 * actual native animData+drawable texture backing, row 0 only as a valid
 * preflight view; this does not establish selected HeroInfo palette,
 * Animator handler delivery, actor lifecycle, rendering or room mount. */
bool marvel_stage01_native_resource_preflight(MarvelStage01NativeResourceProof *);
void marvel_stage01_native_resource_retire(MarvelStage01NativeResourceProof *);
#endif
